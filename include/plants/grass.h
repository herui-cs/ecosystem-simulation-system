#ifndef GRASS_H
#define GRASS_H

#include "../organism.h"

class Grass : public Organism {
public:
    Grass(int positionX, int positionY, int initialAmount);
    Grass(const Grass&) = default;
    Grass& operator=(const Grass&) = delete;  // 登记后的坐标用于查找草地。
    Species GetSpecies() const override;
    void Grow() override;
    void PrintStatus() const override;
    int GetAmount() const;
    int Consume(int requestedAmount);

private:
    int amount;
};

#endif
