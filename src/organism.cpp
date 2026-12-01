#include "../include/organism.h"
#include <iomanip>
#include <iostream>

Organism::Organism(int positionX, int positionY)
    : position(positionX, positionY), alive(true) {
}

bool Organism::IsAlive() const {
    return alive;
}

Position Organism::GetPosition() const {
    return position;
}

void Organism::PrintOrganismStatus(const std::string& organismType) const {
    int positionX, positionY;
    position.GetCoordinates(positionX, positionY);
    std::cout << organismType << "："
              << " | 位置：("
              << std::setw(2) << positionX << ", " << std::setw(2) << positionY << ")";
}
