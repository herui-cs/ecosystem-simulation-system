#ifndef GRASS_H
#define GRASS_H

#include "../organism.h"

class Grass : public Organism {
public:
    Grass(int positionX, int positionY, int initialAmount);
    Species GetSpecies() const override;
    void Grow() override;
    void PrintStatus() const override;
    int GetAmount() const;
    int Consume(int requestedAmount);

private:
    int amount;
};

#endif
