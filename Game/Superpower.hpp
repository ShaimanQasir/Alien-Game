#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
#include <sstream>
using namespace std;

class Superpower
{
private:
    int powerID;
    string powerName;
    string effectType; // RestoreHealth, ShieldBoost, ExtraAttack, AreaDamage
    int minAmount;
    int maxAmount;

public:
    Superpower(int id = 0, string name = "None", string effect = "None", int x = 0, int y = 0)
    {
        powerID = id;
        powerName = name;
        effectType = effect;
        minAmount = x;
        maxAmount = y;
    }

    int getEffectValue() const
    {
        if (minAmount == maxAmount)
        {
            return minAmount;
        }

        return minAmount + (rand() % (maxAmount - minAmount + 1));
    }

    bool isHealingPower() const
    {
        return effectType == "RestoreHealth";
    }

    bool isAreaEffect() const
    {
        return effectType == "AreaDamage";
    }

    bool isDefensivePower() const
    {
        return effectType == "ShieldBoost";
    }

    bool isAttackingPower() const
    {
        return effectType == "ExtraAttack" || effectType == "AreaDamage";
    }

    string applyEffect() const {
        int value = getEffectValue();
        string description = "";
        
        if (effectType == "RestoreHealth") {
            description = "Heals " + to_string(value) + " health points";
        } else if (effectType == "ShieldBoost") {
            description = "Adds " + to_string(value) + " shield points";
        } else if (effectType == "ExtraAttack") {
            description = "Adds " + to_string(value) + " bonus damage";
        } else if (effectType == "AreaDamage") {
            description = "Deals " + to_string(value) + " damage to all enemies";
        } else {
            description = "Unknown effect";
        }
        
        return description;
    }

    void display() const {
        string effectIcon = "";
        if (effectType == "RestoreHealth") effectIcon = "";
        else if (effectType == "ShieldBoost") effectIcon = "";
        else if (effectType == "ExtraAttack") effectIcon = "";
        else if (effectType == "AreaDamage") effectIcon = "";
        
        cout << effectIcon << "  " << powerName << " [" << effectType << "]" << endl;
        cout << "     Effect: "; applyEffect(); cout << " (" << minAmount << "-" << maxAmount << ")" << endl;
    }

    int getID() const { return powerID; }
    string getName() const { return powerName; }
    string getEffectType() const { return effectType; }
    int getMinAmount() const { return minAmount; }
    int getMaxAmount() const { return maxAmount; }
};