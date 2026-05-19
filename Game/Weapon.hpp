#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

class Weapon
{
private:
    int weaponID;
    string weaponName;
    string weaponType; // Energy, Kinetic, Explosive, Alien
    int baseDamage;
    int ammoCount;
    int range;
    string specialEffect; // Burn, Shock, Stun, Critical

public:
    Weapon(int id = 0, string name = "Fists", string type = "Melee",
           int damage = 10, int ammo = 0, int rng = 5, string effect = "None")
    {
        weaponID = id;
        weaponName = name;
        weaponType = type;
        baseDamage = damage;
        ammoCount = ammo;
        range = rng;
        specialEffect = effect;
    }

    void display() const {
        string ammoInfo = (ammoCount > 0) ? to_string(ammoCount) : "Infinite";
        if (isMeleeWeapon()) ammoInfo = "Melee";
        
        cout << " " << weaponName << " [" << weaponType << "]" << endl;
        cout << "    Damage: " << baseDamage << " |  Range: " << range;
        cout << " |  Ammo: " << ammoInfo << " |  Effect: " << specialEffect << endl;
    }

    bool useAmmo()
    {
        if (weaponType == "Melee" || weaponType == "Alien")
        {
            return true;
        }

        if (ammoCount > 0)
        {
            ammoCount--;
            return true;
        }
        return false;
    }

    int calculateSpecialEffectBonus() {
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

    int calculateDamage()
    {
        int randomVariation = (rand() % 11) - 5;
        int specialBonus = calculateSpecialEffectBonus();

        int totalDamage = baseDamage + randomVariation + specialBonus;

        if (totalDamage < 0)
        {
            totalDamage = 0;
        }

        return totalDamage;
    }

    bool canAttack(int distanceToTarget = 0)
    {
        if (ammoCount > 0 && ammoCount <= 0)
        {
            return false;
        }

        if (distanceToTarget > range)
        {
            cout << "  Target out of range! (" << distanceToTarget << " > " << range << ")" << endl;
            return false;
        }

        return true;
    }

    void addAmmo(int amount)
    {
        ammoCount += amount;
        cout << "  " << weaponName << " gained " << amount << " ammo. Total: " << ammoCount << endl;
    }

    bool isMeleeWeapon() const
    {
        return weaponType == "Melee" || weaponType == "Alien" || ammoCount == 0;
    }

    int getID() const { return weaponID; }
    string getName() const { return weaponName; }
    string getType() const { return weaponType; }
    int getBaseDamage() const { return baseDamage; }
    int getAmmo() const { return ammoCount; }
    int getRange() const { return range; }
    string getSpecialEffect() const { return specialEffect; }
};