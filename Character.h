// Name: [Your Name]
// Student ID: [Your ID]
// Assignment: Final Project - Human vs Alien on Planet Xerox-9

#ifndef CHARACTER_H
#define CHARACTER_H

#include <iostream>
#include <string>
using namespace std;

// Base class for all characters in the game
class Character {
protected:
    string characterName;
    int currentHealth;
    int maxHealth;
    bool isAlive;
    int positionX;
    int positionY;
    
public:
    // Constructor with default parameters
    Character(string name = "Unknown", int health = 100, int x = 0, int y = 0) {
        characterName = name;
        currentHealth = health;
        maxHealth = health;
        isAlive = true;
        positionX = x;
        positionY = y;
    }
    
    // Virtual destructor for proper cleanup
    virtual ~Character() {}
    
    // Pure virtual function - must be implemented by derived classes
    virtual void displayInfo() = 0;
    virtual void performAction() = 0;
    
    // Virtual function for taking damage
    virtual void receiveDamage(int damageAmount) {
        if (!isAlive) return;
        
        currentHealth -= damageAmount;
        if (currentHealth <= 0) {
            currentHealth = 0;
            isAlive = false;
        }
    }
    
    // Position management
    void setPosition(int x, int y) { positionX = x; positionY = y; }
    int getPositionX() const { return positionX; }
    int getPositionY() const { return positionY; }
    
    // Getter methods
    string getName() const { return characterName; }
    int getHealth() const { return currentHealth; }
    int getMaxHealth() const { return maxHealth; }
    bool checkIfAlive() const { return isAlive; }
    
    // Setter for alive status
    void setAliveStatus(bool status) {
        isAlive = status;
        if (!status) currentHealth = 0;
    }
    
    // Heal function
    void restoreHealth(int amount) {
        if (!isAlive) return;
        currentHealth += amount;
        if (currentHealth > maxHealth) currentHealth = maxHealth;
    }
};

#endif