#ifndef ANIMAL_H
#define ANIMAL_H

#include <string>
#include "../common/position.h"

class Animal {
public:
    void Move(int dx, int dy);
    void Eat(int food);
    void GrowOlder();

    // 外部获取状态
    bool IsAlive() const;
    std::string GetName() const;
    const Position& GetPosition() const;
    void GetPosition(int& animalX, int& animalY) const;

    // 繁殖相关
    bool CanBreedWith(const Animal& other) const;

protected:
    Animal(const std::string& animalName, int animalAge, bool animalSex, int animalX, int animalY);

    void PrintBasicStatus(const std::string& species) const;

    // 物种规则
    std::string speciesName;
    int maxAge;
    int matureAge;
    int breedInterval;
    int breedCooldown;

    // 个体属性
    std::string name;
    bool sex;
    int age;
    int health;
    int satiety;
    Position position;
    bool alive;
};

#endif
