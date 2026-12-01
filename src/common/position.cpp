#include "../../include/common/position.h"
#include "../../include/common/simulation_rules.h"
#include <algorithm>
#include <cstdlib>

Position::Position(int x, int y)
    : x(std::max(0, std::min(SimulationRules::GridMaxCoordinate, x))),
      y(std::max(0, std::min(SimulationRules::GridMaxCoordinate, y))) {
}

int Position::DistanceTo(const Position& otherPosition) const {
    const int gridSize = SimulationRules::GridSize;
    const int directX = std::abs(x - otherPosition.x);
    const int directY = std::abs(y - otherPosition.y);
    const int wrappedX = gridSize - directX;
    const int wrappedY = gridSize - directY;
    return std::min(directX, wrappedX) + std::min(directY, wrappedY);
}

void Position::Move(int dx, int dy) {
    const int gridSize = SimulationRules::GridSize;
    x = ((x + dx) % gridSize + gridSize) % gridSize;
    y = ((y + dy) % gridSize + gridSize) % gridSize;
}

void Position::GetCoordinates(int& currentX, int& currentY) const {
    currentX = x;
    currentY = y;
}
