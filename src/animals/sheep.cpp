#include "../../include/animals/sheep.h"
#include "../../include/plants/grass.h"
#include "../../include/ecosystem.h"
#include "../../include/common/simulation_rules.h"
#include <cstdlib>
#include <iomanip>
#include <iostream>

namespace {
int DirectionAway(int sheepPosition, int wolfPosition) {
    const int gridSize = SimulationRules::GridSize;
    int distance = (sheepPosition - wolfPosition + gridSize) % gridSize;
    if (distance == 0) return std::rand() % 2 == 0 ? -1 : 1;
    return distance <= gridSize / 2 ? 1 : -1;
}
}

Sheep::Sheep(const std::string& sheepName, int sheepAge, int sheepNutrition,
             bool sheepSex, int sheepX, int sheepY)
    : Animal(sheepName, sheepAge, sheepSex, sheepX, sheepY,
             SimulationRules::SheepMaxAge, SimulationRules::SheepMatureAge,
             SimulationRules::SheepBreedInterval),
      nutrition(sheepNutrition) {
}

void Sheep::BeHunted() {
    alive = false;
}

Species Sheep::GetSpecies() const {
    return Species::Sheep;
}

void Sheep::Act(Ecosystem& ecosystem) {
    Move(std::rand() % 3 - 1, std::rand() % 3 - 1);
    Grass* grass = ecosystem.GetGrassAt(position);
    if (grass != nullptr) Forage(*grass);
}

bool Sheep::Forage(Organism& foodTarget) {
    Grass* targetGrass = dynamic_cast<Grass*>(&foodTarget);
    if (!alive || targetGrass == nullptr || !targetGrass->IsAlive()) return false;
    if (position.DistanceTo(targetGrass->GetPosition()) != 0) return false;
    int eaten = targetGrass->Consume(SimulationRules::MaxGrassPerMeal);
    if (eaten == 0) return false;
    Eat(eaten);
    std::cout << name << " 吃草 " << eaten << " 点，附近草地剩余草量 "
              << targetGrass->GetAmount() << "。\n";
    return true;
}

int Sheep::GetNutrition() const {
    return nutrition;
}

bool Sheep::Escape(const Position& wolfPosition) {
    if (!alive || std::rand() % 100 >= SimulationRules::EscapeChancePercent) return false;

    int sheepX, sheepY, wolfX, wolfY;
    position.GetCoordinates(sheepX, sheepY);
    wolfPosition.GetCoordinates(wolfX, wolfY);
    int dx = DirectionAway(sheepX, wolfX) * SimulationRules::EscapeStep;
    int dy = DirectionAway(sheepY, wolfY) * SimulationRules::EscapeStep;
    Move(dx, dy);
    return true;
}

Sheep* Sheep::BreedWith(Animal& partner, const std::string& babyName) {
    Sheep* sheep = dynamic_cast<Sheep*>(&partner);
    if (sheep == nullptr) return nullptr;
    Sheep& other = *sheep;
    if (!CanBreedWith(other)) return nullptr;

    int x, y;
    position.GetCoordinates(x, y);
    Sheep* baby = new Sheep(babyName, 0, SimulationRules::SheepNutritionMin
                            + std::rand() % (SimulationRules::SheepNutritionMax - SimulationRules::SheepNutritionMin + 1),
                            std::rand() % 2 != 0, x, y);

    breedCooldown = breedInterval;
    other.breedCooldown = other.breedInterval;
    return baby;
}

void Sheep::PrintStatus() const {
    PrintAnimalStatus("小绵羊");

    std::cout << " | 营养：" << std::right << std::setw(3) << nutrition << '\n';
}
