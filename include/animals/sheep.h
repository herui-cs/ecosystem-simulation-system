#ifndef SHEEP_H
#define SHEEP_H

#include <string>
#include "../common/position.h"

class Sheep {
public:
    Sheep(const std::string& sheepName, int sheepAge, int nutrition);

    void Move(int dx, int dy);
    void Eat(int food);
    void GrowOlder();
    void BeHunted();

    int GetNutrition() const;
    bool IsAlive() const;
    std::string GetName() const;
    void PrintStatus() const;

private:
    std::string name;
    bool sex;
    int age;
    int health;
    int hunger;
    Position position;
    int nutrition;
    bool alive;
};

#endif
