#ifndef ECOSYSTEM_H
#define ECOSYSTEM_H

#include "common/simulation_rules.h"
#include "organism.h"

class Grass;

class Ecosystem {
public:
    Ecosystem();
    ~Ecosystem();
    Ecosystem(const Ecosystem&) = delete;
    Ecosystem& operator=(const Ecosystem&) = delete;

    void Initialize(int wolfCount, int sheepCount);
    void Clear();
    void RunMonths(int duration);
    void PrintStatus(bool includeGrass = false) const;
    bool IsInitialized() const;
    int GetMonth() const;

    // 接管新建且存活的生物。同一个对象只交给生态系统一次。
    void Add(Organism* organism);
    bool HasRoom(Species species) const;
    void RemoveDead();
    int GetStoredCount() const;
    int GetAliveCount(Species species) const;
    int GetTotalGrass() const;
    const Organism* GetOrganismAt(int index) const;
    Grass* GetGrassAt(const Position& position);
    Organism* FindNearest(const Position& position, Species species);

private:
    Organism* organisms[SimulationRules::MaxOrganisms]{};
    Grass* grassByPosition[SimulationRules::GridSize][SimulationRules::GridSize]{};
    int count;
    int month;
    int nextWolfId;
    int nextSheepId;
    bool initialized;

    void Act(Species species);
    void Breed();
};

#endif
