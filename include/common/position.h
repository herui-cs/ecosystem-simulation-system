#ifndef POSITION_H
#define POSITION_H

class Position {
public:
    Position();

    void Move(int dx, int dy);

    void GetPosition(int& currentX, int& currentY) const;

private:
    int x;
    int y;
};

#endif
