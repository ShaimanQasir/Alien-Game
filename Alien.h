#ifndef ALIEN_H
#define ALIEN_H

#include "Character.h"
#include "Human.h"  // Add this include for dynamic_cast
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

class Alien : public Character {
private:
    string alienType; // Basic, Hunter, Elite, Boss
    int attackPower;
    int aggression;
    string specialAbility; // None, CriticalStrike, PoisonSpit, NeuroShock
    
public:
    // Constructor
    Alien(string name = "Unknown", string type = "Basic", int health = 100,
          int attack = 20, int aggr = 25, string ability = "None")
        : Character(name, health) {
        
        alienType = type;
        attackPower = attack;
        aggression = aggr;
        specialAbility = ability;
    }
    
    // Calculate attack damage according to PDF formula
    int calculateAttackDamage() {
        if (!isAlive) {
            return 0;
        }
        
        // PDF Formula: Damage = AttackPower + Aggression/2 + Random(0,5)
        int aggressionBonus = aggression / 2;
        int randomBonus = rand() % 6; // 0 to 5
        int typeBonus = getSpecialBonus();
        
        int totalDamage = attackPower + aggressionBonus + randomBonus + typeBonus;
        
        return totalDamage;
    }
    
    // Attack a human with special ability chance
    bool attackHuman(Character* target) {
        if (!isAlive || target == nullptr || !target->checkIfAlive()) {
            return false;
        }
        
        bool usedSpecialAbility = false;
        
        // 30% chance to use special ability for eligible aliens
        if (specialAbility != "None" && (rand() % 100) < 30) {
            usedSpecialAbility = useSpecialAbility(target);
        } 
        
        // If didn't use special ability or it wasn't fatal, do normal attack
        if (!usedSpecialAbility) {
            int damage = calculateAttackDamage();
            cout << "  " << characterName << " attacks for " << damage << " damage!" << endl;
            target->receiveDamage(damage);
        }
        
        return true;
    }
    
    // Use special ability - IMPLEMENTING FATAL ATTACKS
    bool useSpecialAbility(Character* target) {
        if (!isAlive || target == nullptr || !target->checkIfAlive()) {
            return false;
        }
        
        cout << "  " << characterName << " uses " << specialAbility << "!" << endl;
        
        bool wasFatal = false;
        
        if (specialAbility == "CriticalStrike") {
            int critDamage = calculateAttackDamage() * 2;
            cout << "  CRITICAL STRIKE! " << critDamage << " damage!" << endl;
            
            // Convert target to Human to check shield
            Human* humanTarget = dynamic_cast<Human*>(target);
            if (humanTarget && humanTarget->getShield() == 0) {
                // Fatal attack - shield = 0 + heavy attack
                cout << "  FATAL BLOW! " << target->getName() << " instantly defeated!" << endl;
                target->setAliveStatus(false);
                wasFatal = true;
            } else {
                target->receiveDamage(critDamage);
            }
            
        } else if (specialAbility == "PoisonSpit") {
            int poisonDamage = 20;
            target->receiveDamage(poisonDamage);
            cout << "  POISON SPIT! " << poisonDamage << " damage + continuous poison!" << endl;
            
        } else if (specialAbility == "NeuroShock") {
            int shockDamage = 30;
            
            // NeuroShock is fatal if target health is below 30%
            if (target->getHealth() < target->getMaxHealth() * 0.3) {
                cout << "  FATAL NEUROSHOCK! " << target->getName() << " instantly defeated!" << endl;
                target->setAliveStatus(false);
                wasFatal = true;
            } else {
                target->receiveDamage(shockDamage);
                cout << "  NEUROSHOCK! " << shockDamage << " damage - nervous system compromised!" << endl;
            }
        }
        
        return wasFatal;
    }
    
    // Movement range by alien type
    int getMovementRange() const {
        if (alienType == "Hunter") return 2;    // Fast movement
        if (alienType == "Basic") return 1;     // Normal movement  
        if (alienType == "Elite") return 1;     // Normal movement
        if (alienType == "Boss") return 1;      // Slow but powerful
        return 1;
    }
    
    // Alien type bonuses
    int getSpecialBonus() const {
        if (alienType == "Hunter") return 5;    // Extra speed bonus
        if (alienType == "Elite") return 8;     // Extra damage bonus
        if (alienType == "Boss") return 15;     // Significant bonus
        return 0; // Basic alien
    }
    
    // Check if this alien is a Boss (for win condition)
    bool isBoss() const {
        return alienType == "Boss";
    }
    
    // Get special ability for combat processing
    string getSpecialAbility() const {
        return specialAbility;
    }
    
    // Display info override - polymorphic behavior
    void displayInfo() override {
        string status = isAlive ? "ALIVE" : "DEAD";
        string healthBar = "";
        int bars = (currentHealth * 10) / maxHealth;
        for (int i = 0; i < bars; i++) healthBar += "█";
        for (int i = bars; i < 10; i++) healthBar += "░";
        
        cout << "  🛸 " << characterName << " [" << alienType << "]" << endl;
        cout << "  Health: " << healthBar << " " << currentHealth << "/" << maxHealth << endl;
        cout << "  Attack: " << attackPower << " | Aggression: " << aggression << endl;
        cout << "  Ability: " << specialAbility << " | Move Range: " << getMovementRange() << endl;
        cout << "  Status: " << (isAlive ? "🟢 ALIVE" : "🔴 DEAD") << endl;
    }
    
    // Perform action for polymorphism
    void performAction() override {
        if (isAlive) {
            cout << "  " << characterName << " is hunting humans!" << endl;
        }
    }
    
    // Getters
    string getType() const { return alienType; }
    int getAttackPower() const { return attackPower; }
    int getAggression() const { return aggression; }
};

#endif