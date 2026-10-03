#include "../../include/common/position.h"

Position::Position() {
    x = 0;
    y = 0;
}

void Position::Move(int dx, int dy) {
    x += dx;
    y += dy;
}

void Position::GetPosition(int& currentX, int& currentY) const {
    currentX = x;
    currentY = y;
}
