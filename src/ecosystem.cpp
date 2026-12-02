#include "../include/ecosystem.h"
#include "../include/animals/animal.h"
#include "../include/animals/wolf.h"
#include "../include/animals/sheep.h"
#include "../include/plants/grass.h"
#include "../include/common/simulation_rules.h"
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <utility>

Ecosystem::Ecosystem()
    : month(0), nextWolfId(1), nextSheepId(1), initialized(false) {
}

bool Ecosystem::HasRoom(Species species) const {
    int limit = species == Species::Grass
        ? SimulationRules::GrassPatchCount : SimulationRules::MaxAnimals;
    return GetStoredCount() < SimulationRules::MaxOrganisms && GetAliveCount(species) < limit;
}

void Ecosystem::Add(Organism* organism) {
    std::unique_ptr<Organism> ownedOrganism(organism);
    if (!HasRoom(organism->GetSpecies())) {
        throw std::length_error("草原生物数量已达到上限");
    }
    Grass* grass = dynamic_cast<Grass*>(organism);
    int x = 0, y = 0;
    if (grass != nullptr) {
        grass->GetPosition().GetCoordinates(x, y);
        if (grassByPosition[x][y] != nullptr) {
            throw std::invalid_argument("同一格只能添加一块草地");
        }
    }
    organisms.push_back(std::move(ownedOrganism));
    if (grass != nullptr) {
        grassByPosition[x][y] = grass;
    }
}

void Ecosystem::RemoveDead() {
    for (auto it = organisms.begin(); it != organisms.end();) {
        if ((*it)->IsAlive()) {
            ++it;
            continue;
        }
        if (Grass* grass = dynamic_cast<Grass*>(it->get())) {
            int x, y;
            grass->GetPosition().GetCoordinates(x, y);
            grassByPosition[x][y] = nullptr;
        }
        it = organisms.erase(it);
    }
}

void Ecosystem::Clear() {
    for (int x = 0; x < SimulationRules::GridSize; ++x) {
        for (int y = 0; y < SimulationRules::GridSize; ++y) {
            grassByPosition[x][y] = nullptr;
        }
    }
    organisms.clear();
    month = 0;
    nextWolfId = nextSheepId = 1;
    initialized = false;
}

int Ecosystem::GetStoredCount() const {
    return static_cast<int>(organisms.size());
}

int Ecosystem::GetAliveCount(Species species) const {
    int total = 0;
    for (const auto& organism : organisms)
        if (organism->IsAlive() && organism->GetSpecies() == species) ++total;
    return total;
}

int Ecosystem::GetTotalGrass() const {
    int total = 0;
    for (const auto& organism : organisms) {
        const Grass* grass = dynamic_cast<const Grass*>(organism.get());
        if (grass != nullptr) total += grass->GetAmount();
    }
    return total;
}

const Organism* Ecosystem::GetOrganismAt(int index) const {
    return index >= 0 && index < GetStoredCount() ? organisms[index].get() : nullptr;
}

Grass* Ecosystem::GetGrassAt(const Position& position) {
    int x, y;
    position.GetCoordinates(x, y);
    return grassByPosition[x][y];
}

Organism* Ecosystem::FindNearest(const Position& position, Species species) {
    Organism* nearest = nullptr;
    int nearestDistance = 2 * SimulationRules::GridMaxCoordinate + 1;
    for (const auto& organism : organisms) {
        if (!organism->IsAlive() || organism->GetSpecies() != species) continue;
        int distance = position.DistanceTo(organism->GetPosition());
        if (distance < nearestDistance) {
            nearestDistance = distance;
            nearest = organism.get();
        }
    }
    return nearest;
}

void Ecosystem::Initialize(int wolfCount, int sheepCount) {
    Clear();
    for (int x = 0; x < SimulationRules::GridSize; ++x)
        for (int y = 0; y < SimulationRules::GridSize; ++y) {
            auto grass = std::make_unique<Grass>(x, y,
                std::rand() % (SimulationRules::GrassCapacity + 1));
            Grass* patch = grass.get();
            organisms.emplace_back(std::move(grass));
            grassByPosition[x][y] = patch;
        }
    for (int i = 0; i < wolfCount; ++i)
        Add(new Wolf("狼" + std::to_string(i + 1),
            std::rand() % SimulationRules::WolfMaxAge, std::rand() % 2 != 0,
            std::rand() % SimulationRules::GridSize, std::rand() % SimulationRules::GridSize));
    for (int i = 0; i < sheepCount; ++i)
        Add(new Sheep("羊" + std::to_string(i + 1),
            std::rand() % SimulationRules::SheepMaxAge,
            SimulationRules::SheepNutritionMin + std::rand()
                % (SimulationRules::SheepNutritionMax - SimulationRules::SheepNutritionMin + 1),
            std::rand() % 2 != 0, std::rand() % SimulationRules::GridSize,
            std::rand() % SimulationRules::GridSize));
    nextWolfId = wolfCount + 1;
    nextSheepId = sheepCount + 1;
    initialized = true;
}

void Ecosystem::Act(Species species) {
    for (std::size_t i = 0; i < organisms.size(); ++i) {
        Organism* organism = organisms[i].get();
        if (!organism->IsAlive() || organism->GetSpecies() != species) continue;
        Animal* animal = dynamic_cast<Animal*>(organism);
        if (animal != nullptr) animal->Act(*this);
    }
}

void Ecosystem::Breed() {
    const std::size_t parentCount = organisms.size();
    bool wolfLimitMessageShown = false, sheepLimitMessageShown = false;
    for (std::size_t i = 0; i < parentCount; ++i) {
        Animal* parent = dynamic_cast<Animal*>(organisms[i].get());
        if (parent == nullptr || !parent->IsAlive()) continue;
        bool isWolf = parent->GetSpecies() == Species::Wolf;
        if (!HasRoom(parent->GetSpecies())) {
            if (isWolf && !wolfLimitMessageShown) {
                std::cout << "狼的数量已达到上限，暂停新增。\n";
                wolfLimitMessageShown = true;
            } else if (!isWolf && !sheepLimitMessageShown) {
                std::cout << "羊的数量已达到上限，暂停新增。\n";
                sheepLimitMessageShown = true;
            }

            continue;
        }
        int& nextId = isWolf ? nextWolfId : nextSheepId;
        const std::string babyName = std::string(isWolf ? "狼" : "羊") + std::to_string(nextId);
        for (std::size_t j = i + 1; j < parentCount; ++j) {
            Animal* partner = dynamic_cast<Animal*>(organisms[j].get());
            if (partner == nullptr) continue;
            Animal* baby = parent->BreedWith(*partner, babyName);
            if (baby == nullptr) continue;
            Add(baby);
            ++nextId;
            const Position babyPosition = baby->GetPosition();
            int x, y;
            babyPosition.GetCoordinates(x, y);
            std::cout << parent->GetName() << " 与 " << partner->GetName()
                      << " 生下了 " << babyName << "，位置为 (" << x << ", " << y << ")。\n";
            break;
        }
    }
}

void Ecosystem::RunMonths(int duration) {
    for (int elapsed = 0; elapsed < duration; ++elapsed) {
        std::cout << "\n--- 第 " << ++month << " 月 ---\n";
        for (const auto& organism : organisms) organism->Grow();
        RemoveDead();

        Act(Species::Sheep);
        Act(Species::Wolf);
        RemoveDead();
        Breed();
        std::cout << "本月结束：狼 " << GetAliveCount(Species::Wolf)
                  << " 只，羊 " << GetAliveCount(Species::Sheep)
                  << " 只，总草量 " << GetTotalGrass() << "。\n";
    }
}

void Ecosystem::PrintStatus(bool includeGrass) const {
    std::cout << "\n===== 青青草原：第 " << month << " 月 =====\n";
    std::cout << "大灰狼数量：" << GetAliveCount(Species::Wolf)
              << "，小绵羊数量：" << GetAliveCount(Species::Sheep)
              << "，草地：" << GetAliveCount(Species::Grass)
              << " 块，总草量：" << GetTotalGrass() << '\n';
    for (const auto& organism : organisms)
        if (includeGrass || organism->GetSpecies() != Species::Grass)
            organism->PrintStatus();
}

bool Ecosystem::IsInitialized() const {
    return initialized;
}

int Ecosystem::GetMonth() const {
    return month;
}
