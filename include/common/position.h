#ifndef POSITION_H
#define POSITION_H

class Position {
public:
    Position();
    Position(int positionX, int positionY);

    void SetPosition(int positionX, int positionY);
    int DistanceTo(const Position& other) const;

    void Move(int dx, int dy);

    void GetPosition(int& currentX, int& currentY) const;

private:
    int x;
    int y;
};

#endif
