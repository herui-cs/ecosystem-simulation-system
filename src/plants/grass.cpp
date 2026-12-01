#include "../../include/plants/grass.h"
#include "../../include/common/simulation_rules.h"
#include <algorithm>
#include <iomanip>
#include <iostream>

Grass::Grass(int positionX, int positionY, int initialAmount)
    : Organism(positionX, positionY),
      amount(std::max(0, std::min(SimulationRules::GrassCapacity, initialAmount))) {
}

Species Grass::GetSpecies() const {
    return Species::Grass;
}

void Grass::Grow() {
    amount = std::min(SimulationRules::GrassCapacity, amount + SimulationRules::GrassGrowth);
}

void Grass::PrintStatus() const {
    PrintOrganismStatus("草地");
    std::cout << " | 草量：" << std::right << std::setw(3) << amount
              << " | " << (alive ? "存活" : "死亡") << '\n';
}

int Grass::GetAmount() const {
    return amount;
}

int Grass::Consume(int requestedAmount) {
    int eaten = std::min(amount, std::max(0, requestedAmount));
    amount -= eaten;
    return eaten;
}
