#include <gtest/gtest.h>
#include "dungeon.h"
#include "observer.h"
#include <stdexcept>
#include <vector>
#include <utility>

class TestObserver : public Observer {
public:
    std::vector<std::pair<std::string, std::string>> events;

    void onKill(const std::string& killer, const std::string& victim) override {
        events.emplace_back(killer, victim);
    }
};

TEST(BattleTest, ElfKillsBandit) {
    Dungeon d;
    TestObserver obs;
    d.addObserver(&obs);

    d.addNPC("ELF", 0, 0, "elf1");
    d.addNPC("BANDIT", 0, 1, "band1");

    d.battle(5.0);

    ASSERT_EQ(obs.events.size(), 1);
    EXPECT_EQ(obs.events[0].first, "elf1");
    EXPECT_EQ(obs.events[0].second, "band1");
}

TEST(BattleTest, BanditKillsSquirrel) {
    Dungeon d;
    TestObserver obs;
    d.addObserver(&obs);

    d.addNPC("BANDIT", 0, 0, "band1");
    d.addNPC("SQUIRREL", 0, 1, "sq1");

    d.battle(5.0);

    ASSERT_EQ(obs.events.size(), 1);
    EXPECT_EQ(obs.events[0].first, "band1");
    EXPECT_EQ(obs.events[0].second, "sq1");
}

TEST(BattleTest, SquirrelKillsElf) {
    Dungeon d;
    TestObserver obs;
    d.addObserver(&obs);

    d.addNPC("SQUIRREL", 0, 0, "sq1");
    d.addNPC("ELF", 0, 1, "elf1");

    d.battle(5.0);

    ASSERT_EQ(obs.events.size(), 1);
    EXPECT_EQ(obs.events[0].first, "sq1");
    EXPECT_EQ(obs.events[0].second, "elf1");
}

TEST(BattleTest, SameTypeDoNotFight) {
    Dungeon d;
    TestObserver obs;
    d.addObserver(&obs);

    d.addNPC("ELF", 0, 0, "elf1");
    d.addNPC("ELF", 0, 1, "elf2");

    d.battle(5.0);

    ASSERT_EQ(obs.events.size(), 0);
}

TEST(DungeonValidation, RejectsOutOfBoundsNPC) {
    Dungeon d;
    EXPECT_THROW(d.addNPC("ELF", 600, 0, "elf1"), std::runtime_error);
}

TEST(DungeonValidation, RejectsDuplicateNamesPerType) {
    Dungeon d;
    d.addNPC("BANDIT", 10, 10, "bandos");
    EXPECT_NO_THROW(d.addNPC("BANDIT", 11, 10, "band1"));
    EXPECT_THROW(d.addNPC("BANDIT", 12, 10, "bandos"), std::runtime_error);
}