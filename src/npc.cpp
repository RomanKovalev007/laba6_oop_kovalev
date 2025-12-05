#include "npc_types.h"
#include "visitor.h"

void Squirrel::accept(Visitor& v) {
    v.visit(*this); 
}
void Elf::accept(Visitor& v) {
    v.visit(*this); 
}
void Bandit::accept(Visitor& v) { 
    v.visit(*this); 
}