#ifndef ANIMAL_H
#define ANIMAL_H

#include <string>
#include "../organism.h"

class Ecosystem;

class Animal : public Organism {
public:
    void Grow() override;
    virtual void Act(Ecosystem& ecosystem) = 0;
    virtual bool Forage(Organism& foodTarget) = 0;
    virtual Animal* BreedWith(Animal& partner, const std::string& babyName) = 0;

    void Move(int dx, int dy);
    void Eat(int foodAmount);

    int GetAge() const;
    std::string GetName() const;
    int GetHealth() const;
    int GetSatiety() const;

    bool CanBreedWith(const Animal& otherAnimal) const;

protected:
    int maxAge;
    int matureAge;
    int breedInterval;
    int breedCooldown;

    std::string name;
    bool sex;
    int age;
    int health;
    int satiety;

    Animal(const std::string& animalName, int animalAge, bool animalSex, int animalX, int animalY,
           int animalMaxAge, int animalMatureAge, int animalBreedInterval);

    void PrintAnimalStatus(const std::string& animalType) const;
};

#endif
