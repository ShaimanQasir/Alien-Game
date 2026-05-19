// Name: [Your Name]
// Student ID: [Your ID]
// Assignment: Final Project - Human vs Alien on Planet Xerox-9

#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include "Human.h"
#include "Weapon.h"
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

class Environment {
private:
    string zoneName;
    string effectType;
    string effectValue;

public:
    // Constructor
    Environment(string name = "Unknown", string effect = "None", string value = "0") {
        zoneName = name;
        effectType = effect;
        effectValue = value;
    }

    // Apply environment effect to a human
    void applyEffect(Human* target) {
        if (target == nullptr || !target->checkIfAlive()) {
            return;
        }

        cout << "  " << target->getName() << " in " << zoneName << " - ";

        if (zoneName == "SafeZone") {
            // Safe Zone: Health +10, Stamina +10
            target->restoreHealth(10);
            target->restoreStamina(10);
            cout << "Gains +10 Health and +10 Stamina!" << endl;
        } 
        else if (zoneName == "RadiationField") {
            // Radiation Field: Health -15
            target->receiveDamage(15);
            cout << "Takes 15 radiation damage!" << endl;
        } 
        else if (zoneName == "SupplyStation") {
            // Supply Station: Ammo +5
            Weapon* weapon = target->getWeapon();
            if (weapon != nullptr) {
                weapon->addAmmo(5);
                cout << "Gains +5 ammo for " << weapon->getName() << "!" << endl;
            } else {
                cout << "No weapon to reload!" << endl;
            }
        } 
        else if (zoneName == "CliffArea") {
            // Cliff Area: Fall damage 50 (30% chance)
            if (rand() % 100 < 30) {
                cout << "FALL DAMAGE! Takes 50 damage!" << endl;
                target->receiveDamage(50);
            } else {
                cout << "Carefully navigates the cliff edge." << endl;
            }
        } 
        else if (zoneName == "Swamp") {
            // Swamp: Stamina -5
            int currentStamina = target->getStamina();
            target->restoreStamina(-5); // Reduce stamina
            cout << "Loses 5 stamina in swamp! (" << currentStamina << " → " << target->getStamina() << ")" << endl;
        } 
        else if (zoneName == "Volcano") {
            // Volcano: Health -30
            target->receiveDamage(30);
            cout << "Takes 30 damage from extreme heat!" << endl;
        } 
        else {
            cout << "No significant environmental effects." << endl;
        }

        // Check if human died from environment effects
        target->checkDeathConditions();
    }

    // Get movement cost for this terrain
    int getMovementCost() const {
        if (zoneName == "Swamp") return 10;
        if (zoneName == "CliffArea") return 15;
        if (zoneName == "Volcano") return 12;
        return 5; // Default movement cost
    }

    // Check if this environment is hazardous
    bool isHazardous() const {
        return zoneName == "RadiationField" || 
               zoneName == "CliffArea" || 
               zoneName == "Volcano";
    }

    // Check if this environment is beneficial
    bool isBeneficial() const {
        return zoneName == "SafeZone" || 
               zoneName == "SupplyStation";
    }

    // Display zone info
    void display() const {
        string icon = "🌍";
        string status = "Neutral";

        if (isHazardous()) {
            icon = "⚠️";
            status = "Hazardous";
        } else if (isBeneficial()) {
            icon = "🏥";
            status = "Beneficial";
        }

        if (zoneName == "SafeZone") icon = "🛡️";
        else if (zoneName == "RadiationField") icon = "☢️";
        else if (zoneName == "SupplyStation") icon = "📦";
        else if (zoneName == "CliffArea") icon = "⛰️";
        else if (zoneName == "Swamp") icon = "🌊";
        else if (zoneName == "Volcano") icon = "🌋";

        cout << icon << " " << zoneName << " [" << status << "]" << endl;
        cout << "  Effect: " << getEffectDescription() << endl;
        cout << "  Movement Cost: " << getMovementCost() << " stamina" << endl;
    }

    // Get effect description
    string getEffectDescription() const {
        if (zoneName == "SafeZone") return "Health +10, Stamina +10";
        if (zoneName == "RadiationField") return "Health -15";
        if (zoneName == "SupplyStation") return "Ammo +5";
        if (zoneName == "CliffArea") return "Fall Damage 50 (30% chance)";
        if (zoneName == "Swamp") return "Stamina -5";
        if (zoneName == "Volcano") return "Health -30";
        return "No effect";
    }

    // Getters
    string getZoneName() const { return zoneName; }
    string getEffectType() const { return effectType; }
    string getEffectValue() const { return effectValue; }
};

#endif