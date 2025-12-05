#pragma once

#include <string>
#include <memory>

class Visitor;

enum class NPCType {
    SQUIRREL = 0,
    ELF = 1,
    BANDIT = 2 
};

class NPC {
protected:
    double x, y;
    std::string name;
    NPCType type;

public:
    NPC(double x, double y, const std::string& name, NPCType t): x(x), y(y), name(name), type(t) {}
    virtual ~NPC() = default;

    double getX() const { return x; }
    double getY() const { return y; }
    std::string getName() const { return name; }
    NPCType getType() const { return type; }

    virtual void accept(Visitor& v) = 0;
};