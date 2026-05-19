#ifndef HUMAN_H
#define HUMAN_H

#include "Character.h"
#include "Weapon.h"
#include "Superpower.h"
#include <iostream>
#include <string>
using namespace std;

class Human : public Character
{
private:
    string humanType; // Soldier, Sniper, Medic, Tank
    int stamina;
    int maxStamina;
    int shield;
    int maxShield;
    Weapon *equippedWeapon;
    Superpower *specialPower;
    int weaponIDToLink;
    int powerIDToLink;
    bool isPoisoned;  // Track poison status
    int poisonRounds; // Track poison duration

public:
    // Constructor
    Human(string name = "Unknown", string type = "Soldier", int health = 100,
          int stam = 100, int shld = 50, int weapID = 0, int powID = 0)
        : Character(name, health)
    {

        humanType = type;
        stamina = stam;
        maxStamina = stam;
        shield = shld;
        maxShield = shld;
        weaponIDToLink = weapID;
        powerIDToLink = powID;
        equippedWeapon = nullptr;
        specialPower = nullptr;
        isPoisoned = false;
        poisonRounds = 0;
    }

    // Destructor
    ~Human()
    {
        equippedWeapon = nullptr;
        specialPower = nullptr;
    }

    // Human type specific bonuses
    int getMovementRange() const
    {
        if (humanType == "Sniper")
            return 1; // Slow, careful movement
        if (humanType == "Soldier")
            return 2; // Balanced movement
        if (humanType == "Medic")
            return 2; // Need mobility to heal
        if (humanType == "Tank")
            return 1; // Slow due to heavy armor
        return 1;
    }

    int getSpecialCombatBonus() const
    {
        if (humanType == "Sniper")
            return 10; // High damage bonus
        if (humanType == "Soldier")
            return 5; // Balanced bonus
        if (humanType == "Tank")
            return 3; // Lower damage, high survival
        if (humanType == "Medic")
            return 0; // Focus on healing
        return 0;
    }

    // Updated move method for grid system
    void move(int newX, int newY, string terrainType = "Normal")
    {
        if (!isAlive)
            return;

        int staminaCost = 5;
        if (terrainType == "Swamp")
            staminaCost = 10;
        else if (terrainType == "CliffArea")
            staminaCost = 15;
        else if (terrainType == "Volcano")
            staminaCost = 12;
        if (humanType == "Tank")
            staminaCost += 3;

        if (stamina >= staminaCost)
        {
            setPosition(newX, newY);
            stamina -= staminaCost;
            cout << "  " << characterName << " moves to (" << newX << "," << newY
                 << ") (Cost: " << staminaCost << " stamina)" << endl;
        }
        else
        {
            stamina = 0;
            cout << "  " << characterName << " cannot move - too exhausted!" << endl;
        }
    }

    // Extraction check
    bool hasReachedExtraction(int extractionX, int extractionY) const
    {
        return (positionX == extractionX && positionY == extractionY);
    }

    // Ammo check
    bool hasAmmo() const
    {
        if (equippedWeapon == nullptr)
            return false;
        return equippedWeapon->getAmmo() > 0 || equippedWeapon->isMeleeWeapon();
    }

    // Link weapon by pointer
    void linkWeapon(Weapon *weapon)
    {
        equippedWeapon = weapon;
    }

    // Link power by pointer
    void linkPower(Superpower *power)
    {
        specialPower = power;
    }

    // Override receiveDamage to handle shield and fatal attacks
    void receiveDamage(int damageAmount) override
    {
        if (!isAlive)
        {
            return;
        }

        cout << "  " << characterName << " takes " << damageAmount << " damage!" << endl;

        // Shield absorbs damage first
        if (shield > 0)
        {
            int shieldDamage = min(shield, damageAmount);
            shield -= shieldDamage;
            damageAmount -= shieldDamage;
            cout << "  Shield absorbed " << shieldDamage << " damage! Remaining: " << shield << endl;

            if (damageAmount == 0)
            {
                return; // All damage absorbed by shield
            }
        }

        // Check for fatal condition: shield = 0 + heavy attack
        if (shield == 0 && damageAmount >= 40)
        { // Heavy attack threshold
            cout << "  FATAL BLOW! " << characterName << " instantly defeated!" << endl;
            currentHealth = 0;
            isAlive = false;
            return;
        }

        // Remaining damage goes to health
        currentHealth -= damageAmount;

        if (currentHealth <= 0)
        {
            currentHealth = 0;
            isAlive = false;
            cout << "  " << characterName << " has been defeated!" << endl;
        }
    }

    // Handle alien special abilities as fatal attacks
    bool handleFatalAttack(string abilityType, int damage)
    {
        if (!isAlive)
            return false;

        if (abilityType == "CriticalStrike" && shield == 0)
        {
            // Critical strike is fatal when shield is 0
            cout << "  FATAL CRITICAL STRIKE! " << characterName << " instantly defeated!" << endl;
            currentHealth = 0;
            isAlive = false;
            return true;
        }
        else if (abilityType == "PoisonSpit")
        {
            // Apply poison effect
            isPoisoned = true;
            poisonRounds = 3; // Lasts 3 rounds
            cout << "  " << characterName << " is POISONED!" << endl;
            receiveDamage(damage);
            return false;
        }
        else if (abilityType == "NeuroShock")
        {
            // NeuroShock has chance to stun or be fatal at low health
            if (currentHealth < maxHealth * 0.3)
            {
                cout << "  FATAL NEUROSHOCK! " << characterName << " instantly defeated!" << endl;
                currentHealth = 0;
                isAlive = false;
                return true;
            }
            receiveDamage(damage);
            return false;
        }

        return false;
    }

    // Process poison damage each round
    void processPoisonDamage()
    {
        if (isPoisoned && isAlive)
        {
            int poisonDamage = 10;
            currentHealth -= poisonDamage;
            poisonRounds--;

            cout << "  " << characterName << " takes " << poisonDamage << " poison damage!" << endl;

            if (poisonRounds <= 0)
            {
                isPoisoned = false;
                cout << "  Poison effect ended for " << characterName << endl;
            }

            if (currentHealth <= 0)
            {
                currentHealth = 0;
                isAlive = false;
                cout << "  " << characterName << " succumbs to poison!" << endl;
            }
        }
    }

    // Perform attack action
    int performAttack()
    {
        if (!isAlive)
        {
            return 0;
        }

        // Check stamina (Standard Attack costs 10 stamina)
        if (stamina < 10)
        {
            cout << "  " << characterName << " is too exhausted to attack!" << endl;
            return 0;
        }

        // Check weapon
        if (equippedWeapon == nullptr)
        {
            cout << "  " << characterName << " has no weapon!" << endl;
            return 0;
        }

        // Use stamina
        stamina -= 10;

        // Check ammo for ranged weapons
        if (equippedWeapon->getAmmo() > 0)
        {
            if (!equippedWeapon->useAmmo())
            {
                cout << "  Out of ammo!" << endl;
                return 0;
            }
        }

        // Calculate damage using weapon's formula
        int damage = equippedWeapon->calculateDamage();

        cout << "  " << characterName << " attacks with " << equippedWeapon->getName()
             << " for " << damage << " damage!" << endl;

        return damage;
    }

    // Implement pure virtual function
    void performAction() override
    {
        if (isAlive)
        {
            cout << "  " << characterName << " (" << humanType << ") is ready for action!" << endl;
        }
    }

    // Use special power
    int useSpecialAbility(Human *target = nullptr)
    {
        if (!isAlive)
        {
            return 0;
        }

        if (specialPower == nullptr)
        {
            cout << "  No special power available!" << endl;
            return 0;
        }

        // Special Attack costs 20 stamina
        if (stamina < 20)
        {
            cout << "  Not enough stamina for special ability!" << endl;
            return 0;
        }

        stamina -= 20;

        int effectValue = specialPower->getEffectValue();
        string effectType = specialPower->getEffectType();

        cout << "  " << characterName << " uses " << specialPower->getName() << "!" << endl;

        if (effectType == "RestoreHealth")
        {
            if (target != nullptr && target->checkIfAlive())
            {
                target->restoreHealth(effectValue);
                cout << "  Healed " << target->getName() << " for " << effectValue << " HP!" << endl;
            }
            return 0;
        }
        else if (effectType == "ShieldBoost")
        {
            addShield(effectValue);
            cout << "  Shield boosted by " << effectValue << "!" << endl;
            return 0;
        }
        else if (effectType == "ExtraAttack")
        {
            cout << "  Attack power increased by " << effectValue << "!" << endl;
            return effectValue;
        }
        else if (effectType == "AreaDamage")
        {
            cout << "  Area damage of " << effectValue << " to all enemies!" << endl;
            return effectValue;
        }

        return 0;
    }

    // Heal action for Medic
    void healTeammate(Human *target)
    {
        if (humanType != "Medic")
        {
            cout << "  Only Medics can heal teammates!" << endl;
            return;
        }

        if (!isAlive || target == nullptr || !target->checkIfAlive())
        {
            return;
        }

        // Healing costs 15 stamina
        if (stamina < 15)
        {
            cout << "  Not enough stamina to heal!" << endl;
            return;
        }

        stamina -= 15;

        int healAmount = 20 + (rand() % 11); // 20-30 healing
        target->restoreHealth(healAmount);

        cout << "  Medic " << characterName << " healed " << target->getName()
             << " for " << healAmount << " HP!" << endl;
    }

    // Add shield
    void addShield(int amount)
    {
        shield += amount;
        if (shield > maxShield)
        {
            shield = maxShield;
        }
        cout << "  Shield increased to " << shield << "/" << maxShield << endl;
    }

    // Restore stamina
    void restoreStamina(int amount)
    {
        stamina += amount;
        if (stamina > maxStamina)
        {
            stamina = maxStamina;
        }
        cout << "  Stamina restored to " << stamina << "/" << maxStamina << endl;
    }

    // Check all death conditions from PDF
    void checkDeathConditions()
    {
        if (!isAlive)
            return;

        // Condition 1: Health ≤ 0
        if (currentHealth <= 0)
        {
            isAlive = false;
            currentHealth = 0;
            cout << "  " << characterName << " has died from injuries!" << endl;
            return;
        }

        // Condition 2: Stamina = 0 during combat
        if (stamina <= 0)
        {
            cout << "  " << characterName << " collapsed from exhaustion!" << endl;
            isAlive = false;
            currentHealth = 0;
            stamina = 0;
            return;
        }

        // Condition 4: Radiation exposure (handled in environment)
        // Condition 5: Shield = 0 + heavy attack (handled in receiveDamage)
        // Condition 6: Fall damage (handled in environment)
    }

    // Display info override with better formatting
    void displayInfo() override
    {
        string status = isAlive ? "🟢 ALIVE" : "🔴 DEAD";
        string poisonStatus = isPoisoned ? " ☠️POISONED" : "";

        cout << "\n  👤 " << characterName << " [" << humanType << "]" << poisonStatus << endl;
        cout << "  ❤️  Health: " << currentHealth << "/" << maxHealth << endl;
        cout << "  ⚡ Stamina: " << stamina << "/" << maxStamina << endl;
        cout << "  🛡️  Shield: " << shield << "/" << maxShield << endl;

        if (equippedWeapon != nullptr)
        {
            cout << "  🔫 Weapon: ";
            equippedWeapon->display();
        }

        if (specialPower != nullptr)
        {
            cout << "  ✨ Power: ";
            specialPower->display();
        }

        cout << "  Status: " << status << endl;
    }

    // Getters
    string getType() const { return humanType; }
    int getStamina() const { return stamina; }
    int getMaxStamina() const { return maxStamina; }
    int getShield() const { return shield; }
    int getWeaponIDToLink() const { return weaponIDToLink; }
    int getPowerIDToLink() const { return powerIDToLink; }
    Weapon *getWeapon() const { return equippedWeapon; }
    Superpower *getPower() const { return specialPower; }
    bool getIsPoisoned() const { return isPoisoned; }
};

#endif