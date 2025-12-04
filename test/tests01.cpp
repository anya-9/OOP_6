#include <gtest/gtest.h>
#include "factory.h"
#include "dragon.h"
#include "toad.h"
#include "knight.h"
#include "npc.h"
#include <filesystem>

class DungeonTest : public ::testing::Test {
protected:
    void SetUp() override {
        std::filesystem::remove("npc.txt");
        std::filesystem::remove("log.txt");
    }

    void TearDown() override {
        std::filesystem::remove("npc.txt");
        std::filesystem::remove("log.txt");
    }
};

TEST_F(DungeonTest, FactoryCreatesCorrectTypes) {
    auto dragon = factory(DragonType, "1", 10, 20);
    auto knight = factory(KnightType, "2", 30, 40);
    auto toad = factory(ToadType, "3", 50, 60);

    ASSERT_NE(dragon, nullptr);
    ASSERT_NE(knight, nullptr);
    ASSERT_NE(toad, nullptr);

    EXPECT_EQ(dragon->type, DragonType);
    EXPECT_EQ(knight->type, KnightType);
    EXPECT_EQ(toad->type, ToadType);

    EXPECT_EQ(dragon->name, "1");
    EXPECT_EQ(knight->name, "2");
    EXPECT_EQ(toad->name, "3");

    EXPECT_EQ(dragon->x, 10);
    EXPECT_EQ(toad->y, 60);
}

TEST_F(DungeonTest, SaveAndLoadPreservesData) {
    set_t original;
    original.insert(factory(DragonType, "10", 100, 150));
    original.insert(factory(KnightType, "20", 200, 250));
    original.insert(factory(ToadType, "30", 300, 350));

    save(original, "npc.txt");
    set_t loaded = load("npc.txt");

    EXPECT_EQ(loaded.size(), 3);

    auto it = loaded.begin();
    EXPECT_EQ((*it)->type, DragonType);
    EXPECT_EQ((*it)->name, "10");
    EXPECT_EQ((*it)->x, 100);
    EXPECT_EQ((*it)->y, 150);
    ++it;

    EXPECT_EQ((*it)->type, KnightType);
    EXPECT_EQ((*it)->name, "20");
    EXPECT_EQ((*it)->x, 200);
    EXPECT_EQ((*it)->y, 250);
    ++it;

    EXPECT_EQ((*it)->type, ToadType);
    EXPECT_EQ((*it)->name, "30");
    EXPECT_EQ((*it)->x, 300);
    EXPECT_EQ((*it)->y, 350);
}

TEST_F(DungeonTest, IsCloseWorksCorrectly) {
    auto npc1 = factory(DragonType, "A", 10, 10);
    auto npc2 = factory(KnightType, "B", 15, 15);

    EXPECT_TRUE(npc1->is_close(npc2, 10));
    EXPECT_FALSE(npc1->is_close(npc2, 5));
}  

TEST_F(DungeonTest, DragonKillsKnight) {
    auto dragon = factory(DragonType, "D", 10, 10);
    auto knight = factory(KnightType, "K", 10, 10);

    bool result = knight->accept(dragon);
    EXPECT_TRUE(result);
}

TEST_F(DungeonTest, KnightKillsDragon) {
    auto dragon = factory(DragonType, "D", 20, 20);
    auto knight = factory(KnightType, "K", 20, 20);

    bool result = dragon->accept(knight);
    EXPECT_TRUE(result);

}

TEST_F(DungeonTest, ToadKillsEveryone) {
    auto toad = factory (ToadType, "T1", 30, 30);
    auto dragon = factory(DragonType, "D", 30, 30);
    auto knight = factory(KnightType, "K", 30, 30);
    auto toad2 = factory (ToadType, "T2", 30, 30);

    EXPECT_TRUE(dragon->accept(toad));
    EXPECT_TRUE(knight->accept(toad));
    EXPECT_TRUE(toad2->accept(toad));  
}

TEST_F(DungeonTest, SameTypesDoNotKill) {
    auto d1 = factory(DragonType, "D1", 40, 40);
    auto d2 = factory(DragonType, "D2", 40, 40);
    EXPECT_FALSE(d2->accept(d1));

    auto k1 = factory(KnightType, "K1", 50, 50);
    auto k2 = factory(KnightType, "K2", 50, 50);
    EXPECT_FALSE(k2->accept(k1));
}

TEST_F(DungeonTest, FightFunctionKillsCorrectNPCs) {
    set_t npcs;
    npcs.insert(factory(DragonType, "D", 1, 1));
    npcs.insert(factory(KnightType, "K", 1, 1));
    npcs.insert(factory(ToadType, "T", 400, 400));

    auto dead = fight(npcs, 5);

    EXPECT_EQ(dead.size(), 2);
    EXPECT_EQ(npcs.size(), 3);

    for (const auto& d : dead) {
        npcs.erase(d);
    }
    EXPECT_EQ(npcs.size(), 1);
    EXPECT_EQ((*npcs.begin())->type, ToadType);
    EXPECT_EQ((*npcs.begin())->name, "T");
}