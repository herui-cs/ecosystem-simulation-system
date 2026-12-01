#ifndef SHEEP_H
#define SHEEP_H

#include "animal.h"

class Sheep : public Animal {
public:
    Sheep(const std::string& sheepName, int sheepAge, int sheepNutrition,
          bool sheepSex, int sheepX, int sheepY);

    void BeHunted();
    bool Escape(const Position& wolfPosition);
    Species GetSpecies() const override;
    void Act(Ecosystem& ecosystem) override;
    bool Forage(Organism& foodTarget) override;

    Sheep* BreedWith(Animal& partner, const std::string& babyName) override;

    int GetNutrition() const;
    void PrintStatus() const override;

private:
    int nutrition;
};

#endif
