#include "../include/animals/wolf.h"
#include "../include/animals/sheep.h"

#include <iostream>

int main() {
    Wolf wolf("Alpha", 3);

    wolf.PrintStatus();
    wolf.Move(2, 1);
    wolf.GrowOlder();

    Sheep sheep("Dolly", 2, 20);
    sheep.Move(1, 1);
    sheep.GrowOlder();
    sheep.Eat(3);
    sheep.PrintStatus();
    wolf.Hunt(sheep);

    std::cout << "Sheep " << sheep.GetName()
              << (sheep.IsAlive() ? " is alive.\n" : " was eaten.\n");
    sheep.PrintStatus();
    wolf.PrintStatus();
    return 0;
}