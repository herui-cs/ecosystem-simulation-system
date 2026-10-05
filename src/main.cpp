#include "../include/animals/wolf.h"
#include "../include/animals/sheep.h"

#include <iostream>
#include <vector>

// 在羊群中寻找第一只还活着的羊，并让狼捕猎它
bool HuntFirstAlive(Wolf& wolf, std::vector<Sheep>& flock) {
    // 范围 for 循环，依次取出 flock 羊群里的每一只羊，并把当前这只羊叫作 sheep
    // 范围 for 循环语句头模板: for (元素类型 变量名 : 容器或范围)
    for (Sheep& sheep : flock) {
        if (sheep.IsAlive()) {
            wolf.Hunt(sheep);
            return true;
        }
    }
    return false;
}

int main() {
    Wolf wolf("Alpha", 3);

    wolf.PrintStatus();
    wolf.Move(2, 1);
    wolf.GrowOlder();

    // vector 是 C++ 标准模板库(STL)中的一种可动态增减元素、按下标顺序访问的容器
    std::vector<Sheep> flock;

    // 使用 emplace 在容器指定位置直接构造对象，此处为在末尾构造
    flock.emplace_back("Dolly", 2, 20);
    flock.emplace_back("Molly", 1, 15);

    flock[0].Move(1, 1);
    flock[0].GrowOlder();
    flock[0].Eat(3);
    flock[0].PrintStatus();

    if (!HuntFirstAlive(wolf, flock)) {
        std::cout << "No alive sheep to hunt.\n";
    }

    for (const Sheep& sheep : flock) {
        std::cout << "Sheep " << sheep.GetName()
                  << (sheep.IsAlive() ? " is alive.\n" : " was eaten.\n");      // 此处括号明确让条件运算符先选择文本再输出
        sheep.PrintStatus();
    }

    std::cout << "Flock size: " << flock.size() << '\n';
    wolf.PrintStatus();
    return 0;
}
