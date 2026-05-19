#pragma once
#include <iostream>
#include "Character.hpp"
using namespace std;

class Alien : public Character
{
private:
    string alienType; // Basic, Hunter, Elite, Boss
    int attackPower;
    int aggression;
    string specialAbility; // None, CriticalStrike, PoisonSpit, NeuroShock

public:
    Alien(string name = "Unknown", string type = "Basic", int health = 100,
          int attack = 20, int aggr = 25, string ability = "None")
        : Character(name, health)
    {

        alienType = type;
        attackPower = attack;
        aggression = aggr;
        specialAbility = ability;
    }

    void recieveDemage(int demage)
    {
        if (!isAlive)
        {
            return;
        }

        health -= demage;

        if (health <= 0)
        {
            health = 0;
            cout << "  " << name << " is too Dead!" << endl;
            isAlive = false;
            return;
        }
    }

    int getMovementRange() const
    {
        if (alienType == "Hunter")
            return 2; // Fast movement
        if (alienType == "Basic")
            return 1; // Normal movement
        if (alienType == "Elite")
            return 1; // Normal movement
        if (alienType == "Boss")
            return 1; // Slow but powerful
        return 1;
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
            cout << name << " in Safe Zone: +10 Health" << endl;
        }
        else if (env->getZoneName() == "CliffArea")
        {
            if (rand() % 100 < 40)
            {
                health -= 50;
                cout << name << " fell from cliff: -50 Health!" << endl;
            }
        }

        if (health > maxHealth)
        {
            health = maxHealth;
        }

        if (health <= 0)
        {
            isAlive = false;
        }
    }

    void displayInfo() override
    {
        string status = isAlive ? "ALIVE" : "DEAD";
        string healthBar = "";
        int bars = (health * 10) / maxHealth;
        for (int i = 0; i < bars; i++)
            healthBar += "";
        for (int i = bars; i < 10; i++)
            healthBar += "";

        cout << "  => " << name << " [" << alienType << "]" << endl;
        cout << "  ->Position: " << positionX << ", " << positionY << endl;
        cout << "  ->Health: " << healthBar << " " << health << "/" << maxHealth << endl;
        cout << "  ->Attack: " << attackPower << " | Aggression: " << aggression << endl;
        cout << "  ->Ability: " << specialAbility << " | Move Range: " << getMovementRange() << endl;
        cout << "  ->Status: " << (isAlive ? "ALIVE" : "DEAD") << endl;
    }

    int getSpecialBonus() const
    {
        if (alienType == "Hunter")
            return 5; // Extra speed bonus
        if (alienType == "Elite")
            return 8; // Extra damage bonus
        if (alienType == "Boss")
            return 15; // Significant bonus
        return 0;      // Basic alien
    }

    int calculateAttackDamage()
    {
        if (!isAlive)
        {
            return 0;
        }

        // PDF Formula: Damage = AttackPower + Aggression/2 + Random(0,5)
        int aggressionBonus = aggression / 2;
        int randomBonus = rand() % 6; // 0 to 5
        int typeBonus = getSpecialBonus();

        int totalDamage = attackPower + aggressionBonus + randomBonus + typeBonus;

        return totalDamage;
    }

    bool useSpecialAbility(Character *target)
    {
        if (!isAlive || target == nullptr || !target->checkIfAlive())
        {
            return false;
        }

        cout << "  " << name << " uses " << specialAbility << "!" << endl;

        bool wasFatal = false;
        Human *humanTarget = dynamic_cast<Human *>(target);
        if (specialAbility == "CriticalStrike")
        {
            int critDamage = calculateAttackDamage() * 2;
            wasFatal = humanTarget->handleFatalAttack(specialAbility, critDamage);
        }
        else if (specialAbility == "PoisonSpit")
        {
            int poisonDamage = 20;
            wasFatal = humanTarget->handleFatalAttack(specialAbility, poisonDamage);
        }
        else if (specialAbility == "NeuroShock")
        {
            int shockDamage = 30;
            wasFatal = humanTarget->handleFatalAttack(specialAbility, shockDamage);
        }

        return wasFatal;
    }

    bool attackHuman(Character *target)
    {
        if (!isAlive || target == nullptr || !target->checkIfAlive())
        {
            return false;
        }

        bool usedSpecialAbility = false;
        Human *humanTarget = dynamic_cast<Human *>(target);

        // 30% chance to use special ability for eligible aliens
        if (specialAbility != "None" && (rand() % 100) < 30)
        {
            usedSpecialAbility = useSpecialAbility(target);
        }

        // If didn't use special ability or it wasn't fatal, do normal attack
        if (!usedSpecialAbility)
        {
            int damage = calculateAttackDamage();
            cout << "  " << name << " attacks for " << damage << " damage!" << endl;
            humanTarget->recieveDemage(damage);
        }

        return true;
    }

    bool isBoss() const
    {
        return alienType == "Boss";
    }
    string getSpecialAbility() const
    {
        return specialAbility;
    }
    string getType() const { return alienType; }
    int getAttackPower() const { return attackPower; }
    int getAggression() const { return aggression; }

    ~Alien() {}
};