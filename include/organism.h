#ifndef ORGANISM_H
#define ORGANISM_H

#include <string>
#include "common/position.h"

enum class Species { Wolf, Sheep, Grass };

class Organism {
public:
    virtual ~Organism() = default;  // 通过基类指针删除对象时，从实际类型开始析构。
    virtual Species GetSpecies() const = 0;
    virtual void Grow() = 0;
    virtual void PrintStatus() const = 0;

    bool IsAlive() const;
    Position GetPosition() const;

protected:
    Position position;
    bool alive;

    Organism(int positionX, int positionY);
    Organism(const Organism&) = default;
    Organism& operator=(const Organism&) = default;
    void PrintOrganismStatus(const std::string& organismType) const;
};

#endif
