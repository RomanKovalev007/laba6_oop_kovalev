#include "visitor.h"
#include <algorithm>
#include <iostream>
#include <unordered_set>

BattleVisitor::BattleVisitor(std::vector<std::shared_ptr<NPC>>& npcs,
                             std::vector<Observer*>& observers,
                             double distance)
    : npcsRef(npcs), observersRef(observers), maxDistance(distance) {}

double BattleVisitor::distBetween(const NPC& a, const NPC& b) const {
    double dx = a.getX() - b.getX();
    double dy = a.getY() - b.getY();
    return std::sqrt(dx*dx + dy*dy);
}

bool BattleVisitor::canKill(NPCType attacker, NPCType defender) const {
    if (attacker == NPCType::SQUIRREL && defender == NPCType::ELF) return true;
    if (attacker == NPCType::ELF && defender == NPCType::BANDIT) return true;
    if (attacker == NPCType::BANDIT && defender == NPCType::SQUIRREL) return true;
    return false;
}

void BattleVisitor::notifyKill(const std::string& killer, const std::string& victim) {
    for (auto* obs : observersRef) {
        if (obs) {
            obs->onKill(killer, victim);
        }
    }
}

std::vector<size_t> BattleVisitor::resolveFight(NPC& attacker, size_t attackerIdx,
                                                NPC& defender, size_t defenderIdx) {
    std::vector<size_t> dead;
    
    if (attackerIdx >= npcsRef.size() || defenderIdx >= npcsRef.size()) return dead;
    if (attackerIdx == defenderIdx) return dead;
    if (distBetween(attacker, defender) > maxDistance) return dead;

    if (attacker.getType() == defender.getType()) return dead;
    
    bool attackerKills = canKill(attacker.getType(), defender.getType());
    bool defenderKills = canKill(defender.getType(), attacker.getType());
    
    if (attackerKills && !defenderKills) {
        notifyKill(attacker.getName(), defender.getName());
        dead.push_back(defenderIdx);
    } else if (!attackerKills && defenderKills) {
        notifyKill(defender.getName(), attacker.getName());
        dead.push_back(attackerIdx);
    } else if (attackerKills && defenderKills) {
        notifyKill(attacker.getName(), defender.getName() + " (mutual)");
        notifyKill(defender.getName(), attacker.getName() + " (mutual)");
        dead.push_back(attackerIdx);
        dead.push_back(defenderIdx);
    }

    std::sort(dead.begin(), dead.end());
    dead.erase(std::unique(dead.begin(), dead.end()), dead.end());
    
    return dead;
}

void BattleVisitor::visit(Squirrel& attacker) {
    for (size_t i = 0; i < npcsRef.size(); ++i) {
        if (i == attackerIndex) continue;
        
        auto& defender = npcsRef[i];
        if (!defender) continue;

        if (defender->getType() == NPCType::ELF) {
            if (distBetween(attacker, *defender) <= maxDistance) {
                auto deaths = resolveFight(attacker, attackerIndex, 
                                          *defender, i);
                latestFightDeaths.insert(latestFightDeaths.end(), 
                                        deaths.begin(), deaths.end());
            }
        }
    }
}

void BattleVisitor::visit(Elf& attacker) {
    for (size_t i = 0; i < npcsRef.size(); ++i) {
        if (i == attackerIndex) continue;
        
        auto& defender = npcsRef[i];
        if (!defender) continue;

        if (defender->getType() == NPCType::BANDIT) {
            if (distBetween(attacker, *defender) <= maxDistance) {
                auto deaths = resolveFight(attacker, attackerIndex, 
                                          *defender, i);
                latestFightDeaths.insert(latestFightDeaths.end(), 
                                        deaths.begin(), deaths.end());
            }
        }
    }
}

void BattleVisitor::visit(Bandit& attacker) {
    for (size_t i = 0; i < npcsRef.size(); ++i) {
        if (i == attackerIndex) continue;
        
        auto& defender = npcsRef[i];
        if (!defender) continue;

        if (defender->getType() == NPCType::SQUIRREL) {
            if (distBetween(attacker, *defender) <= maxDistance) {
                auto deaths = resolveFight(attacker, attackerIndex, 
                                          *defender, i);
                latestFightDeaths.insert(latestFightDeaths.end(), 
                                        deaths.begin(), deaths.end());
            }
        }
    }
}

void BattleVisitor::run() {
    if (npcsRef.size() < 2) return;
    
    std::unordered_set<size_t> deadIndices;

    for (attackerIndex = 0; attackerIndex < npcsRef.size(); ++attackerIndex) {
        if (!npcsRef[attackerIndex]) continue;
        if (deadIndices.count(attackerIndex)) continue;
        
        latestFightDeaths.clear();
        npcsRef[attackerIndex]->accept(*this);

        for (auto idx : latestFightDeaths) {
            deadIndices.insert(idx);
        }
    }

    if (!deadIndices.empty()) {
        std::vector<size_t> toRemove(deadIndices.begin(), deadIndices.end());
        std::sort(toRemove.begin(), toRemove.end(), std::greater<size_t>());
        
        for (auto idx : toRemove) {
            if (idx < npcsRef.size()) {
                npcsRef.erase(npcsRef.begin() + idx);
            }
        }
    }
}