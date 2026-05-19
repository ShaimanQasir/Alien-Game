
#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

class Environment
{
private:
    string zoneName;
    string effectType;
    int effectValue;
    int posX, posY;
    char uniqueIdentifier;

public:
    // Constructor
    Environment(string name = "Unknown", string effect = "None", int value = 0)
    {
        zoneName = name;
        effectType = effect;
        effectValue = value;
        posX = -1;
        posY = -1;
        uniqueIdentifier = ' ';
    }

    char getUniqueIndetifier() const { return uniqueIdentifier; }
    int getPositionX() const { return posX; }
    int getPositionY() const { return posY; }
    string getZoneName() const { return zoneName; }
    string getEffectType() const { return effectType; }
    int getEffectValue() const { return effectValue; }

    void setPosition(int x, int y)
    {
        posX = x;
        posY = y;
    }

    void setUniqueIdentifier(char c)
    {
        uniqueIdentifier = c;
    }
};