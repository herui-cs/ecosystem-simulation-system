#include "../../include/animals/animal.h"
#include "../../include/common/simulation_rules.h"
#include <algorithm>
#include <iomanip>
#include <iostream>

Animal::Animal(const std::string& animalName, int animalAge, bool animalSex, int animalX, int animalY,
               int animalMaxAge, int animalMatureAge, int animalBreedInterval)
    : Organism(animalX, animalY),
      maxAge(animalMaxAge),
      matureAge(animalMatureAge),
      breedInterval(animalBreedInterval),
      breedCooldown(0),
      name(animalName),
      sex(animalSex),
      age(animalAge),
      health(SimulationRules::MaxHealth),
      satiety(SimulationRules::MaxSatiety) {
}

void Animal::Move(int dx, int dy) {
    if (alive) {
        position.Move(dx, dy);
        satiety = std::max(0, satiety - SimulationRules::MoveSatietyCost);
    }
}

void Animal::Eat(int foodAmount) {
    if (alive && foodAmount > 0) satiety += std::min(foodAmount, SimulationRules::MaxSatiety - satiety);
}

void Animal::Grow() {
    if (!alive) return;

    ++age;
    if (breedCooldown > 0) --breedCooldown;
    satiety = std::max(0, satiety - SimulationRules::MonthlySatietyCost);
    if (age >= maxAge) {
        alive = false;
        std::cout << name << " 因年老死亡，死亡时年龄为 " << age << " 个月。\n";
    } else if (satiety < SimulationRules::StarvationThreshold) {
        health = std::max(0, health - SimulationRules::StarvationDamage);
        std::cout << name << " 因饱腹值过低（当前为 " << satiety
                  << "），健康值减少 " << SimulationRules::StarvationDamage
                  << " 点，剩余 " << health << " 点。\n";
        if (health == 0) {
            alive = false;
            std::cout << name << " 因长期饥饿死亡。\n";
        }
    }
}

int Animal::GetAge() const {
    return age;
}

std::string Animal::GetName() const {
    return name;
}

int Animal::GetHealth() const {
    return health;
}

int Animal::GetSatiety() const {
    return satiety;
}

bool Animal::CanBreedWith(const Animal& otherAnimal) const {
    return GetSpecies() == otherAnimal.GetSpecies()
           && alive && otherAnimal.alive
           && sex != otherAnimal.sex
           && age >= matureAge && otherAnimal.age >= otherAnimal.matureAge
           && breedCooldown == 0 && otherAnimal.breedCooldown == 0
           && position.DistanceTo(otherAnimal.position) <= SimulationRules::BreedDistance;
}

void Animal::PrintAnimalStatus(const std::string& animalType) const {
    PrintOrganismStatus(animalType);
    std::cout << " " << std::left << std::setw(8) << name << std::right
              << " | " << (sex ? "雄" : "雌")
              << " | 年龄：" << std::setw(3) << age << " 月"
              << " | 健康：" << std::setw(3) << health
              << " | 饱腹：" << std::setw(3) << satiety
              << " | " << (alive ? "存活" : "死亡");
}
