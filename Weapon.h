#ifndef WEAPON_H
#define WEAPON_H

#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

class Weapon {
private:
    int weaponID;
    string weaponName;
    string weaponType; // Energy, Kinetic, Explosive, Alien
    int baseDamage;
    int ammoCount;
    int range;
    string specialEffect; // Burn, Shock, Stun, Critical
    
public:
    // Constructor
    Weapon(int id = 0, string name = "Fists", string type = "Melee", 
           int damage = 10, int ammo = 0, int rng = 5, string effect = "None") {
        weaponID = id;
        weaponName = name;
        weaponType = type;
        baseDamage = damage;
        ammoCount = ammo;
        range = rng;
        specialEffect = effect;
    }
    
    // Calculate actual damage according to PDF formula
    int calculateDamage() {
        // PDF Formula: ActualDamage = BaseDamage + Random(-5,+5) + SpecialEffectBonus
        int randomVariation = (rand() % 11) - 5; // -5 to +5
        int specialBonus = calculateSpecialEffectBonus();
        
        int totalDamage = baseDamage + randomVariation + specialBonus;
        
        // Ensure non-negative damage (game logic, not in PDF but practical)
        if (totalDamage < 0) {
            totalDamage = 0;
        }
        
        return totalDamage;
    }
    
    // Calculate special effect bonus according to PDF
    int calculateSpecialEffectBonus() {
        // These values are based on PDF descriptions of effects
        if (specialEffect == "Burn") {
            return 8; // Continuous fire damage
        } else if (specialEffect == "Shock") {
            return 7; // Electrical damage
        } else if (specialEffect == "Stun") {
            return 5; // Stunning effect bonus
        } else if (specialEffect == "Critical") {
            return 12; // High critical damage
        }
        return 0; // No special effect
    }
    
    // Apply special effect to target (for future expansion)
    string applySpecialEffect() {
        if (specialEffect != "None") {
            cout << "  " << specialEffect << " effect applied!" << endl;
            
            // Special effects could have additional gameplay impact
            if (specialEffect == "Stun") {
                // Target might skip next turn (would need target parameter)
                return "Stunned";
            } else if (specialEffect == "Burn") {
                // Continuous damage (would need tracking)
                return "Burning";
            }
        }
        return "None";
    }
    
    // Check if weapon can attack based on ammo and range
    bool canAttack(int distanceToTarget = 0) {
        if (ammoCount > 0 && ammoCount <= 0) {
            return false;
        }
        
        // Check if target is in range
        if (distanceToTarget > range) {
            cout << "  Target out of range! (" << distanceToTarget << " > " << range << ")" << endl;
            return false;
        }
        
        return true;
    }
    
    // Use ammo for attack
    bool useAmmo() {
        // Some weapons don't use ammo (melee, alien weapons)
        if (weaponType == "Melee" || weaponType == "Alien") {
            return true; // Can always "use" ammo for melee weapons
        }
        
        if (ammoCount > 0) {
            ammoCount--;
            return true;
        }
        return false;
    }
    
    // Add ammo (from supply stations)
    void addAmmo(int amount) {
        ammoCount += amount;
        cout << "  " << weaponName << " gained " << amount << " ammo. Total: " << ammoCount << endl;
    }
    
    // Check if weapon is melee (no ammo required)
    bool isMeleeWeapon() const {
        return weaponType == "Melee" || weaponType == "Alien" || ammoCount == 0;
    }
    
    // Getters
    int getID() const { return weaponID; }
    string getName() const { return weaponName; }
    string getType() const { return weaponType; }
    int getBaseDamage() const { return baseDamage; }
    int getAmmo() const { return ammoCount; }
    int getRange() const { return range; }
    string getSpecialEffect() const { return specialEffect; }
    
    // Display weapon info with visual formatting
    void display() const {
        string ammoInfo = (ammoCount > 0) ? to_string(ammoCount) : "Infinite";
        if (isMeleeWeapon()) ammoInfo = "Melee";
        
        cout << "🔫 " << weaponName << " [" << weaponType << "]" << endl;
        cout << "   💥 Damage: " << baseDamage << " | 🎯 Range: " << range;
        cout << " | 🔥 Ammo: " << ammoInfo << " | ✨ Effect: " << specialEffect << endl;
    }
    
    // Display brief info for status screens
    void displayBrief() const {
        string ammoStatus = (ammoCount > 0) ? to_string(ammoCount) : "∞";
        if (isMeleeWeapon()) ammoStatus = "MEL";
        
        cout << weaponName << " (" << baseDamage << " dmg, " << ammoStatus << " ammo)";
    }
};

#endif