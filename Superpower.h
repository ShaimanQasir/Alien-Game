#ifndef SUPERPOWER_H
#define SUPERPOWER_H

#include <iostream>
#include <string>
#include <cstdlib>
#include <sstream>
using namespace std;

class Superpower {
private:
    int powerID;
    string powerName;
    string effectType; // RestoreHealth, ShieldBoost, ExtraAttack, AreaDamage
    int minAmount;
    int maxAmount;
    
public:
    // Constructor with range string parsing (for "20-25" format)
    Superpower(int id = 0, string name = "None", string effect = "None", string amountRange = "0-0") {
        powerID = id;
        powerName = name;
        effectType = effect;
        
        // Parse amount range like "20-25"
        parseAmountRange(amountRange);
    }
    
    // Parse the amount range from string format
    void parseAmountRange(const string& amountRange) {
        size_t dashPos = amountRange.find('-');
        if (dashPos != string::npos) {
            try {
                minAmount = stoi(amountRange.substr(0, dashPos));
                maxAmount = stoi(amountRange.substr(dashPos + 1));
            } catch (const exception& e) {
                minAmount = 0;
                maxAmount = 0;
                cout << "Error parsing amount range: " << amountRange << endl;
            }
        } else {
            // Single value or invalid format
            try {
                minAmount = stoi(amountRange);
                maxAmount = minAmount;
            } catch (const exception& e) {
                minAmount = 0;
                maxAmount = 0;
            }
        }
    }
    
    // Get the actual effect value with random variation
    int getEffectValue() const {
        if (minAmount == maxAmount) {
            return minAmount;
        }
        
        // Random value between min and max (inclusive)
        return minAmount + (rand() % (maxAmount - minAmount + 1));
    }
    
    // Apply the power effect (returns description)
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
    
    // Check if this is a healing power (for Medic class)
    bool isHealingPower() const {
        return effectType == "RestoreHealth";
    }
    
    // Check if this is an area effect power
    bool isAreaEffect() const {
        return effectType == "AreaDamage";
    }
    
    // Check if this is a defensive power
    bool isDefensivePower() const {
        return effectType == "ShieldBoost" || effectType == "RestoreHealth";
    }
    
    // Check if this is an offensive power
    bool isOffensivePower() const {
        return effectType == "ExtraAttack" || effectType == "AreaDamage";
    }
    
    // Getters
    int getID() const { return powerID; }
    string getName() const { return powerName; }
    string getEffectType() const { return effectType; }
    int getMinAmount() const { return minAmount; }
    int getMaxAmount() const { return maxAmount; }
    
    // Get the range as a string
    string getAmountRange() const {
        return to_string(minAmount) + "-" + to_string(maxAmount);
    }
    
    // Display power info with visual formatting
    void display() const {
        string effectIcon = "✨";
        if (effectType == "RestoreHealth") effectIcon = "❤️";
        else if (effectType == "ShieldBoost") effectIcon = "🛡️";
        else if (effectType == "ExtraAttack") effectIcon = "⚔️";
        else if (effectType == "AreaDamage") effectIcon = "💥";
        
        cout << effectIcon << " " << powerName << " [" << effectType << "]" << endl;
        cout << "   Effect: "; applyEffect(); cout << " (" << minAmount << "-" << maxAmount << ")" << endl;
    }
    
    // Brief display for status screens
    void displayBrief() const {
        string effectAbbr = "";
        if (effectType == "RestoreHealth") effectAbbr = "HEAL";
        else if (effectType == "ShieldBoost") effectAbbr = "SHLD";
        else if (effectType == "ExtraAttack") effectAbbr = "ATK+";
        else if (effectType == "AreaDamage") effectAbbr = "AOE";
        
        cout << powerName << " (" << effectAbbr << " " << minAmount << "-" << maxAmount << ")";
    }
};

#endif