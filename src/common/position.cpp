#include "../../include/common/position.h"
#include "../../include/common/simulation_rules.h"
#include <algorithm>
#include <cstdlib>

Position::Position()
    : x(0), y(0) {
}

Position::Position(int positionX, int positionY) {
    SetPosition(positionX, positionY);
}

void Position::Move(int dx, int dy) {
    SetPosition(x + dx, y + dy);
}

void Position::SetPosition(int newX, int newY) {
    x = std::max(0, std::min(SimulationRules::GridMaxCoordinate, newX));
    y = std::max(0, std::min(SimulationRules::GridMaxCoordinate, newY));
}

int Position::DistanceTo(const Position& other) const {
    return std::abs(x - other.x) + std::abs(y - other.y);
}

void Position::GetPosition(int& currentX, int& currentY) const {
    currentX = x;
    currentY = y;
}
