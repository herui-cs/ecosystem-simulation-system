#include "../../include/animals/animal.h"
#include "../../include/common/simulation_rules.h"
#include <algorithm>
#include <iomanip>
#include <iostream>

Animal::Animal(const std::string& animalName, int animalAge, bool animalSex, int animalX, int animalY)
    : breedCooldown(0),
      name(animalName),
      sex(animalSex),
      age(animalAge),
      health(SimulationRules::MaxHealth),
      satiety(SimulationRules::MaxSatiety),
      position(animalX, animalY),
      alive(true) {
}

void Animal::Move(int dx, int dy) {
    if (alive) {
        position.Move(dx, dy);
        satiety = std::max(0, satiety - SimulationRules::MoveSatietyCost);
    }
}

void Animal::Eat(int food) {
    if (alive && food > 0) satiety += std::min(food, SimulationRules::MaxSatiety - satiety);
}

void Animal::GrowOlder() {
    if (!alive) return;

    ++age;
    if (breedCooldown > 0) --breedCooldown;
    satiety = std::max(0, satiety - SimulationRules::MonthlySatietyCost);
    if (age >= maxAge) {
        alive = false;
        std::cout << name << " 因年老死亡，死亡时年龄为 " << age << " 个月。\n";
    } else if (satiety < SimulationRules::StarvationThreshold) { // 过度饥饿会伤害健康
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

bool Animal::IsAlive() const {
    return alive;
}

std::string Animal::GetName() const {
    return name;
}

const Position& Animal::GetPosition() const {
    return position;
}

void Animal::GetPosition(int& animalX, int& animalY) const {
    position.GetPosition(animalX, animalY);
}

bool Animal::CanBreedWith(const Animal& other) const {
    return speciesName == other.speciesName
           && alive && other.alive
           && sex != other.sex
           && age >= matureAge && other.age >= other.matureAge
           && breedCooldown == 0 && other.breedCooldown == 0
           && position.DistanceTo(other.position) <= SimulationRules::BreedDistance;
}

void Animal::PrintBasicStatus(const std::string& species) const {
    int x, y;
    position.GetPosition(x, y);

    std::cout << species << "："
              << std::left << std::setw(6) << name << std::right
              << " | " << (sex ? "雄" : "雌")
              << " | 年龄：" << std::setw(3) << age << " 月"
              << " | 健康：" << std::setw(3) << health
              << " | 饱腹：" << std::setw(3) << satiety
              << " | 位置：(" << std::left << std::setw(2) << x << std::right
              << ", " << std::setw(2) << y
              << ") | " << (alive ? "存活" : "死亡");
}
