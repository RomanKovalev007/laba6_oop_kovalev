#include <gtest/gtest.h>
#include "factories.h"

TEST(FactoryTest, CreateElf) {
    auto npc = NPCFactory::create("ELF", 10, 20, "elf1");

    EXPECT_EQ(npc->getType(), NPCType::ELF);
    EXPECT_EQ(npc->getName(), "elf1");
    EXPECT_DOUBLE_EQ(npc->getX(), 10);
    EXPECT_DOUBLE_EQ(npc->getY(), 20);
}

TEST(FactoryTest, CreateBandit) {
    auto npc = NPCFactory::create("BANDIT", 5, 7, "band1");
    EXPECT_EQ(npc->getType(), NPCType::BANDIT);
}

TEST(FactoryTest, CreateSquirrelFromFile) {
    auto npc = FileNPCFactory::createFromLine("SQUIRREL sq1 1 2");
    EXPECT_EQ(npc->getType(), NPCType::SQUIRREL);
    EXPECT_EQ(npc->getName(), "sq1");
}

TEST(FactoryTest, MalformedLineThrows) {
    EXPECT_THROW(FileNPCFactory::createFromLine("ELF elf1 1"), std::runtime_error);
}