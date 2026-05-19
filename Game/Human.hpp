#pragma once
#include <iostream>
#include "Weapon.hpp"
#include "Character.hpp"
#include "Superpower.hpp"
#include "Envoirment.hpp"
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
    Human(string name = "Unknown", string type = "Soldier", int health = 100,
          int stam = 100, int shld = 50, int weapID = -1, int powID = -1)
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

    void recieveDemage(int demage)
    {
        if (!isAlive)
        {
            return;
        }

        if (shield > 0)
        {
            shield = shield - demage;

            if (shield < 0)
            {
                health = health + shield;
            }
        }
        else
        {
            health -= demage;
        }

        if (health <= 0)
        {
            health = 0;
            cout << "  " << name << " is too Dead!" << endl;
            isAlive = false;
            return;
        }
    }

    void processPoisonDamage()
    {
        if (isPoisoned && isAlive)
        {
            int poisonDamage = 10;
            health -= poisonDamage;
            poisonRounds--;

            cout << "  " << name << " takes " << poisonDamage << " poison damage!" << endl;

            if (poisonRounds <= 0)
            {
                isPoisoned = false;
                cout << "  Poison effect ended for " << name << endl;
            }

            if (health <= 0)
            {
                health = 0;
                isAlive = false;
                cout << "  " << name << " succumbs to poison!" << endl;
            }
        }
    }

    bool handleFatalAttack(string abilityType, int damage)
    {
        if (!isAlive)
            return false;

        if (abilityType == "CriticalStrike")
        {
            if (shield == 0)
            {
                cout << "  FATAL CRITICAL STRIKE! " << name << " instantly defeated!" << endl;
                health = 0;
                isAlive = false;
            }
            else
            {
                recieveDemage(damage);
            }

            return true;
        }
        else if (abilityType == "PoisonSpit")
        {
            // Apply poison effect
            isPoisoned = true;
            poisonRounds = 3; // Lasts 3 rounds
            cout << "  " << name << " is POISONED!" << endl;
            recieveDemage(damage);
            return false;
        }
        else if (abilityType == "NeuroShock")
        {
            if (health < maxHealth * 0.3)
            {
                cout << "  FATAL NEUROSHOCK! " << name << " instantly defeated!" << endl;
                health = 0;
                isAlive = false;
                return true;
            }
            recieveDemage(damage);
            return false;
        }

        return false;
    }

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
            cout << "  " << name << " moves to (" << newX << "," << newY
                 << ") (Cost: " << staminaCost << " stamina)" << endl;
        }
        else
        {
            stamina = 0;
            cout << "  " << name << " cannot move - too exhausted!" << endl;
        }
    }

    void applyEnvEffects(Environment *env)
    {
        if (env->getPositionX() != positionX || env->getPositionY() != positionY)
        {
            return;
        }

        if (env->getZoneName() == "Volcano")
        {
            health -= 30;
            cout << name << " in Volcano: -30 Health" << endl;
        }
        else if (env->getZoneName() == "RadiationField")
        {
            health -= 15;
            cout << name << " in Radiation Field: -15 Health" << endl;
        }
        else if (env->getZoneName() == "SafeZone")
        {
            health += 10;
            stamina += 10;
            cout << name << " in Safe Zone: +10 Health, +10 Stamina" << endl;
        }
        else if (env->getZoneName() == "Swamp")
        {
            stamina -= 5;
            cout << name << " in Swamp: -5 Stamina" << endl;
        }
        else if (env->getZoneName() == "CliffArea")
        {
            if (stamina < 30 && rand() % 100 < 40)
            {
                health -= 50;
                cout << name << " fell from cliff: -50 Health!" << endl;
            }
        }

        if (health > maxHealth)
        {
            health = maxHealth;
        }
        if (stamina > 100)
        {
            stamina = 100;
        }
        if (stamina < 0)
        {
            stamina = 0;
        }

        if (health <= 0 || stamina <= 0)
        {
            isAlive = false;
        }
    }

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

        if (stamina < 15)
        {
            cout << "  Not enough stamina to heal!" << endl;
            return;
        }

        stamina -= 15;

        int healAmount = 20 + (rand() % 11); 
        target->restoreHealth(healAmount);

        cout << "  Medic " << name << " healed " << target->getName()
             << " for " << healAmount << " HP!" << endl;
    }

    int performAttack()
    {
        if (!isAlive)
        {
            return 0;
        }

        if (stamina < 10)
        {
            cout << "  " << name << " is too exhausted to attack!" << endl;
            return 0;
        }

        if (equippedWeapon == nullptr)
        {
            cout << "  " << name << " has no weapon!" << endl;
            return 0;
        }

        stamina -= 10;

        if (equippedWeapon->getAmmo() > 0)
        {
            if (!equippedWeapon->useAmmo())
            {
                cout << "  Out of ammo!" << endl;
                return 0;
            }
        }

        int damage = equippedWeapon->calculateDamage();

        cout << "  " << name << " attacks with " << equippedWeapon->getName()
             << " for " << damage << " damage!" << endl;

        return damage;
    }

    void addShield(int amount)
    {
        shield += amount;
        if (shield > maxShield)
        {
            shield = maxShield;
        }
        cout << "  Shield increased to " << shield << "/" << maxShield << endl;
    }

    void restoreStamina(int amount)
    {
        stamina += amount;
        if (stamina > maxStamina)
        {
            stamina = maxStamina;
        }
        cout << "  Stamina restored to " << stamina << "/" << maxStamina << endl;
    }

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

        if (stamina < 20)
        {
            cout << "  Not enough stamina for special ability!" << endl;
            return 0;
        }

        stamina -= 20;

        int effectValue = specialPower->getEffectValue();
        string effectType = specialPower->getEffectType();

        cout << "  " << name << " uses " << specialPower->getName() << "!" << endl;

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

    void linkWeapon(Weapon *weapon)
    {
        equippedWeapon = weapon;
    }

    void linkPower(Superpower *power)
    {
        specialPower = power;
    }

    void displayInfo() override
    {
        string status = isAlive ? "ALIVE" : "DEAD";
        string poisonStatus = isPoisoned ? "POISONED" : "";

        cout << "\n  -> " << name << " [" << humanType << "]" << poisonStatus << endl;
        cout << "  ->  Position: " << positionX << ", " << positionY << endl;
        cout << "  ->  Health: " << health << "/" << maxHealth << endl;
        cout << "  -> Stamina: " << stamina << "/" << maxStamina << endl;
        cout << "  ->  Shield: " << shield << "/" << maxShield << endl;

        if (equippedWeapon != nullptr)
        {
            cout << "  => Weapon: ";
            equippedWeapon->display();
        }

        if (specialPower != nullptr)
        {
            cout << "  => Power: ";
            specialPower->display();
        }

        cout << "  Status: " << status << endl;
    }

    string getType() const { return humanType; }
    int getStamina() const { return stamina; }
    int getMaxStamina() const { return maxStamina; }
    int getShield() const { return shield; }
    int getWeaponIDToLink() const { return weaponIDToLink; }
    int getPowerIDToLink() const { return powerIDToLink; }
    Weapon *getWeapon() const { return equippedWeapon; }
    Superpower *getPower() const { return specialPower; }
    bool getIsPoisoned() const { return isPoisoned; }

    ~Human()
    {
        equippedWeapon = nullptr;
        specialPower = nullptr;
    }
};