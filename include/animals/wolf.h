#ifndef WOLF_H
#define WOLF_H

#include "animal.h"

class Wolf : public Animal {
public:
    Wolf(const std::string& wolfName, int wolfAge, bool wolfSex, int wolfX, int wolfY);

    Species GetSpecies() const override;
    void Act(Ecosystem& ecosystem) override;
    bool Forage(Organism& foodTarget) override;

    Wolf* BreedWith(Animal& partner, const std::string& babyName) override;

    void PrintStatus() const override;
};

#endif
