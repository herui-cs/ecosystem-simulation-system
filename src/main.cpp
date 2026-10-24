#include "../include/animals/wolf.h"
#include "../include/animals/sheep.h"
#include "../include/common/simulation_rules.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif

using SimulationRules::MaxAnimals;

bool ReadInt(const std::string& prompt, int minimum, int maximum, int& value) {
    std::string line;

    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) return false;
        std::istringstream input(line);
        char extra;
        if ((input >> value) && !(input >> extra) && value >= minimum && value <= maximum)
            return true;
        std::cout << "输入无效，请输入 " << minimum << " 到 " << maximum << " 之间的整数。\n";
    }
}

template<class T>
void RemoveDead(T** animals, int& count) {
    int remaining = 0;

    for (int i = 0; i < count; ++i) {
        if (animals[i]->IsAlive()) animals[remaining++] = animals[i];
        else delete animals[i];
    }

    for (int i = remaining; i < count; ++i) animals[i] = nullptr;
    count = remaining;
}

template<class T>
void Clear(T** animals, int& count) {
    for (int i = 0; i < count; ++i) {
        delete animals[i];
        animals[i] = nullptr;
    }

    count = 0;
}

template<class T>
void Breed(T** animals, int& count, int& nextId, const std::string& species) {
    const int parentCount = count;
    for (int i = 0; i < parentCount; ++i) {
        for (int j = i + 1; j < parentCount; ++j) {
            if (count >= MaxAnimals) {
                std::cout << species << " 的数量已达到 " << MaxAnimals << " 只，暂停新增。\n";
                return;
            }
            if (!animals[i]->CanBreedWith(*animals[j])) continue;
            int x, y;
            animals[i]->GetPosition(x, y);
            const std::string babyName = species + std::to_string(nextId);
            T* baby = animals[i]->BreedWith(*animals[j], babyName);
            if (baby == nullptr) continue;

            animals[count++] = baby;
            ++nextId;
            std::cout << animals[i]->GetName() << " 与 " << animals[j]->GetName()
                      << " 生下了 " << babyName << "，位置为 (" << x << ", " << y << ")。\n";
            break;
        }
    }
}

void PrintStatus(Wolf** wolves, int wolfCount, Sheep** sheep, int sheepCount, int month) {
    std::cout << "\n===== 青青草原：第 " << month << " 月 =====\n"
              << "大灰狼数量：" << wolfCount << "，小绵羊数量：" << sheepCount << '\n';

    for (int i = 0; i < wolfCount; ++i) {
        wolves[i]->PrintStatus();
    }

    for (int i = 0; i < sheepCount; ++i) {
        sheep[i]->PrintStatus();
    }
}

void RunMonth(Wolf** wolves, int& wolfCount, Sheep** sheep, int& sheepCount,
              int& nextWolfId, int& nextSheepId, int month) {
    std::cout << "\n--- 第 " << month << " 月 ---\n";

    for (int i = 0; i < wolfCount; ++i) wolves[i]->GrowOlder();

    for (int i = 0; i < sheepCount; ++i) sheep[i]->GrowOlder();
    RemoveDead(wolves, wolfCount);
    RemoveDead(sheep, sheepCount);

    for (int i = 0; i < sheepCount; ++i) {
        sheep[i]->Move(std::rand() % 3 - 1, std::rand() % 3 - 1);
        sheep[i]->Eat(SimulationRules::GrassNutrition);
    }

    for (int i = 0; i < wolfCount; ++i) {
        Sheep* nearest = nullptr;
        int nearestDistance = 2 * SimulationRules::GridMaxCoordinate + 1;
        for (int j = 0; j < sheepCount; ++j) {
            if (!sheep[j]->IsAlive()) continue;
            int distance = wolves[i]->GetPosition().DistanceTo(sheep[j]->GetPosition());
            if (distance < nearestDistance) {
                nearestDistance = distance;
                nearest = sheep[j];
            }
        }
        if (nearest != nullptr) {
            wolves[i]->Hunt(*nearest);
        } else {
            wolves[i]->Move(std::rand() % 3 - 1, std::rand() % 3 - 1);
        }
    }

    RemoveDead(sheep, sheepCount);

    Breed(wolves, wolfCount, nextWolfId, "狼");
    Breed(sheep, sheepCount, nextSheepId, "羊");

    std::cout << "本月结束：狼 " << wolfCount << " 只，羊 " << sheepCount << " 只。\n";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    Wolf** wolves = new Wolf*[MaxAnimals]{};
    Sheep** sheep = new Sheep*[MaxAnimals]{};
    int wolfCount = 0, sheepCount = 0, month = 0;
    int nextWolfId = 1, nextSheepId = 1;
    bool initialized = false;

    std::cout << "欢迎来到青青草原！每个模拟时间步代表 1 个月。\n";

    while (true) {
        std::cout << "\n"
                     "1. 初始化/重新初始化草原\n"
                     "2. 输入时间并自动运行\n"
                     "3. 查看当前情况\n"
                     "0. 退出\n";
        int choice;
        if (!ReadInt("请选择：", 0, 3, choice) || choice == 0) break;
        if (choice == 1) {
            int initialWolfNum, initialSheepNum;
            if (!ReadInt("大灰狼数量（0~" + std::to_string(MaxAnimals) + "）：", 0, MaxAnimals, initialWolfNum) ||
                !ReadInt("小绵羊数量（0~" + std::to_string(MaxAnimals) + "）：", 0, MaxAnimals, initialSheepNum)) break;
            Clear(wolves, wolfCount);
            Clear(sheep, sheepCount);
            month = 0;
            nextWolfId = nextSheepId = 1;
            for (int i = 0; i < initialWolfNum; ++i) {
                wolves[wolfCount++] = new Wolf("狼" + std::to_string(nextWolfId++),
                    std::rand() % SimulationRules::WolfMaxAge, std::rand() % 2 != 0,
                    std::rand() % SimulationRules::GridSize, std::rand() % SimulationRules::GridSize);
            }
            for (int i = 0; i < initialSheepNum; ++i) {
                sheep[sheepCount++] = new Sheep("羊" + std::to_string(nextSheepId++),
                    std::rand() % SimulationRules::SheepMaxAge,
                    SimulationRules::SheepNutritionMin
                        + std::rand() % (SimulationRules::SheepNutritionMax - SimulationRules::SheepNutritionMin + 1),
                    std::rand() % 2 != 0, std::rand() % SimulationRules::GridSize,
                    std::rand() % SimulationRules::GridSize);
            }
            initialized = true;
            PrintStatus(wolves, wolfCount, sheep, sheepCount, month);
        } else if (!initialized) {
            std::cout << "请先选择选项 1 初始化草原。\n";
        } else if (choice == 2) {
            int duration;
            if (!ReadInt("运行多少个月（1~" + std::to_string(SimulationRules::MaxRunMonths) + "）：",
                         1, SimulationRules::MaxRunMonths, duration)) break;
            for (int i = 0; i < duration; ++i) {
                if (wolfCount == 0 && sheepCount == 0) {
                    std::cout << "草原已无生物，提前结束本次运行。\n";
                    break;
                }
                RunMonth(wolves, wolfCount, sheep, sheepCount, nextWolfId, nextSheepId, ++month);
            }
            PrintStatus(wolves, wolfCount, sheep, sheepCount, month);
        } else {
            PrintStatus(wolves, wolfCount, sheep, sheepCount, month);
        }
    }

    Clear(wolves, wolfCount);
    Clear(sheep, sheepCount);
    delete[] wolves;
    delete[] sheep;

    std::cout << "已释放所有生物对象，再见！\n";
    return 0;
}
