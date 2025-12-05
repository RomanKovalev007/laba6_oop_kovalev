#pragma once
#include "npc.h"

class Squirrel : public NPC {
public:
    Squirrel(double x, double y, const std::string& name): NPC(x, y, name, NPCType::SQUIRREL) {}
    void accept(Visitor& v) override;
};

class Elf : public NPC {
public:
    Elf(double x, double y, const std::string& name): NPC(x, y, name, NPCType::ELF) {}
    void accept(Visitor& v) override;
};

class Bandit : public NPC {
public:
    Bandit(double x, double y, const std::string& name): NPC(x, y, name, NPCType::BANDIT) {}
    void accept(Visitor& v) override;
};