#include "../include/ecosystem.h"
#include "../include/animals/wolf.h"
#include "../include/animals/sheep.h"
#include "../include/plants/grass.h"
#include "../include/common/simulation_rules.h"
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <cassert>
#include <type_traits>
#include <utility>
using SimulationRules::MaxAnimals;

static_assert(std::is_polymorphic<Organism>::value);
static_assert(std::has_virtual_destructor<Organism>::value);
static_assert(std::is_polymorphic<Animal>::value);
static_assert(std::is_polymorphic<Wolf>::value);
static_assert(std::is_polymorphic<Sheep>::value);
static_assert(std::is_polymorphic<Grass>::value);
static_assert(!std::is_copy_constructible<Ecosystem>::value);
static_assert(std::is_same<decltype(std::declval<Ecosystem&>().GetOrganismAt(0)), const Organism*>::value);

class TrackingWolf : public Wolf {
public:
    explicit TrackingWolf(int& counter)
        : Wolf("生命周期测试", 24, true, 0, 0), liveCounter(&counter) {
        ++*liveCounter;
    }
    ~TrackingWolf() override { --*liveCounter; }

private:
    int* liveCounter;
};

int main() {
    std::srand(42);
    std::ostringstream events;
    std::streambuf* original = std::cout.rdbuf(events.rdbuf());
    Position a(0, 0);
    Position b(1, 1);
    assert(a.DistanceTo(b) == 2);
    a.Move(-10, 30);
    int x, y;
    a.GetCoordinates(x, y);
    assert(x == 10 && y == 10);

    Wolf hunter("猎手", 24, true, 0, 0);
    Sheep distantTarget("远处的羊", 12, 40, false, 5, 0);
    assert(!hunter.Forage(distantTarget) && distantTarget.IsAlive());
    hunter.GetPosition().GetCoordinates(x, y);
    assert(x == 1 && y == 0);
    bool sawEscape = false, sawCatch = false;
    for (int i = 0; i < 100; ++i) {
        Wolf wolf("狼", 24, true, 0, 0);
        Sheep target("羊", 12, 40, false, 3, 0);
        bool caught = wolf.Forage(target);
        wolf.GetPosition().GetCoordinates(x, y);
        assert(x == 1 && y == 0);
        assert(caught != target.IsAlive());
        if (caught) sawCatch = true;
        else {
            sawEscape = true;
            assert(wolf.GetPosition().DistanceTo(target.GetPosition()) > 2);
        }
    }
    assert(sawEscape && sawCatch);
    assert(events.str().find("捉到了") != std::string::npos);
    distantTarget.BeHunted();
    assert(!hunter.Forage(distantTarget));
    hunter.GetPosition().GetCoordinates(x, y);
    assert(x == 1 && y == 0);

    Wolf oldWolf("老狼", 119, false, 0, 0);
    Sheep oldSheep("老羊", 95, 40, false, 0, 0);
    oldWolf.Grow();
    oldSheep.Grow();
    assert(!oldWolf.IsAlive() && !oldSheep.IsAlive());
    Wolf starving("饥饿狼", 0, false, 0, 0);
    for (int i = 0; i < 11; ++i) starving.Grow();
    assert(starving.IsAlive());
    starving.Grow();
    assert(!starving.IsAlive());

    Wolf hungry("饱腹测试", 0, false, 0, 0);
    assert(hungry.GetSatiety() == 100 && hungry.GetHealth() == 100);
    for (int i = 0; i < 8; ++i) hungry.Grow();
    assert(hungry.GetSatiety() == 20 && hungry.GetHealth() == 100);
    hungry.Grow();
    assert(hungry.GetSatiety() == 10 && hungry.GetHealth() == 75);
    hungry.Eat(40);
    hungry.Grow();
    assert(hungry.GetSatiety() == 40 && hungry.GetHealth() == 75);
    hungry.Move(1, 0);
    assert(hungry.GetSatiety() == 35);
    hungry.Eat(200);
    assert(hungry.GetSatiety() == 100);
    hungry.Eat(-20);
    assert(hungry.GetSatiety() == 100);
    for (int i = 0; i < 25; ++i) hungry.Move(1, 0);
    assert(hungry.GetSatiety() == 0);
    for (int i = 0; i < 3; ++i) hungry.Grow();
    assert(!hungry.IsAlive() && hungry.GetHealth() == 0);
    hungry.Eat(100);
    assert(hungry.GetSatiety() == 0);

    Sheep female("母羊", 12, 40, false, 5, 5);
    Sheep male("公羊", 12, 40, true, 6, 5);
    Sheep young("幼羊", 11, 40, true, 5, 5);
    Sheep distant("远羊", 12, 40, true, 19, 19);
    Sheep sameSex("母羊2", 12, 40, false, 5, 5);
    assert(female.CanBreedWith(male));

    Wolf motherWolf("母狼", 24, false, 5, 5);
    Wolf fatherWolf("公狼", 24, true, 5, 5);
    Wolf youngWolf("幼狼", 23, true, 5, 5);
    assert(motherWolf.CanBreedWith(fatherWolf));
    assert(!motherWolf.CanBreedWith(youngWolf));
    assert(motherWolf.BreedWith(youngWolf, "不应出生") == nullptr);
    assert(motherWolf.CanBreedWith(fatherWolf));
    Animal& wolfParent = motherWolf;
    Animal* wolfBaby = wolfParent.BreedWith(fatherWolf, "幼狼");
    assert(dynamic_cast<Wolf*>(wolfBaby) != nullptr);
    assert(wolfBaby != nullptr && wolfBaby->IsAlive());
    delete wolfBaby;
    assert(!motherWolf.CanBreedWith(fatherWolf));
    assert(!fatherWolf.CanBreedWith(motherWolf));
    assert(motherWolf.BreedWith(fatherWolf, "冷却期间") == nullptr);
    for (int i = 0; i < 11; ++i) {
        motherWolf.Grow();
        motherWolf.Eat(20);
        fatherWolf.Grow();
        fatherWolf.Eat(20);
    }
    assert(!motherWolf.CanBreedWith(fatherWolf));
    motherWolf.Grow();
    fatherWolf.Grow();
    assert(motherWolf.CanBreedWith(fatherWolf));
    assert(!female.CanBreedWith(young));
    assert(!female.CanBreedWith(distant));
    assert(!female.CanBreedWith(sameSex));
    assert(!female.CanBreedWith(hunter));
    assert(female.BreedWith(young, "不应出生") == nullptr);
    assert(female.CanBreedWith(male));
    Animal& sheepParent = female;
    Animal* sheepBaby = sheepParent.BreedWith(male, "幼羊");
    assert(dynamic_cast<Sheep*>(sheepBaby) != nullptr);
    assert(sheepBaby != nullptr && sheepBaby->IsAlive());
    delete sheepBaby;
    assert(!female.CanBreedWith(male));
    assert(!male.CanBreedWith(female));
    for (int i = 0; i < 6; ++i) {
        female.Grow(); female.Eat(20);
        male.Grow(); male.Eat(20);
    }
    assert(female.CanBreedWith(male));

    assert(female.BreedWith(hunter, "不同物种") == nullptr);
    assert(hunter.BreedWith(female, "不同物种") == nullptr);

    Grass patch(5, 5, 10);
    Organism& plant = patch;
    assert(plant.GetSpecies() == Species::Grass && plant.IsAlive());
    Sheep grazer("吃草测试", 12, 40, false, 5, 5);
    grazer.Grow();
    assert(grazer.GetSatiety() == 90);
    assert(grazer.Forage(patch));
    assert(patch.GetAmount() == 0 && grazer.GetSatiety() == 100);
    assert(!grazer.Forage(patch));
    plant.Grow();
    assert(patch.GetAmount() == SimulationRules::GrassGrowth);
    assert(patch.Consume(-1) == 0);
    assert(patch.Consume(1000) == SimulationRules::GrassGrowth);
    for (int i = 0; i < 20; ++i) plant.Grow();
    assert(patch.GetAmount() == SimulationRules::GrassCapacity);
    Grass farGrass(19, 19, 50);
    assert(!grazer.Forage(farGrass) && farGrass.GetAmount() == 50);
    grazer.BeHunted();
    assert(!grazer.Forage(patch));
    Grass negativeGrass(0, 0, -100);
    Grass excessiveGrass(0, 0, 1000);
    assert(negativeGrass.GetAmount() == 0);
    assert(excessiveGrass.GetAmount() == SimulationRules::GrassCapacity);
    {
        Ecosystem emptyPrairie;
        Sheep unfed("无草的羊", 0, 40, false, 0, 0);
        Animal& animal = unfed;
        for (int i = 0; i < 20; ++i) {
            animal.Grow();
            animal.Act(emptyPrairie);
        }
        assert(!unfed.IsAlive() && unfed.GetHealth() == 0);
    }

    {
        Ecosystem prairie;
        Grass* firstPatch = new Grass(0, 0, 0);
        prairie.Add(firstPatch);

        bool duplicateRejected = false;
        try {
            prairie.Add(new Grass(0, 0, 50));
        } catch (const std::invalid_argument&) {
            duplicateRejected = true;
        }
        assert(duplicateRejected);
        assert(prairie.GetStoredCount() == 1);
        assert(prairie.GetAliveCount(Species::Grass) == 1);
        assert(prairie.GetTotalGrass() == 0);
        assert(prairie.GetGrassAt(Position(0, 0)) == firstPatch);
    }

    int livingTracked = 0;
    {
        Ecosystem prairie;
        TrackingWolf* tracked = new TrackingWolf(livingTracked);
        prairie.Add(tracked);
        prairie.Add(new Sheep("近羊", 12, 40, false, 1, 0));
        prairie.Add(new Sheep("远羊", 12, 40, false, 5, 0));
        prairie.Add(new Grass(0, 0, 35));
        assert(prairie.GetStoredCount() == 4 && livingTracked == 1);
        assert(prairie.GetAliveCount(Species::Wolf) == 1);
        assert(prairie.GetAliveCount(Species::Sheep) == 2);
        assert(prairie.GetTotalGrass() == 35);
        assert(prairie.GetOrganismAt(-1) == nullptr && prairie.GetOrganismAt(4) == nullptr);
        const Ecosystem& constPrairie = prairie;
        assert(constPrairie.GetOrganismAt(0) == tracked);
        Organism* nearest = prairie.FindNearest(Position(0, 0), Species::Sheep);
        assert(dynamic_cast<Animal*>(nearest)->GetName() == "近羊");
        dynamic_cast<Sheep*>(nearest)->BeHunted();
        assert(dynamic_cast<Animal*>(prairie.FindNearest(Position(0, 0), Species::Sheep))->GetName() == "远羊");
        prairie.RemoveDead();
        assert(prairie.GetStoredCount() == 3 && prairie.GetOrganismAt(3) == nullptr);
        std::size_t start = events.str().size();
        prairie.PrintStatus(true);
        std::string printed = events.str().substr(start);
        assert(printed.find("大灰狼：") != std::string::npos);
        assert(printed.find("小绵羊：") != std::string::npos);
        assert(printed.find("草地： | 位置：") != std::string::npos);
    }
    assert(livingTracked == 0); // 生态系统析构通过 Organism* 正确调用派生类析构。
    Organism* baseOwned = new TrackingWolf(livingTracked);
    delete baseOwned;
    assert(livingTracked == 0);

    Ecosystem system;
    assert(!system.IsInitialized() && system.GetMonth() == 0);
    system.Initialize(0, 0);
    assert(system.IsInitialized());
    assert(system.GetAliveCount(Species::Grass) == SimulationRules::GrassPatchCount);
    bool grassPositions[SimulationRules::GridSize][SimulationRules::GridSize]{};
    int expectedGrass = 0;
    for (int i = 0; i < system.GetStoredCount(); ++i) {
        const Grass* field = dynamic_cast<const Grass*>(system.GetOrganismAt(i));
        assert(field != nullptr);
        assert(system.GetGrassAt(field->GetPosition()) == field);
        field->GetPosition().GetCoordinates(x, y);
        assert(!grassPositions[x][y]);
        grassPositions[x][y] = true;
        int grown = field->GetAmount() + SimulationRules::GrassGrowth;
        expectedGrass += grown > SimulationRules::GrassCapacity ? SimulationRules::GrassCapacity : grown;
    }
    system.RunMonths(1);
    assert(system.GetMonth() == 1 && system.GetTotalGrass() == expectedGrass);

    // 使用公开接口运行，检查新生儿当月不行动，且下一月正常成长。
    std::srand(42);
    system.Initialize(0, 50);
    system.RunMonths(1);
    std::string newbornName;
    for (int i = 0; i < system.GetStoredCount(); ++i) {
        const Animal* animal = dynamic_cast<const Animal*>(system.GetOrganismAt(i));
        if (animal != nullptr && animal->GetAge() == 0) {
            assert(animal->GetSatiety() == SimulationRules::MaxSatiety);
            newbornName = animal->GetName();
            break;
        }
    }
    assert(!newbornName.empty());
    system.RunMonths(1);
    bool foundNewborn = false;
    for (int i = 0; i < system.GetStoredCount(); ++i) {
        const Organism* organism = system.GetOrganismAt(i);
        const Animal* animal = dynamic_cast<const Animal*>(organism);
        if (animal != nullptr && animal->GetName() == newbornName) {
            assert(animal->GetAge() == 1);
            foundNewborn = true;
        }
    }
    assert(foundNewborn);

    // 单独测试草原容量，不借助生态系统的查询接口修改内部对象。
    {
        Ecosystem prairie;
        for (int i = 0; i < MaxAnimals; ++i)
            prairie.Add(new Sheep("容量测试" + std::to_string(i), 12, 40, i != 0, 0, 0));
        Sheep* overflow = new Sheep("超出容量", 12, 40, true, 0, 0);
        bool capacityRejected = false;
        try { prairie.Add(overflow); } catch (const std::length_error&) { capacityRejected = true; }
        assert(capacityRejected);
        assert(!prairie.HasRoom(Species::Sheep));
        const Animal* first = dynamic_cast<const Animal*>(prairie.GetOrganismAt(0));
        const Animal* second = dynamic_cast<const Animal*>(prairie.GetOrganismAt(1));
        assert(first->CanBreedWith(*second));
    }
    system.Initialize(MaxAnimals, MaxAnimals);
    assert(system.GetMonth() == 0 && system.IsInitialized());
    assert(system.GetStoredCount() == SimulationRules::MaxOrganisms);
    assert(system.GetAliveCount(Species::Wolf) == MaxAnimals);
    assert(system.GetAliveCount(Species::Sheep) == MaxAnimals);
    assert(!system.HasRoom(Species::Grass));
    system.Initialize(0, 0);
    assert(system.GetMonth() == 0);
    assert(system.GetStoredCount() == SimulationRules::GrassPatchCount);

    // 多个随机种子下连续运行，检查所有物种与生存状态的不变量。
    for (unsigned seed : {42u, 123u, 2026u}) {
        std::srand(seed);
        system.Initialize(3, 12);
        for (int month = 1; month <= 150; ++month) {
            system.RunMonths(1);
            const Ecosystem& prairie = system;
            assert(system.GetMonth() == month);
            assert(prairie.GetAliveCount(Species::Wolf) <= MaxAnimals);
            assert(prairie.GetAliveCount(Species::Sheep) <= MaxAnimals);
            assert(prairie.GetAliveCount(Species::Grass) == SimulationRules::GrassPatchCount);
            for (int i = 0; i < prairie.GetStoredCount(); ++i) {
                const Organism* organism = prairie.GetOrganismAt(i);
                assert(organism != nullptr && organism->IsAlive());
                organism->GetPosition().GetCoordinates(x, y);
                assert(x >= 0 && x < SimulationRules::GridSize);
                assert(y >= 0 && y < SimulationRules::GridSize);
                const Animal* animal = dynamic_cast<const Animal*>(organism);
                if (animal != nullptr) {
                    assert(animal->GetHealth() > 0 && animal->GetHealth() <= SimulationRules::MaxHealth);
                    assert(animal->GetSatiety() >= 0 && animal->GetSatiety() <= SimulationRules::MaxSatiety);
                }
                const Grass* grass = dynamic_cast<const Grass*>(organism);
                if (grass != nullptr)
                    assert(grass->GetAmount() >= 0 && grass->GetAmount() <= SimulationRules::GrassCapacity);
            }
        }
    }
    assert(events.str().find("吃草") != std::string::npos);
    assert(events.str().find("逃过了") != std::string::npos);
    assert(events.str().find("生下了") != std::string::npos);
    assert(events.str().find("年老死亡") != std::string::npos);
    assert(events.str().find("长期饥饿死亡") != std::string::npos);
    system.Clear();
    assert(!system.IsInitialized() && system.GetMonth() == 0 && system.GetStoredCount() == 0);
    std::cout.rdbuf(original);
    std::cout << "All simulation rule tests passed.\n";
}
