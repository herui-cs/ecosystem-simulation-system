#include "../../include/animals/sheep.h"

#include <iostream>

Sheep::Sheep(const std::string& sheepName, int sheepAge, int nutritionValue) {
    name = sheepName;
    sex = false;
    age = sheepAge;
    health = 100;
    hunger = 0;
    nutrition = nutritionValue;
    alive = true;
}

void Sheep::Move(int dx, int dy) {
    position.Move(dx, dy);
    hunger += 5;
}

void Sheep::Eat(int food) {
    hunger -= food;
    if (hunger < 0) {
        hunger = 0;
    }
}

void Sheep::GrowOlder() {
    age++;
    hunger += 10;
    if (hunger > 100) {
        health -= 10;
    }
}

void Sheep::BeHunted() {
    alive = false;
}

int Sheep::GetNutrition() const {
    return nutrition;
}

bool Sheep::IsAlive() const {
    if (alive) {
        return true;
    } else {
        return false;
    }
}

std::string Sheep::GetName() const {
    return name;
}

void Sheep::PrintStatus() const {
    int x;
    int y;
    position.GetPosition(x, y);

    std::cout << "Sheep: " << name
              << '\n'
              << "Age: " << age
              << '\n'
              << "Health: " << health
              << '\n'
              << "Hunger: " << hunger
              << '\n'
              << "Nutrition: " << nutrition
              << '\n'
              << "Position: (" << x << ", " << y
              << ")\n"
              << "Alive: " << (alive ? "Yes" : "No")
              << '\n';
}
