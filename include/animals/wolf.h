#ifndef WOLF_H
#define WOLF_H

#include "animal.h"

class Sheep;

class Wolf : public Animal {
public:
    Wolf(const std::string& wolfName, int wolfAge, bool wolfSex, int wolfX, int wolfY);

    bool Hunt(Sheep& sheep);

    Wolf* BreedWith(Wolf& other, const std::string& babyName);

    void PrintStatus() const;
};

#endif
