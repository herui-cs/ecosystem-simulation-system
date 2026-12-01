#include "../../include/animals/wolf.h"
#include "../../include/animals/sheep.h"
#include "../../include/ecosystem.h"
#include "../../include/common/simulation_rules.h"
#include <cstdlib>
#include <iostream>

namespace {
int DirectionToward(int from, int to) {
    const int gridSize = SimulationRules::GridSize;
    int distance = (to - from + gridSize) % gridSize;
    if (distance == 0) return 0;
    return distance <= gridSize / 2 ? 1 : -1;
}
}

Wolf::Wolf(const std::string& wolfName, int wolfAge, bool wolfSex, int wolfX, int wolfY)
    : Animal(wolfName, wolfAge, wolfSex, wolfX, wolfY,
             SimulationRules::WolfMaxAge, SimulationRules::WolfMatureAge,
             SimulationRules::WolfBreedInterval) {
}

bool Wolf::Forage(Organism& foodTarget) {
    Sheep* targetSheep = dynamic_cast<Sheep*>(&foodTarget);
    if (!alive || targetSheep == nullptr || !targetSheep->IsAlive()) return false;

    const Position sheepPosition = targetSheep->GetPosition();
    int wolfX, wolfY, sheepX, sheepY;
    position.GetCoordinates(wolfX, wolfY);
    sheepPosition.GetCoordinates(sheepX, sheepY);
    Move(DirectionToward(wolfX, sheepX), DirectionToward(wolfY, sheepY));

    if (position.DistanceTo(sheepPosition) > SimulationRules::HuntDistance) return false;

    if (targetSheep->Escape(position)) {
        std::cout << targetSheep->GetName() << " 逃过了 " << name << " 的追捕。\n";
        return false;
    }
    Eat(targetSheep->GetNutrition());
    targetSheep->BeHunted();

    std::cout << name << " 捉到了 " << targetSheep->GetName() << " 并将其吃掉。\n";
    return true;
}

Species Wolf::GetSpecies() const {
    return Species::Wolf;
}

void Wolf::Act(Ecosystem& ecosystem) {
    Organism* nearest = ecosystem.FindNearest(position, Species::Sheep);
    if (nearest != nullptr) Forage(*nearest);
    else Move(std::rand() % 3 - 1, std::rand() % 3 - 1);
}

Wolf* Wolf::BreedWith(Animal& partner, const std::string& babyName) {
    Wolf* wolf = dynamic_cast<Wolf*>(&partner);
    if (wolf == nullptr) return nullptr;

    Wolf& other = *wolf;
    if (!CanBreedWith(other)) return nullptr;

    int x, y;
    position.GetCoordinates(x, y);
    Wolf* baby = new Wolf(babyName, 0, std::rand() % 2 != 0, x, y);

    breedCooldown = breedInterval;
    other.breedCooldown = other.breedInterval;
    return baby;
}

void Wolf::PrintStatus() const {
    PrintAnimalStatus("大灰狼");

    std::cout << '\n';
}
