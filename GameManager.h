// Name: [Your Name]
// Student ID: [Your ID]
// Assignment: Final Project - Human vs Alien on Planet Xerox-9

#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H

#include "Human.h"
#include "Alien.h"
#include "Weapon.h"
#include "Superpower.h"
#include "Environment.h"
#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <algorithm>

using namespace std;

class GameManager {
private:
    vector<Human*> humans;
    vector<Alien*> aliens;
    vector<Weapon*> weapons;
    vector<Superpower*> powers;
    vector<Environment*> environments;
    
    // Grid system
    static const int GRID_SIZE = 8;
    char gameGrid[GRID_SIZE][GRID_SIZE];
    
    // Game state
    int currentRound;
    int artifactsCollected;
    int artifactsNeeded;
    bool missionComplete;
    bool gameOver;
    int maxRounds;
    int extractionZoneX, extractionZoneY;
    
public:
    // Constructor
    GameManager() {
        currentRound = 1;
        artifactsCollected = 0;
        artifactsNeeded = 2;
        missionComplete = false;
        gameOver = false;
        maxRounds = 20;
        extractionZoneX = GRID_SIZE - 1;
        extractionZoneY = GRID_SIZE - 1;
        srand(static_cast<unsigned>(time(0)));
    }
    
    // Destructor
    ~GameManager() {
        for (auto h : humans) delete h;
        for (auto a : aliens) delete a;
        for (auto w : weapons) delete w;
        for (auto p : powers) delete p;
        for (auto e : environments) delete e;
    }
    
    // File loading
    bool loadWeapons(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "ERROR: Cannot open weapons file!" << endl;
            return false;
        }
        
        string line;
        while (getline(file, line)) {
            if (line.empty() || line[0] == '#') continue;
            
            istringstream iss(line);
            int id, damage, ammo, range;
            string name, type, effect;
            
            if (iss >> id >> name >> type >> damage >> ammo >> range >> effect) {
                weapons.push_back(new Weapon(id, name, type, damage, ammo, range, effect));
            }
        }
        file.close();
        cout << "Loaded " << weapons.size() << " weapons" << endl;
        return true;
    }
    
    bool loadSuperpowers(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "ERROR: Cannot open superpowers file!" << endl;
            return false;
        }
        
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            istringstream iss(line);
            int id;
            string name, effect, amount;
            
            if (iss >> id >> name >> effect >> amount) {
                powers.push_back(new Superpower(id, name, effect, amount));
            }
        }
        file.close();
        cout << "Loaded " << powers.size() << " superpowers" << endl;
        return true;
    }
    
    bool loadHumans(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "ERROR: Cannot open humans file!" << endl;
            return false;
        }
        
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            istringstream iss(line);
            string name, type;
            int health, stamina, shield, weaponID, powerID;
            
            if (iss >> name >> type >> health >> stamina >> shield >> weaponID >> powerID) {
                humans.push_back(new Human(name, type, health, stamina, shield, weaponID, powerID));
            }
        }
        file.close();
        
        // Link weapons and powers to humans
        for (auto human : humans) {
            for (auto weapon : weapons) {
                if (weapon->getID() == human->getWeaponIDToLink()) {
                    human->linkWeapon(weapon);
                    break;
                }
            }
            for (auto power : powers) {
                if (power->getID() == human->getPowerIDToLink()) {
                    human->linkPower(power);
                    break;
                }
            }
        }
        
        cout << "Loaded " << humans.size() << " humans" << endl;
        return true;
    }
    
    bool loadAliens(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "ERROR: Cannot open aliens file!" << endl;
            return false;
        }
        
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            istringstream iss(line);
            string name, type, ability;
            int health, attack, aggression;
            
            if (iss >> name >> type >> health >> attack >> aggression >> ability) {
                aliens.push_back(new Alien(name, type, health, attack, aggression, ability));
            }
        }
        file.close();
        cout << "Loaded " << aliens.size() << " aliens" << endl;
        return true;
    }
    
    bool loadEnvironment(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "ERROR: Cannot open environment file!" << endl;
            return false;
        }
        
        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            istringstream iss(line);
            string name, effect, value;
            
            if (iss >> name >> effect >> value) {
                environments.push_back(new Environment(name, effect, value));
            }
        }
        file.close();
        cout << "Loaded " << environments.size() << " environment zones" << endl;
        return true;
    }
    
    bool loadAllFiles() {
        cout << "\n=== LOADING GAME DATA ===" << endl;
        
        bool success = true;
        success = success && loadWeapons("weapon.txt");
        success = success && loadSuperpowers("superpowers.txt");
        success = success && loadHumans("human.txt");
        success = success && loadAliens("alien.txt");
        success = success && loadEnvironment("enviroment.txt");
        
        if (success) {
            cout << "✅ All files loaded successfully!" << endl;
        } else {
            cout << "❌ Failed to load some files!" << endl;
        }
        
        return success;
    }
    
    // Grid system
    void initializeGrid() {
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                gameGrid[i][j] = '.';
            }
        }
        
        // Place humans with spacing
        for (auto human : humans) {
            int x, y;
            do {
                x = rand() % (GRID_SIZE/2); // Start humans on left side
                y = rand() % GRID_SIZE;
            } while (gameGrid[x][y] != '.');
            
            human->setPosition(x, y);
            gameGrid[x][y] = 'H';
        }
        
        // Place aliens with spacing
        for (auto alien : aliens) {
            int x, y;
            do {
                x = (GRID_SIZE/2) + rand() % (GRID_SIZE/2); // Start aliens on right side
                y = rand() % GRID_SIZE;
            } while (gameGrid[x][y] != '.');
            
            alien->setPosition(x, y);
            gameGrid[x][y] = 'A';
        }
        
        // Set extraction zone
        gameGrid[extractionZoneX][extractionZoneY] = 'E';
    }
    
    void updateGrid() {
        for (int i = 0; i < GRID_SIZE; i++) {
            for (int j = 0; j < GRID_SIZE; j++) {
                gameGrid[i][j] = '.';
            }
        }
        
        gameGrid[extractionZoneX][extractionZoneY] = 'E';
        
        for (auto alien : aliens) {
            if (alien->checkIfAlive()) {
                int x = alien->getPositionX();
                int y = alien->getPositionY();
                gameGrid[x][y] = 'A';
            }
        }
        
        for (auto human : humans) {
            if (human->checkIfAlive()) {
                int x = human->getPositionX();
                int y = human->getPositionY();
                gameGrid[x][y] = 'H';
            }
        }
    }
    
    void displayGrid() {
        cout << "\n    ";
        for (int i = 0; i < GRID_SIZE; i++) cout << i << "   ";
        cout << "\n  ";
        for (int i = 0; i < GRID_SIZE; i++) cout << "+---";
        cout << "+\n";
        
        for (int y = 0; y < GRID_SIZE; y++) {
            cout << y << " ";
            for (int x = 0; x < GRID_SIZE; x++) {
                cout << "| " << gameGrid[x][y] << " ";
            }
            cout << "|\n  ";
            for (int i = 0; i < GRID_SIZE; i++) cout << "+---";
            cout << "+\n";
        }
        
        cout << "\nLegend: H=Human, A=Alien, E=Extraction, .=Empty\n";
    }
    
    // Display functions
    void clearScreen() {
        system("clear || cls");
    }
    
    void waitForInput() {
        cout << "\nPress ENTER to continue...";
        cin.ignore();
        cin.get();
    }
    
    void displayWelcome() {
        clearScreen();
        cout << "==============================================\n";
        cout << "    HUMAN VS ALIEN: PLANET XEROX-9\n";
        cout << "==============================================\n";
        cout << "Mission Objectives:\n";
        cout << "🎯 Collect " << artifactsNeeded << " artifacts\n";
        cout << "⚔️  Defeat all alien forces\n"; 
        cout << "🏃 Reach extraction zone (E)\n";
        cout << "⏰ Survive for " << maxRounds << " rounds\n";
        cout << "==============================================\n";
    }
    
    void displayRoundInfo() {
        cout << "==============================================\n";
        cout << "          ROUND " << currentRound << " / " << maxRounds << "\n";
        cout << "==============================================\n";
        cout << "📦 Artifacts: " << artifactsCollected << "/" << artifactsNeeded;
        cout << " | 👥 Humans: " << countAliveHumans() << "/" << humans.size();
        cout << " | 👾 Aliens: " << countAliveAliens() << "/" << aliens.size() << "\n";
    }
    
    void displayStatus() {
        cout << "\n=== HUMAN TEAM ===\n";
        for (auto human : humans) {
            if (human->checkIfAlive()) human->displayInfo();
        }
        
        cout << "\n=== ALIEN FORCES ===\n";
        for (auto alien : aliens) {
            if (alien->checkIfAlive()) alien->displayInfo();
        }
    }
    
    // Utility functions
    bool isValidPosition(int x, int y) {
        return x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE;
    }
    
    bool isPositionEmpty(int x, int y) {
        char cell = gameGrid[x][y];
        return cell == '.' || cell == 'E';
    }
    
    int calculateDistance(int x1, int y1, int x2, int y2) {
        return abs(x1 - x2) + abs(y1 - y2);
    }
    
    vector<pair<int, int>> getValidMoves(int x, int y, int range = 1) {
        vector<pair<int, int>> moves;
        int directions[4][2] = {{0,1}, {1,0}, {0,-1}, {-1,0}};
        
        for (auto dir : directions) {
            for (int step = 1; step <= range; step++) {
                int newX = x + dir[0] * step;
                int newY = y + dir[1] * step;
                
                if (!isValidPosition(newX, newY)) break;
                if (!isPositionEmpty(newX, newY)) break;
                
                moves.push_back({newX, newY});
                if (step >= range) break; // Respect movement range
            }
        }
        return moves;
    }
    
    vector<pair<int, int>> getAttackTargets(int x, int y, int range = 1) {
        vector<pair<int, int>> targets;
        int directions[4][2] = {{0,1}, {1,0}, {0,-1}, {-1,0}};
        
        for (auto dir : directions) {
            for (int step = 1; step <= range; step++) {
                int targetX = x + dir[0] * step;
                int targetY = y + dir[1] * step;
                
                if (!isValidPosition(targetX, targetY)) break;
                
                // Can attack any position within range
                targets.push_back({targetX, targetY});
                
                if (step >= range) break;
            }
        }
        return targets;
    }
    
    Alien* findAlienAt(int x, int y) {
        for (auto alien : aliens) {
            if (alien->checkIfAlive() && alien->getPositionX() == x && alien->getPositionY() == y) {
                return alien;
            }
        }
        return nullptr;
    }
    
    Human* findHumanAt(int x, int y) {
        for (auto human : humans) {
            if (human->checkIfAlive() && human->getPositionX() == x && human->getPositionY() == y) {
                return human;
            }
        }
        return nullptr;
    }
    
    int countAliveHumans() {
        int count = 0;
        for (auto human : humans) if (human->checkIfAlive()) count++;
        return count;
    }
    
    int countAliveAliens() {
        int count = 0;
        for (auto alien : aliens) if (alien->checkIfAlive()) count++;
        return count;
    }
    
    bool allBossesDefeated() {
        for (auto alien : aliens) {
            if (alien->isBoss() && alien->checkIfAlive()) return false;
        }
        return true;
    }
    
    // Human actions
    void humanMove(Human* human) {
        int x = human->getPositionX();
        int y = human->getPositionY();
        int moveRange = human->getMovementRange();
        
        auto moves = getValidMoves(x, y, moveRange);
        if (moves.empty()) {
            cout << "  No valid moves available!\n";
            return;
        }
        
        cout << "\nAvailable moves (Range: " << moveRange << "):\n";
        for (int i = 0; i < moves.size(); i++) {
            cout << i+1 << ". Move to (" << moves[i].first << "," << moves[i].second << ")\n";
        }
        cout << "Choice: ";
        
        int choice;
        cin >> choice;
        
        if (choice < 1 || choice > moves.size()) {
            cout << "  Invalid choice!\n";
            return;
        }
        
        int newX = moves[choice-1].first;
        int newY = moves[choice-1].second;
        
        human->move(newX, newY);
        cout << "  " << human->getName() << " moves to (" << newX << "," << newY << ")\n";
        
        if (newX == extractionZoneX && newY == extractionZoneY) {
            cout << "  *** " << human->getName() << " reached extraction zone! ***\n";
        }
    }
    
    void humanAttack(Human* human) {
        int x = human->getPositionX();
        int y = human->getPositionY();
        
        auto targets = getAttackTargets(x, y, 1); // Melee range
        vector<Alien*> availableTargets;
        
        cout << "\nAvailable targets:\n";
        int index = 1;
        for (auto target : targets) {
            Alien* alien = findAlienAt(target.first, target.second);
            if (alien) {
                availableTargets.push_back(alien);
                cout << index++ << ". " << alien->getName() << " at (" 
                     << target.first << "," << target.second << ") "
                     << "HP: " << alien->getHealth() << "/" << alien->getMaxHealth() << "\n";
            }
        }
        
        if (availableTargets.empty()) {
            cout << "  No aliens in attack range!\n";
            return;
        }
        
        cout << "Choice: ";
        int choice;
        cin >> choice;
        
        if (choice < 1 || choice > availableTargets.size()) {
            cout << "  Invalid choice!\n";
            return;
        }
        
        Alien* target = availableTargets[choice-1];
        int damage = human->performAttack();
        if (damage > 0) {
            target->receiveDamage(damage);
            cout << "  " << human->getName() << " attacks " << target->getName() 
                 << " for " << damage << " damage!\n";
            
            if (!target->checkIfAlive()) {
                cout << "  *** " << target->getName() << " eliminated! ***\n";
                if (rand() % 100 < 30 && artifactsCollected < artifactsNeeded) {
                    artifactsCollected++;
                    cout << "  *** ARTIFACT FOUND! " << artifactsCollected << "/" << artifactsNeeded << " ***\n";
                }
            }
        }
    }
    
    void humanUsePower(Human* human) {
        if (!human->getPower()) {
            cout << "  No special power available!\n";
            return;
        }
        
        int bonus = human->useSpecialAbility();
        if (human->getPower()->getEffectType() == "AreaDamage") {
            cout << "  " << human->getName() << " uses " << human->getPower()->getName() << "!\n";
            for (auto alien : aliens) {
                if (alien->checkIfAlive()) {
                    alien->receiveDamage(bonus);
                    cout << "  Area damage to " << alien->getName() << "!\n";
                }
            }
        } else {
            cout << "  Power used successfully!\n";
        }
    }
    
    void medicHeal(Human* medic) {
        vector<Human*> injuredHumans;
        
        cout << "\nSelect teammate to heal:\n";
        int index = 1;
        for (auto human : humans) {
            if (human->checkIfAlive() && human != medic) {
                injuredHumans.push_back(human);
                cout << index++ << ". " << human->getName() 
                     << " HP: " << human->getHealth() << "/" << human->getMaxHealth() << "\n";
            }
        }
        
        if (injuredHumans.empty()) {
            cout << "  No teammates need healing!\n";
            return;
        }
        
        cout << "Choice: ";
        int choice;
        cin >> choice;
        
        if (choice < 1 || choice > injuredHumans.size()) {
            cout << "  Invalid choice!\n";
            return;
        }
        
        medic->healTeammate(injuredHumans[choice-1]);
    }
    
    void processHumanTurn() {
        cout << "\n=== HUMAN TURN ===\n";
        
        for (auto human : humans) {
            if (!human->checkIfAlive()) continue;
            
            cout << "\n--- " << human->getName() << "'s Turn ---\n";
            displayGrid();
            human->displayInfo();
            
            cout << "\nChoose action:\n";
            cout << "1. Move\n";
            cout << "2. Attack\n";
            cout << "3. Use Special Power\n";
            if (human->getType() == "Medic") {
                cout << "4. Heal Teammate\n";
            }
            cout << "Choice: ";
            
            int choice;
            cin >> choice;
            
            switch(choice) {
                case 1: humanMove(human); break;
                case 2: humanAttack(human); break;
                case 3: humanUsePower(human); break;
                case 4: 
                    if (human->getType() == "Medic") medicHeal(human);
                    else cout << "  Invalid choice!\n";
                    break;
                default: cout << "  Invalid choice!\n";
            }
            
            human->checkDeathConditions();
            updateGrid();
            
            if (checkWinCondition() || checkLoseCondition()) return;
        }
    }
    
    // Alien AI
    void moveAlien(Alien* alien) {
        int ax = alien->getPositionX();
        int ay = alien->getPositionY();
        
        // Find nearest human
        Human* nearestHuman = nullptr;
        int minDistance = GRID_SIZE * 2;
        
        for (auto human : humans) {
            if (!human->checkIfAlive()) continue;
            int dist = calculateDistance(ax, ay, human->getPositionX(), human->getPositionY());
            if (dist < minDistance) {
                minDistance = dist;
                nearestHuman = human;
            }
        }
        
        if (!nearestHuman) return;
        
        // Move toward human
        if (minDistance > 1) {
            int hx = nearestHuman->getPositionX();
            int hy = nearestHuman->getPositionY();
            
            // Try to move closer to human
            vector<pair<int, int>> bestMoves;
            int currentDist = minDistance;
            
            int directions[4][2] = {{0,1}, {1,0}, {0,-1}, {-1,0}};
            for (auto dir : directions) {
                int newX = ax + dir[0];
                int newY = ay + dir[1];
                
                if (isValidPosition(newX, newY) && isPositionEmpty(newX, newY)) {
                    int newDist = calculateDistance(newX, newY, hx, hy);
                    if (newDist < currentDist) {
                        bestMoves.push_back({newX, newY});
                    }
                }
            }
            
            if (!bestMoves.empty()) {
                auto move = bestMoves[rand() % bestMoves.size()];
                alien->setPosition(move.first, move.second);
                cout << "  " << alien->getName() << " moves toward " << nearestHuman->getName() << "\n";
            }
        }
    }
    
    void processAlienTurn() {
        cout << "\n=== ALIEN TURN ===\n";
        
        for (auto alien : aliens) {
            if (!alien->checkIfAlive()) continue;
            
            // Check for adjacent humans to attack
            bool attacked = false;
            int ax = alien->getPositionX();
            int ay = alien->getPositionY();
            
            int directions[4][2] = {{0,1}, {1,0}, {0,-1}, {-1,0}};
            for (auto dir : directions) {
                int checkX = ax + dir[0];
                int checkY = ay + dir[1];
                
                Human* target = findHumanAt(checkX, checkY);
                if (target && target->checkIfAlive()) {
                    alien->attackHuman(target);
                    attacked = true;
                    break;
                }
            }
            
            // If no attack, move toward humans
            if (!attacked) {
                moveAlien(alien);
            }
            
            updateGrid();
            
            if (checkWinCondition() || checkLoseCondition()) return;
        }
    }
    
    // Environment and effects
    void applyEnvironmentEffects() {
        cout << "\n=== ENVIRONMENT EFFECTS ===\n";
        
        for (auto human : humans) {
            if (!human->checkIfAlive()) continue;
            
            // Apply random environment effect (25% chance)
            if (rand() % 100 < 25 && !environments.empty()) {
                Environment* zone = environments[rand() % environments.size()];
                cout << "  " << human->getName() << " experiences " << zone->getZoneName() << "!\n";
                zone->applyEffect(human);
                human->checkDeathConditions();
            }
        }
    }
    
    void processPoisonEffects() {
        for (auto human : humans) {
            if (human->checkIfAlive()) {
                human->processPoisonDamage();
            }
        }
    }
    
    // Win/lose conditions
    bool checkWinCondition() {
        bool atExtraction = false;
        for (auto human : humans) {
            if (human->checkIfAlive() && human->hasReachedExtraction(extractionZoneX, extractionZoneY)) {
                atExtraction = true;
                break;
            }
        }
        
        return allBossesDefeated() && 
               artifactsCollected >= artifactsNeeded && 
               atExtraction &&
               countAliveHumans() > 0;
    }
    
    bool checkLoseCondition() {
        return countAliveHumans() == 0 || currentRound > maxRounds;
    }
    
    void displayGameResult() {
        clearScreen();
        cout << "==============================================\n";
        
        if (checkWinCondition()) {
            cout << "          *** MISSION ACCOMPLISHED ***\n";
            cout << "==============================================\n";
            cout << "🎉 All objectives completed!\n";
            cout << "👥 Survivors: " << countAliveHumans() << " humans\n";
            cout << "📦 Artifacts: " << artifactsCollected << "/" << artifactsNeeded << "\n";
            cout << "👾 Aliens defeated: " << (aliens.size() - countAliveAliens()) << "/" << aliens.size() << "\n";
            cout << "🏆 The team returns home as heroes!\n";
        } else {
            cout << "          *** MISSION FAILED ***\n";
            cout << "==============================================\n";
            if (countAliveHumans() == 0) {
                cout << "💀 All humans have perished...\n";
            } else {
                cout << "⏰ Time ran out! Mission incomplete.\n";
            }
            cout << "📦 Artifacts: " << artifactsCollected << "/" << artifactsNeeded << "\n";
            cout << "👥 Final survivors: " << countAliveHumans() << "\n";
        }
        
        cout << "==============================================\n";
    }
    
    // Recursive gameplay as per PDF
    void playRound() {
        if (checkWinCondition() || checkLoseCondition()) return;
        
        displayRoundInfo();
        displayGrid();
        displayStatus();
        
        processHumanTurn();
        if (checkWinCondition() || checkLoseCondition()) return;
        
        processAlienTurn();
        if (checkWinCondition() || checkLoseCondition()) return;
        
        applyEnvironmentEffects();
        processPoisonEffects();
        
        currentRound++;
        
        if (currentRound <= maxRounds && !checkWinCondition() && !checkLoseCondition()) {
            waitForInput();
            playRound(); // Recursive call for next round
        }
    }
    
    void playGame() {
        if (!loadAllFiles()) {
            cout << "❌ Cannot start game due to loading errors!\n";
            return;
        }
        
        initializeGrid();
        displayWelcome();
        waitForInput();
        
        // Start recursive gameplay
        playRound();
        
        displayGameResult();
    }
    
    void startGame() {
        playGame();
    }
};

#endif