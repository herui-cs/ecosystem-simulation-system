#ifndef POSITION_H
#define POSITION_H

class Position {
public:
    Position(int x, int y);

    int DistanceTo(const Position& otherPosition) const;
    void Move(int dx, int dy);
    void GetCoordinates(int& currentX, int& currentY) const;

private:
    int x;
    int y;
};

#endif
