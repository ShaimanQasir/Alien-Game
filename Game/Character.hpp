#pragma once
#include <iostream>
using namespace std;

class Character
{
protected:
    string name;
    int health;
    int maxHealth;
    bool isAlive;
    int positionX;
    int positionY;

public:
    Character(string name = "Unknown", int health = 100, int x = 0, int y = 0)
    {
        this->name = name;
        this->health = health;
        maxHealth = health;
        isAlive = true;
        positionX = x;
        positionY = y;
    }

    virtual ~Character() {}
    virtual void displayInfo() = 0;
    
    void setPosition(int x, int y)
    {
        positionX = x;
        positionY = y;
    }
    int getPositionX() const { return positionX; }
    int getPositionY() const { return positionY; }

    string getName() const { return name; }
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    bool checkIfAlive() const { return isAlive; }

    void setAliveStatus(bool status)
    {
        isAlive = status;
        if (!status)
            health = 0;
    }

    void restoreHealth(int amount)
    {
        if (!isAlive)
            return;
        health += amount;
        if (health > maxHealth)
        {
            health = maxHealth;
        }
    }
};