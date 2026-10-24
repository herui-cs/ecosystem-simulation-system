#include "../../include/animals/wolf.h"
#include "../../include/animals/sheep.h"
#include "../../include/common/simulation_rules.h"
#include <cstdlib>
#include <iostream>

Wolf::Wolf(const std::string& wolfName, int wolfAge, bool wolfSex, int wolfX, int wolfY)
    : Animal(wolfName, wolfAge, wolfSex, wolfX, wolfY) {
    speciesName = "大灰狼";
    maxAge = SimulationRules::WolfMaxAge;
    matureAge = SimulationRules::WolfMatureAge;
    breedInterval = SimulationRules::WolfBreedInterval;
}

bool Wolf::Hunt(Sheep& sheep) {
    if (!alive || !sheep.IsAlive()) return false;

    int wolfX, wolfY, sheepX, sheepY;
    position.GetPosition(wolfX, wolfY);
    sheep.GetPosition(sheepX, sheepY);
    Move((sheepX > wolfX) - (sheepX < wolfX),
         (sheepY > wolfY) - (sheepY < wolfY));

    if (position.DistanceTo(sheep.GetPosition()) > SimulationRules::HuntDistance) return false;

    if (sheep.Escape(position)) {
        std::cout << sheep.GetName() << " 逃过了 " << name << " 的追捕。\n";
        return false;
    }
    Eat(sheep.GetNutrition());
    sheep.BeHunted();

    std::cout << name << " 捉到了 " << sheep.GetName() << " 并将其吃掉。\n";
    return true;
}

Wolf* Wolf::BreedWith(Wolf& other, const std::string& babyName) {
    if (!CanBreedWith(other)) return nullptr;

    int x, y;
    position.GetPosition(x, y);
    Wolf* baby = new Wolf(babyName, 0, std::rand() % 2 != 0, x, y);

    breedCooldown = breedInterval;
    other.breedCooldown = other.breedInterval;
    return baby;
}

void Wolf::PrintStatus() const {
    PrintBasicStatus("大灰狼");

    std::cout << '\n';
}
