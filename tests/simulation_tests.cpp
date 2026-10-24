#define main ecosystem_main
#include "../src/main.cpp"
#undef main
#include <cassert>
#include <type_traits>

static_assert(!std::is_polymorphic<Animal>::value);
static_assert(!std::is_polymorphic<Wolf>::value);
static_assert(!std::is_polymorphic<Sheep>::value);

class TestWolf : public Wolf {
public:
    using Wolf::Wolf;

    int GetSatiety() const {
        return satiety;
    }

    int GetHealth() const {
        return health;
    }
};

int main() {
    std::srand(42);
    std::ostringstream events;
    std::streambuf* original = std::cout.rdbuf(events.rdbuf());
    Position a, b;
    a.SetPosition(0, 0);
    b.SetPosition(1, 1);
    assert(a.DistanceTo(b) == 2);
    a.Move(-10, 30);
    int x, y;
    a.GetPosition(x, y);
    assert(x == 0 && y == 19);

    Wolf hunter("猎手", 24, true, 0, 0);
    Sheep distantTarget("远处的羊", 12, 40, false, 5, 0);
    assert(!hunter.Hunt(distantTarget) && distantTarget.IsAlive());
    hunter.GetPosition(x, y);
    assert(x == 1 && y == 0);
    bool sawEscape = false, sawCatch = false;
    for (int i = 0; i < 100; ++i) {
        Wolf wolf("狼", 24, true, 0, 0);
        Sheep target("羊", 12, 40, false, 3, 0);
        bool caught = wolf.Hunt(target);
        wolf.GetPosition(x, y);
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
    assert(!hunter.Hunt(distantTarget));
    hunter.GetPosition(x, y);
    assert(x == 1 && y == 0);

    Wolf oldWolf("老狼", 119, false, 0, 0);
    Sheep oldSheep("老羊", 95, 40, false, 0, 0);
    oldWolf.GrowOlder();
    oldSheep.GrowOlder();
    assert(!oldWolf.IsAlive() && !oldSheep.IsAlive());
    Wolf starving("饥饿狼", 0, false, 0, 0);
    for (int i = 0; i < 11; ++i) starving.GrowOlder();
    assert(starving.IsAlive());
    starving.GrowOlder();
    assert(!starving.IsAlive());

    TestWolf hungry("饱腹测试", 0, false, 0, 0);
    assert(hungry.GetSatiety() == 100 && hungry.GetHealth() == 100);
    for (int i = 0; i < 8; ++i) hungry.GrowOlder();
    assert(hungry.GetSatiety() == 20 && hungry.GetHealth() == 100);
    hungry.GrowOlder();
    assert(hungry.GetSatiety() == 10 && hungry.GetHealth() == 75);
    hungry.Eat(40);
    hungry.GrowOlder();
    assert(hungry.GetSatiety() == 40 && hungry.GetHealth() == 75);
    hungry.Move(1, 0);
    assert(hungry.GetSatiety() == 35);
    hungry.Eat(200);
    assert(hungry.GetSatiety() == 100);
    hungry.Eat(-20);
    assert(hungry.GetSatiety() == 100);
    for (int i = 0; i < 25; ++i) hungry.Move(1, 0);
    assert(hungry.GetSatiety() == 0);
    for (int i = 0; i < 3; ++i) hungry.GrowOlder();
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
    Wolf* wolfBaby = motherWolf.BreedWith(fatherWolf, "幼狼");
    assert(wolfBaby != nullptr && wolfBaby->IsAlive());
    delete wolfBaby;
    assert(!motherWolf.CanBreedWith(fatherWolf));
    assert(!fatherWolf.CanBreedWith(motherWolf));
    assert(motherWolf.BreedWith(fatherWolf, "冷却期间") == nullptr);
    for (int i = 0; i < 11; ++i) {
        motherWolf.GrowOlder();
        motherWolf.Eat(20);
        fatherWolf.GrowOlder();
        fatherWolf.Eat(20);
    }
    assert(!motherWolf.CanBreedWith(fatherWolf));
    motherWolf.GrowOlder();
    fatherWolf.GrowOlder();
    assert(motherWolf.CanBreedWith(fatherWolf));
    assert(!female.CanBreedWith(young));
    assert(!female.CanBreedWith(distant));
    assert(!female.CanBreedWith(sameSex));
    assert(!female.CanBreedWith(hunter));
    assert(female.BreedWith(young, "不应出生") == nullptr);
    assert(female.CanBreedWith(male));
    Sheep* sheepBaby = female.BreedWith(male, "幼羊");
    assert(sheepBaby != nullptr && sheepBaby->IsAlive());
    delete sheepBaby;
    assert(!female.CanBreedWith(male));
    assert(!male.CanBreedWith(female));
    for (int i = 0; i < 6; ++i) {
        female.GrowOlder(); female.Eat(20);
        male.GrowOlder(); male.Eat(20);
    }
    assert(female.CanBreedWith(male));

    Sheep** flock = new Sheep*[MaxAnimals]{};
    flock[0] = new Sheep("母羊", 12, 40, false, 5, 5);
    flock[1] = new Sheep("公羊", 12, 40, true, 5, 6);
    int count = 2, nextId = 3;
    Breed(flock, count, nextId, "羊");
    assert(count == 3 && nextId == 4 && flock[2]->IsAlive());
    Breed(flock, count, nextId, "羊");
    assert(count == 3);
    flock[0]->BeHunted();
    RemoveDead(flock, count);
    assert(count == 2 && flock[2] == nullptr);
    Clear(flock, count);
    assert(count == 0);
    for (int i = 0; i < MaxAnimals; ++i)
        flock[count++] = new Sheep("容量测试", 12, 40, i == 0, 5, 5);
    assert(flock[0]->CanBreedWith(*flock[1]));
    const int previousId = nextId;
    Breed(flock, count, nextId, "羊");
    assert(count == MaxAnimals && nextId == previousId);
    assert(flock[0]->CanBreedWith(*flock[1]));
    Clear(flock, count);
    delete[] flock;

    Wolf** wolves = new Wolf*[MaxAnimals]{};
    flock = new Sheep*[MaxAnimals]{};
    int wolfCount = 1, sheepCount = 2, nextWolf = 2, nextSheep = 3;
    wolves[0] = new Wolf("狼1", 24, true, 5, 5);
    flock[0] = new Sheep("羊1", 12, 40, true, 5, 5);
    flock[1] = new Sheep("羊2", 12, 40, false, 5, 6);
    for (int month = 1; month <= 150; ++month) {
        RunMonth(wolves, wolfCount, flock, sheepCount, nextWolf, nextSheep, month);
        assert(wolfCount >= 0 && wolfCount <= MaxAnimals);
        assert(sheepCount >= 0 && sheepCount <= MaxAnimals);
        for (int i = 0; i < wolfCount; ++i) assert(wolves[i]->IsAlive());
        for (int i = 0; i < sheepCount; ++i) assert(flock[i]->IsAlive());
    }
    Clear(wolves, wolfCount);
    Clear(flock, sheepCount);
    delete[] wolves;
    delete[] flock;
    std::cout.rdbuf(original);
    std::cout << "All simulation rule tests passed.\n";
}
