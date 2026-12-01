#ifndef SIMULATION_RULES_H
#define SIMULATION_RULES_H

namespace SimulationRules {

// 网格坐标从 0 开始，上界由大小推导。
inline constexpr int GridSize = 20;
inline constexpr int GridMaxCoordinate = GridSize - 1;

// 健康、饱腹与每月消耗。
inline constexpr int MaxHealth = 100;
inline constexpr int MaxSatiety = 100;
inline constexpr int MoveSatietyCost = 5;
inline constexpr int MonthlySatietyCost = 10;
inline constexpr int StarvationThreshold = 20;
inline constexpr int StarvationDamage = 25;
inline constexpr int MaxGrassPerMeal = 20;
inline constexpr int GrassCapacity = 100;
inline constexpr int GrassGrowth = 15;
inline constexpr int GrassPatchCount = GridSize * GridSize;

// 捕食与逃脱。
inline constexpr int HuntDistance = 2;
inline constexpr int EscapeChancePercent = 40;
inline constexpr int EscapeStep = 3;
inline constexpr int SheepNutritionMin = 30;
inline constexpr int SheepNutritionMax = 50;

// 月龄与繁殖规则。
inline constexpr int WolfMaxAge = 120;
inline constexpr int SheepMaxAge = 96;
inline constexpr int WolfMatureAge = 24;
inline constexpr int SheepMatureAge = 12;
inline constexpr int WolfBreedInterval = 12;
inline constexpr int SheepBreedInterval = 6;
inline constexpr int BreedDistance = 2;

inline constexpr int MaxAnimals = 1000;
inline constexpr int MaxOrganisms = 2 * MaxAnimals + GrassPatchCount;
inline constexpr int MaxRunMonths = 1200;

}

#endif
