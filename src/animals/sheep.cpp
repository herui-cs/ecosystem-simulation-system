#include "../../include/animals/sheep.h"
#include "../../include/common/simulation_rules.h"
#include <cstdlib>
#include <iostream>

Sheep::Sheep(const std::string& sheepName, int sheepAge, int nutritionValue, bool sheepSex, int sheepX, int sheepY)
    : Animal(sheepName, sheepAge, sheepSex, sheepX, sheepY) {
    nutrition = nutritionValue;
    speciesName = "小绵羊";
    maxAge = SimulationRules::SheepMaxAge;
    matureAge = SimulationRules::SheepMatureAge;
    breedInterval = SimulationRules::SheepBreedInterval;
}

void Sheep::BeHunted() {
    alive = false;
}

int Sheep::GetNutrition() const {
    return nutrition;
}

bool Sheep::Escape(const Position& wolfPosition) {
    if (!alive || (std::rand() % 100 + 1) <= 100 - SimulationRules::EscapeChancePercent) return false;

    int sheepX, sheepY, wolfX, wolfY;
    position.GetPosition(sheepX, sheepY);
    wolfPosition.GetPosition(wolfX, wolfY);
    int dx = sheepX >= wolfX ? SimulationRules::EscapeStep : -SimulationRules::EscapeStep;
    int dy = sheepY >= wolfY ? SimulationRules::EscapeStep : -SimulationRules::EscapeStep;

    if (sheepX + dx < 0 || sheepX + dx > SimulationRules::GridMaxCoordinate) dx = -dx;
    if (sheepY + dy < 0 || sheepY + dy > SimulationRules::GridMaxCoordinate) dy = -dy;
    Move(dx, dy);
    return true;
}

Sheep* Sheep::BreedWith(Sheep& other, const std::string& babyName) {
    if (!CanBreedWith(other)) return nullptr;

    int x, y;
    position.GetPosition(x, y);
    Sheep* baby = new Sheep(babyName, 0, SimulationRules::SheepNutritionMin
                            + std::rand() % (SimulationRules::SheepNutritionMax - SimulationRules::SheepNutritionMin + 1),
                            std::rand() % 2 != 0, x, y);

    breedCooldown = breedInterval;
    other.breedCooldown = other.breedInterval;
    return baby;
}

void Sheep::PrintStatus() const {
    PrintBasicStatus("小绵羊");

    std::cout << " | 营养：" << nutrition << '\n';
}
