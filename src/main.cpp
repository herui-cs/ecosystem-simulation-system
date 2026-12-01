#include "../include/ecosystem.h"
#include "../include/common/simulation_rules.h"
#include <cstdlib>
#include <ctime>
#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif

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

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    try {
        Ecosystem ecosystem;
        std::cout << "欢迎来到青青草原！每个模拟时间步代表 1 个月。\n";
        while (true) {
            std::cout << "\n"
                         "1. 初始化/重新初始化草原\n"
                         "2. 输入时间并自动运行\n"
                         "3. 查看当前情况\n"
                         "4. 查看当前情况及每块草地\n"
                         "0. 退出\n";
            int choice;
            if (!ReadInt("请选择：", 0, 4, choice) || choice == 0) break;
            if (choice == 1) {
                int wolves, sheep;
                if (!ReadInt("大灰狼数量（0~" + std::to_string(SimulationRules::MaxAnimals) + "）：",
                             0, SimulationRules::MaxAnimals, wolves) ||
                    !ReadInt("小绵羊数量（0~" + std::to_string(SimulationRules::MaxAnimals) + "）：",
                             0, SimulationRules::MaxAnimals, sheep)) break;
                ecosystem.Initialize(wolves, sheep);
                ecosystem.PrintStatus();
            } else if (!ecosystem.IsInitialized()) {
                std::cout << "请先选择选项 1 初始化草原。\n";
            } else if (choice == 2) {
                int duration;
                if (!ReadInt("运行多少个月（1~" + std::to_string(SimulationRules::MaxRunMonths) + "）：",
                             1, SimulationRules::MaxRunMonths, duration)) break;
                ecosystem.RunMonths(duration);
                ecosystem.PrintStatus();
            } else {
                ecosystem.PrintStatus(choice == 4);
            }
        }
        std::cout << "再见！\n";
    } catch (const std::exception& error) {
        std::cerr << "模拟未能完成：" << error.what() << '\n';
        return 1;
    }
    return 0;
}
