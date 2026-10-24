#ifndef SHEEP_H
#define SHEEP_H

#include "animal.h"

class Sheep : public Animal {
public:
    Sheep(const std::string& sheepName, int sheepAge, int nutritionValue, bool sheepSex, int sheepX, int sheepY);

    void BeHunted();
    bool Escape(const Position& wolfPosition);

    Sheep* BreedWith(Sheep& other, const std::string& babyName);

    int GetNutrition() const;
    void PrintStatus() const;

private:
    int nutrition;
};

#endif
