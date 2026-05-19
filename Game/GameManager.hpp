#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Human.hpp"
#include "Alien.hpp"
#include "Envoirment.hpp"
#include "Weapon.hpp"
#include "Superpower.hpp"

using namespace std;

struct PosPair
{
    int x, y;
    char env = ' ';
    bool isEXT = false;
};

class GameManager
{
private:
    Human *humans;
    int humansSize;
    Alien *aliens;
    int alienSize;
    Superpower *powers;
    int powerSize;
    Weapon *weapons;
    int weaponsSize;
    Environment *environments;
    int environmentSize;

    const int GRID_SIZE = 10;
    char **gameGrid;

    int currentRound;
    int artifactsCollected;
    int artifactsNeeded;
    bool missionComplete;
    bool gameOver;
    int extZoneX, extZoneY;

    int countLines(const string &filename)
    {
        ifstream file(filename);
        if (!file.is_open())
            return 0;

        int count = 0;
        string line;
        while (getline(file, line))
        {
            if (!line.empty())
                count++;
        }
        file.close();
        return count;
    }

    Alien *findAlienAt(int x, int y)
    {
        for (int i = 0; i < alienSize; i++)
        {
            if (aliens[i].checkIfAlive() && aliens[i].getPositionX() == x && aliens[i].getPositionY() == y)
            {
                return &aliens[i];
            }
        }
        return nullptr;
    }

    Human *findHumanAt(int x, int y)
    {
        for (int i = 0; i < humansSize; i++)
        {
            if (humans[i].checkIfAlive() && humans[i].getPositionX() == x && humans[i].getPositionY() == y)
            {
                return &humans[i];
            }
        }
        return nullptr;
    }

    int countAliveHumans()
    {
        int count = 0;
        for (int i = 0; i < humansSize; i++)
            if (humans[i].checkIfAlive())
                count++;
        return count;
    }

    int countAliveAliens()
    {
        int count = 0;
        for (int i = 0; i < alienSize; i++)
            if (aliens[i].checkIfAlive())
                count++;
        return count;
    }

    bool isBossDefeated()
    {
        for (int i = 0; i < alienSize; i++)
        {
            if (aliens[i].isBoss() && !aliens[i].checkIfAlive())
                return true;
        }
        return false;
    }

    void parseRange(const string &rangeStr, int &minVal, int &maxVal)
    {
        int dashPos = rangeStr.find('-');
        if (dashPos != string::npos)
        {
            minVal = atoi(rangeStr.substr(0, dashPos).c_str());
            maxVal = atoi(rangeStr.substr(dashPos + 1).c_str());
        }
        else
        {
            minVal = maxVal = atoi(rangeStr.c_str());
        }
    }

    void initializeGrid()
    {
        for (int i = 0; i < GRID_SIZE; i++)
        {
            for (int j = 0; j < GRID_SIZE; j++)
            {
                gameGrid[i][j] = '.';
            }
        }

        gameGrid[extZoneX][extZoneY] = 'E';

        char envIdentifiers[] = {'S', 'R', 'U', 'C', 'W', 'V'};
        for (int i = 0; i < environmentSize; i++)
        {
            int x, y;
            do
            {
                x = rand() % GRID_SIZE;
                y = rand() % GRID_SIZE;
            } while (gameGrid[x][y] != '.');

            gameGrid[x][y] = envIdentifiers[i];
            environments[i].setPosition(x, y);
            environments[i].setUniqueIdentifier(envIdentifiers[i]);
        }

        for (int i = 0; i < humansSize; i++)
        {
            int x, y;
            do
            {
                x = rand() % (GRID_SIZE / 2);
                y = rand() % GRID_SIZE;
            } while (findHumanAt(x, y) != nullptr);

            humans[i].setPosition(x, y);
            gameGrid[x][y] = 'H';
        }

        for (int i = 0; i < alienSize; i++)
        {
            int x, y;
            do
            {
                x = (GRID_SIZE / 2) + rand() % (GRID_SIZE / 2);
                y = rand() % GRID_SIZE;
            } while (findAlienAt(x, y) != nullptr);

            aliens[i].setPosition(x, y);
            gameGrid[x][y] = 'A';
        }
    }

    void displayGrid(bool x = true)
    {
        cout << "\n=== GAME GRID ===" << endl;
        cout << "  ";
        for (int i = 0; i < GRID_SIZE; i++)
        {
            cout << i % 10 << " ";
        }
        cout << "\n";

        for (int i = 0; i < GRID_SIZE; i++)
        {
            cout << i % 10 << " ";
            for (int j = 0; j < GRID_SIZE; j++)
            {
                cout << gameGrid[j][i] << " ";
            }
            cout << "\n";
        }

        if (x)
        {
            cout << "\n=== GRID LEGEND ===" << endl;
            cout << "H = Human\tA = Alien\tE = Extraction Zone" << endl;
            cout << "S = SafeZone\tR = RadiationField\tU = SupplyStation" << endl;
            cout << "C = CliffArea\tW = Swamp\t\tV = Volcano" << endl;
            cout << ". = Empty Space" << endl;
        }
    }

    void displayWelcome()
    {
        clearScreen();
        cout << "==============================================\n";
        cout << "    HUMAN VS ALIEN: PLANET XEROX-9\n";
        cout << "==============================================\n";
        cout << "Mission Objectives:\n";
        cout << "-> Collect " << artifactsNeeded << " artifacts\n";
        cout << "->  Defeat all alien forces\n";
        cout << "-> Reach extraction zone (E)\n";
        cout << "==============================================\n";
    }

    void displayRoundInfo()
    {
        cout << "==============================================\n";
        cout << "          ROUND " << currentRound << "\n";
        cout << "==============================================\n";
        cout << "=> Artifacts: " << artifactsCollected << "/" << artifactsNeeded;
        cout << " | -> Humans: " << countAliveHumans() << "/" << humansSize;
        cout << " | -> Aliens: " << countAliveAliens() << "/" << alienSize << "\n";
    }

    bool isValidPosition(int x, int y)
    {
        return (x >= 0 && x < GRID_SIZE && y >= 0 && y < GRID_SIZE);
    }

    string getEnvName(char c)
    {
        for (int i = 0; i < environmentSize; i++)
        {
            if (c == environments[i].getUniqueIndetifier())
            {
                return environments[i].getZoneName();
            }
        }
        return "";
    }

    void getValidMovePositions(int x, int y, PosPair *&validMoves, int &size, int range = 1)
    {
        int dir[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        size = 0;

        for (int i = 0; i < 4; i++)
        {
            for (int j = 1; j <= range; j++)
            {
                int newX = x + dir[i][0] * j;
                int newY = y + dir[i][1] * j;

                if (!isValidPosition(newX, newY))
                    break;

                if (gameGrid[newX][newY] == '.' || gameGrid[newX][newY] == 'E' ||
                    gameGrid[newX][newY] == 'S' || gameGrid[newX][newY] == 'R' ||
                    gameGrid[newX][newY] == 'U' || gameGrid[newX][newY] == 'C' ||
                    gameGrid[newX][newY] == 'W' || gameGrid[newX][newY] == 'V')
                {
                    size++;
                }
                else
                {
                    break;
                }
            }
        }

        validMoves = new PosPair[size];
        int index = 0;

        for (int i = 0; i < 4; i++)
        {
            for (int j = 1; j <= range; j++)
            {
                int newX = x + dir[i][0] * j;
                int newY = y + dir[i][1] * j;

                if (!isValidPosition(newX, newY))
                    break;

                if (gameGrid[newX][newY] == '.' || gameGrid[newX][newY] == 'E' ||
                    gameGrid[newX][newY] == 'S' || gameGrid[newX][newY] == 'R' ||
                    gameGrid[newX][newY] == 'U' || gameGrid[newX][newY] == 'C' ||
                    gameGrid[newX][newY] == 'W' || gameGrid[newX][newY] == 'V')
                {
                    validMoves[index].x = newX;
                    validMoves[index].y = newY;
                    validMoves[index].env = gameGrid[newX][newY];
                    validMoves[index].isEXT = (gameGrid[newX][newY] == 'E');
                    index++;
                }
                else
                {
                    break;
                }
            }
        }
    }

    void humanMove(Human *human)
    {
        if (!human->checkIfAlive())
            return;

        int x = human->getPositionX();
        int y = human->getPositionY();

        PosPair *validMoves = nullptr;
        int validMovesSize = 0;

        getValidMovePositions(x, y, validMoves, validMovesSize, human->getMovementRange());

        if (validMovesSize == 0)
        {
            cout << "  No valid moves available for " << human->getName() << "!" << endl;
            return;
        }

        cout << "\nAvailable moves for " << human->getName() << " (Range: " << human->getMovementRange() << "):\n";
        for (int i = 0; i < validMovesSize; i++)
        {
            cout << i + 1 << ". Move to (" << validMoves[i].x << "," << validMoves[i].y << ")";

            if (validMoves[i].isEXT)
            {
                cout << " [Extraction Zone]";
            }
            else if (validMoves[i].env != '.')
            {
                string envName = getEnvName(validMoves[i].env);
                if (!envName.empty())
                {
                    cout << " [" << envName << "]";
                }
            }
            cout << endl;
        }
        cout << "0. Cancel move\n";
        cout << "Choice: ";

        int choice;
        cin >> choice;

        if (choice == 0)
        {
            cout << "  Move cancelled." << endl;
            delete[] validMoves;
            return;
        }

        if (choice < 1 || choice > validMovesSize)
        {
            cout << "  Invalid choice!" << endl;
            delete[] validMoves;
            return;
        }

        PosPair selectedMove = validMoves[choice - 1];

        string terrainType = "Normal";
        if (selectedMove.env == 'W')
            terrainType = "Swamp";
        else if (selectedMove.env == 'C')
            terrainType = "Cliff";
        else if (selectedMove.env == 'V')
            terrainType = "Volcano";

        gameGrid[x][y] = '.';
        for (int i = 0; i < environmentSize; i++)
        {
            if (environments[i].getPositionX() == x && environments[i].getPositionY() == y)
            {
                gameGrid[x][y] = environments[i].getUniqueIndetifier();
                break;
            }
        }

        human->move(selectedMove.x, selectedMove.y, terrainType);
        gameGrid[selectedMove.x][selectedMove.y] = 'H';

        cout << "  " << human->getName() << " moved to (" << selectedMove.x << "," << selectedMove.y << ")" << endl;

        if (selectedMove.isEXT)
        {
            cout << "  *** " << human->getName() << " reached the extraction zone! ***" << endl;
        }

        delete[] validMoves;
    }

    int calculateDistance(int x1, int y1, int x2, int y2)
    {
        return abs(x1 - x2) + abs(y1 - y2);
    }

    void getValidAttackPositions(int x, int y, PosPair *&validAttacks, int &size, int range = 1)
    {
        int dir[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        size = 0;

        for (int i = 0; i < 4; i++)
        {
            for (int j = 1; j <= range; j++)
            {
                int targetX = x + dir[i][0] * j;
                int targetY = y + dir[i][1] * j;

                if (!isValidPosition(targetX, targetY))
                    break;

                if (gameGrid[targetX][targetY] == 'A')
                {
                    int distance = calculateDistance(x, y, targetX, targetY);
                    if (distance <= range)
                    {
                        size++;
                    }
                }
                else if (gameGrid[targetX][targetY] != '.')
                {
                    break;
                }
            }
        }

        validAttacks = new PosPair[size];
        int index = 0;

        for (int i = 0; i < 4; i++)
        {
            for (int j = 1; j <= range; j++)
            {
                int targetX = x + dir[i][0] * j;
                int targetY = y + dir[i][1] * j;

                if (!isValidPosition(targetX, targetY))
                    break;

                if (gameGrid[targetX][targetY] == 'A')
                {
                    int distance = calculateDistance(x, y, targetX, targetY);
                    if (distance <= range)
                    {
                        validAttacks[index].x = targetX;
                        validAttacks[index].y = targetY;
                        validAttacks[index].env = 'A';
                        index++;
                    }
                }
                else if (gameGrid[targetX][targetY] != '.')
                {
                    break;
                }
            }
        }
    }

    void humanAttack(Human *human)
    {
        if (!human->checkIfAlive())
        {
            cout << "  " << human->getName() << " cannot attack - they are dead!" << endl;
            return;
        }

        if (human->getWeapon() == nullptr)
        {
            cout << "  " << human->getName() << " has no weapon to attack with!" << endl;
            return;
        }

        if (human->getStamina() < 10)
        {
            cout << "  " << human->getName() << " is too exhausted to attack! ("
                 << human->getStamina() << "/10 stamina required)" << endl;
            return;
        }

        int x = human->getPositionX();
        int y = human->getPositionY();
        int attackRange = human->getWeapon()->getRange();

        PosPair *validAttacks = nullptr;
        int validAttacksSize = 0;

        getValidAttackPositions(x, y, validAttacks, validAttacksSize, attackRange);

        if (validAttacksSize == 0)
        {
            cout << "  No aliens in attack range for " << human->getName() << "!" << endl;
            cout << "  Weapon: " << human->getWeapon()->getName()
                 << " (Range: " << attackRange << " tiles)" << endl;
            return;
        }

        cout << "\nAvailable attack targets for " << human->getName() << ":\n";
        cout << "Weapon: " << human->getWeapon()->getName()
             << " (Range: " << attackRange << ", Damage: " << human->getWeapon()->getBaseDamage() << ")\n";

        for (int i = 0; i < validAttacksSize; i++)
        {
            Alien *targetAlien = findAlienAt(validAttacks[i].x, validAttacks[i].y);

            if (targetAlien)
            {
                int distance = calculateDistance(x, y, validAttacks[i].x, validAttacks[i].y);
                cout << i + 1 << ". Attack " << targetAlien->getName()
                     << " at (" << validAttacks[i].x << "," << validAttacks[i].y << ")"
                     << " [Distance: " << distance << "/" << attackRange
                     << ", HP: " << targetAlien->getHealth() << "/" << targetAlien->getMaxHealth()
                     << ", Type: " << targetAlien->getType() << "]" << endl;
            }
        }
        cout << "0. Cancel attack\n";
        cout << "Choice: ";

        int choice;
        cin >> choice;

        if (choice == 0)
        {
            cout << "  Attack cancelled." << endl;
            delete[] validAttacks;
            return;
        }

        if (choice < 1 || choice > validAttacksSize)
        {
            cout << "  Invalid choice!" << endl;
            delete[] validAttacks;
            return;
        }

        PosPair selectedTarget = validAttacks[choice - 1];
        Alien *targetAlien = findAlienAt(selectedTarget.x, selectedTarget.y);

        if (!targetAlien)
        {
            cout << "  Target alien not found!" << endl;
            delete[] validAttacks;
            return;
        }

        int damage = human->performAttack();

        if (damage > 0)
        {
            targetAlien->recieveDemage(damage);

            if (!targetAlien->checkIfAlive())
            {
                cout << "  *** " << targetAlien->getName() << " has been eliminated! ***" << endl;

                gameGrid[selectedTarget.x][selectedTarget.y] = '.';
                for (int i = 0; i < environmentSize; i++)
                {
                    if (environments[i].getPositionX() == selectedTarget.x && environments[i].getPositionY() == selectedTarget.y)
                    {
                        gameGrid[selectedTarget.x][selectedTarget.y] = environments[i].getUniqueIndetifier();
                        break;
                    }
                }

                if (rand() % 100 < 30 && artifactsCollected < artifactsNeeded)
                {
                    artifactsCollected++;
                    cout << "  *** ARTIFACT FOUND! " << artifactsCollected
                         << "/" << artifactsNeeded << " ***" << endl;
                }

                if (targetAlien->isBoss())
                {
                    cout << "  *** BOSS DEFEATED! Major victory! ***" << endl;
                }
            }
            else
            {
                cout << "  " << targetAlien->getName() << " HP: "
                     << targetAlien->getHealth() << "/" << targetAlien->getMaxHealth() << endl;
            }
        }

        delete[] validAttacks;
    }

    void medicHeal(Human *medic)
    {
        int injuredCount = 0;
        for (int i = 0; i < humansSize; i++)
        {
            if (humans[i].checkIfAlive() && &humans[i] != medic && humans[i].getHealth() < humans[i].getMaxHealth())
            {
                injuredCount++;
            }
        }

        if (injuredCount == 0)
        {
            cout << "  No teammates need healing!\n";
            return;
        }

        Human **injuredHumans = new Human *[injuredCount];
        int index = 0;

        cout << "\nSelect teammate to heal:\n";
        for (int i = 0; i < humansSize; i++)
        {
            if (humans[i].checkIfAlive() && &humans[i] != medic && humans[i].getHealth() < humans[i].getMaxHealth())
            {
                injuredHumans[index] = &humans[i];
                cout << index + 1 << ". " << humans[i].getName()
                     << " HP: " << humans[i].getHealth() << "/" << humans[i].getMaxHealth() << "\n";
                index++;
            }
        }

        cout << "Choice: ";
        int choice;
        cin >> choice;

        if (choice < 1 || choice > injuredCount)
        {
            cout << "  Invalid choice!\n";
            delete[] injuredHumans;
            return;
        }

        medic->healTeammate(injuredHumans[choice - 1]);
        delete[] injuredHumans;
    }

    void humanUsePower(Human *human)
    {
        if (!human->getPower())
        {
            cout << "  No special power available!\n";
            return;
        }

        if (!human->checkIfAlive())
        {
            cout << "  " << human->getName() << " cannot use power - they are dead!\n";
            return;
        }

        if (human->getStamina() < 20)
        {
            cout << "  " << human->getName() << " is too exhausted to use special ability! ("
                 << human->getStamina() << "/20 stamina required)\n";
            return;
        }

        string effectType = human->getPower()->getEffectType();
        int bonus = human->useSpecialAbility();

        if (effectType == "AreaDamage")
        {
            cout << "  " << human->getName() << " uses " << human->getPower()->getName() << "!\n";
            bool hitAnyAlien = false;

            for (int i = 0; i < alienSize; i++)
            {
                if (aliens[i].checkIfAlive())
                {
                    aliens[i].recieveDemage(bonus);
                    cout << "  Area damage to " << aliens[i].getName() << "!\n";
                    hitAnyAlien = true;

                    if (!aliens[i].checkIfAlive())
                    {
                        cout << "  *** " << aliens[i].getName() << " has been eliminated! ***\n";

                        if (rand() % 100 < 30 && artifactsCollected < artifactsNeeded)
                        {
                            artifactsCollected++;
                            cout << "  *** ARTIFACT FOUND! " << artifactsCollected
                                 << "/" << artifactsNeeded << " ***\n";
                        }

                        if (aliens[i].isBoss())
                        {
                            cout << "  *** BOSS DEFEATED! Major victory! ***\n";
                        }

                        gameGrid[aliens[i].getPositionX()][aliens[i].getPositionY()] = '.';
                        for (int j = 0; j < environmentSize; j++)
                        {
                            if (environments[j].getPositionX() == aliens[i].getPositionX() &&
                                environments[j].getPositionY() == aliens[i].getPositionY())
                            {
                                gameGrid[aliens[i].getPositionX()][aliens[i].getPositionY()] = environments[j].getUniqueIndetifier();
                                break;
                            }
                        }
                    }
                    else
                    {
                        cout << "  " << aliens[i].getName() << " HP: "
                             << aliens[i].getHealth() << "/" << aliens[i].getMaxHealth() << "\n";
                    }
                }
            }

            if (!hitAnyAlien)
            {
                cout << "  No alive aliens to damage!\n";
            }
        }
        else if (effectType == "RestoreHealth")
        {
            cout << "  " << human->getName() << " uses " << human->getPower()->getName() << "!\n";

            int injuredCount = 0;
            for (int i = 0; i < humansSize; i++)
            {
                if (humans[i].checkIfAlive() && &humans[i] != human &&
                    humans[i].getHealth() < humans[i].getMaxHealth())
                {
                    injuredCount++;
                }
            }

            if (injuredCount == 0)
            {
                cout << "  No teammates need healing!\n";
                return;
            }

            Human **injuredHumans = new Human *[injuredCount];
            int index = 0;

            cout << "\nSelect teammate to heal:\n";
            for (int i = 0; i < humansSize; i++)
            {
                if (humans[i].checkIfAlive() && &humans[i] != human &&
                    humans[i].getHealth() < humans[i].getMaxHealth())
                {
                    injuredHumans[index] = &humans[i];
                    cout << index + 1 << ". " << humans[i].getName()
                         << " HP: " << humans[i].getHealth() << "/" << humans[i].getMaxHealth() << "\n";
                    index++;
                }
            }

            cout << "Choice: ";
            int choice;
            cin >> choice;

            if (choice < 1 || choice > injuredCount)
            {
                cout << "  Invalid choice!\n";
                delete[] injuredHumans;
                return;
            }

            human->useSpecialAbility(injuredHumans[choice - 1]);
            delete[] injuredHumans;
        }
        else
        {
            cout << "  " << human->getName() << " uses " << human->getPower()->getName() << "!\n";
            cout << "  Power used successfully!\n";
        }
    }

    void processHumanTurn(int i)
    {
        cout << "\n=== HUMAN TURN ===" << endl;

        if (!humans[i].checkIfAlive())
            return;

        displayGrid(false);
        bool actionCompleted = false;

        while (!actionCompleted)
        {
            cout << "\n--- " << humans[i].getName() << "'s Turn ---" << endl;
            humans[i].displayInfo();

            cout << "\nChoose action:" << endl;
            cout << "1. Move" << endl;
            cout << "2. Attack" << endl;
            cout << "3. Use Special Power" << endl;
            if (humans[i].getType() == "Medic")
            {
                cout << "4. Heal Teammate" << endl;
            }
            cout << "Choice: ";

            int choice;
            cin >> choice;

            if (cin.fail())
            {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input! Please enter a number." << endl;
                continue;
            }

            bool validChoice = true;

            switch (choice)
            {
            case 1:
                humanMove(&humans[i]);
                actionCompleted = true;
                break;
            case 2:
                humanAttack(&humans[i]);
                actionCompleted = true;
                break;
            case 3:
                humanUsePower(&humans[i]);
                actionCompleted = true;
                break;
            case 4:
                if (humans[i].getType() == "Medic")
                {
                    medicHeal(&humans[i]);
                    actionCompleted = true;
                }
                else
                {
                    cout << "Invalid choice! Only Medics can heal teammates." << endl;
                    validChoice = false;
                }
                break;
            default:
                cout << "Invalid choice! Please select from the available options." << endl;
                validChoice = false;
            }

            if (!validChoice)
            {
                cout << "Please try again." << endl;
            }
        }

        if (checkWinCondition() || checkLoseCondition())
        {
            gameOver = true;
            return;
        }
    }

    void moveAlien(Alien *alien)
    {
        int ax = alien->getPositionX();
        int ay = alien->getPositionY();

        Human *nearestHuman = nullptr;
        int minDistance = GRID_SIZE * 2;

        for (int i = 0; i < humansSize; i++)
        {
            if (!humans[i].checkIfAlive())
                continue;
            int dist = calculateDistance(ax, ay, humans[i].getPositionX(), humans[i].getPositionY());
            if (dist < minDistance)
            {
                minDistance = dist;
                nearestHuman = &humans[i];
            }
        }

        if (!nearestHuman)
            return;

        if (minDistance > 1)
        {
            int hx = nearestHuman->getPositionX();
            int hy = nearestHuman->getPositionY();

            int validMovesCount = 0;
            int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

            for (int i = 0; i < 4; i++)
            {
                int newX = ax + directions[i][0];
                int newY = ay + directions[i][1];

                if (isValidPosition(newX, newY) && gameGrid[newX][newY] == '.')
                {
                    int newDist = calculateDistance(newX, newY, hx, hy);
                    if (newDist < minDistance)
                    {
                        validMovesCount++;
                    }
                }
            }

            if (validMovesCount > 0)
            {
                PosPair *bestMoves = new PosPair[validMovesCount];
                int moveIndex = 0;

                for (int i = 0; i < 4; i++)
                {
                    int newX = ax + directions[i][0];
                    int newY = ay + directions[i][1];

                    if (isValidPosition(newX, newY) && gameGrid[newX][newY] == '.')
                    {
                        int newDist = calculateDistance(newX, newY, hx, hy);
                        if (newDist < minDistance)
                        {
                            bestMoves[moveIndex].x = newX;
                            bestMoves[moveIndex].y = newY;
                            bestMoves[moveIndex].env = gameGrid[newX][newY];
                            moveIndex++;
                        }
                    }
                }

                int randomIndex = rand() % validMovesCount;
                PosPair selectedMove = bestMoves[randomIndex];

                gameGrid[ax][ay] = '.';
                for (int i = 0; i < environmentSize; i++)
                {
                    if (environments[i].getPositionX() == ax && environments[i].getPositionY() == ay)
                    {
                        gameGrid[ax][ay] = environments[i].getUniqueIndetifier();
                        break;
                    }
                }

                alien->setPosition(selectedMove.x, selectedMove.y);
                gameGrid[selectedMove.x][selectedMove.y] = 'A';

                cout << "  " << alien->getName() << " moves toward " << nearestHuman->getName() << "\n";

                delete[] bestMoves;
            }
        }
    }

    void processAlienTurn(int i)
    {
        cout << "\n=== ALIEN TURN ===" << endl;

        if (!aliens[i].checkIfAlive())
            return;

        bool attacked = false;
        int ax = aliens[i].getPositionX();
        int ay = aliens[i].getPositionY();

        int directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
        for (int j = 0; j < 4; j++)
        {
            int checkX = ax + directions[j][0];
            int checkY = ay + directions[j][1];

            Human *target = findHumanAt(checkX, checkY);
            if (target && target->checkIfAlive())
            {
                int damage = aliens[i].getAttackPower();
                cout << "  " << aliens[i].getName() << " attacks " << target->getName()
                     << " for " << damage << " damage!\n";

                target->recieveDemage(damage);

                if (!target->checkIfAlive())
                {
                    cout << "  *** " << target->getName() << " has been eliminated! ***\n";
                    gameGrid[checkX][checkY] = '.';
                    for (int k = 0; k < environmentSize; k++)
                    {
                        if (environments[k].getPositionX() == checkX && environments[k].getPositionY() == checkY)
                        {
                            gameGrid[checkX][checkY] = environments[k].getUniqueIndetifier();
                            break;
                        }
                    }

                    if (countAliveHumans() == 0)
                    {
                        cout << "  *** ALL HUMANS ELIMINATED! MISSION FAILED! ***\n";
                        gameOver = true;
                        return;
                    }
                }

                attacked = true;
                break;
            }
        }

        if (!attacked)
        {
            moveAlien(&aliens[i]);
        }

        if (checkWinCondition() || checkLoseCondition())
        {
            gameOver = true;
            return;
        }
    }

    void processPoisonEffects()
    {
        for (int i = 0; i < humansSize; i++)
        {
            if (humans[i].checkIfAlive() && humans[i].getIsPoisoned())
            {
                humans[i].processPoisonDamage();
            }
        }
    }

    void applyEnvironmentEffects()
    {
        cout << "\n=== ENVIRONMENT EFFECTS ===" << endl;

        for (int i = 0; i < humansSize; i++)
        {
            if (!humans[i].checkIfAlive())
                continue;

            for (int j = 0; j < environmentSize; j++)
            {
                humans[i].applyEnvEffects(&environments[j]);
            }

            if (!humans[i].checkIfAlive())
            {
                int x = humans[i].getPositionX();
                int y = humans[i].getPositionY();
                cout << "*** " << humans[i].getName() << " died from environment effects! ***" << endl;
                gameGrid[x][y] = '.';
                for (int j = 0; j < environmentSize; j++)
                {
                    if (environments[j].getPositionX() == x && environments[j].getPositionY() == y)
                    {
                        gameGrid[x][y] = environments[j].getUniqueIndetifier();
                        break;
                    }
                }
            }
        }

        for (int i = 0; i < alienSize; i++)
        {
            if (!aliens[i].checkIfAlive())
                continue;

            for (int j = 0; j < environmentSize; j++)
            {
                aliens[i].applyEnvEffects(&environments[j]);
            }

            if (!aliens[i].checkIfAlive())
            {
                int x = aliens[i].getPositionX();
                int y = aliens[i].getPositionY();
                cout << "*** " << aliens[i].getName() << " died from environment effects! ***" << endl;
                gameGrid[x][y] = '.';
                for (int j = 0; j < environmentSize; j++)
                {
                    if (environments[j].getPositionX() == x && environments[j].getPositionY() == y)
                    {
                        gameGrid[x][y] = environments[j].getUniqueIndetifier();
                        break;
                    }
                }
            }
        }
    }

    void updateGrid()
    {
        for (int i = 0; i < GRID_SIZE; i++)
        {
            for (int j = 0; j < GRID_SIZE; j++)
            {
                if (gameGrid[i][j] == 'H' || gameGrid[i][j] == 'A')
                {
                    gameGrid[i][j] = '.';
                }
            }
        }

        gameGrid[extZoneX][extZoneY] = 'E';

        for (int i = 0; i < environmentSize; i++)
        {
            int x = environments[i].getPositionX();
            int y = environments[i].getPositionY();
            if (gameGrid[x][y] == '.')
            {
                gameGrid[x][y] = environments[i].getUniqueIndetifier();
            }
        }

        for (int i = 0; i < humansSize; i++)
        {
            if (humans[i].checkIfAlive())
            {
                int x = humans[i].getPositionX();
                int y = humans[i].getPositionY();
                gameGrid[x][y] = 'H';
            }
        }

        for (int i = 0; i < alienSize; i++)
        {
            if (aliens[i].checkIfAlive())
            {
                int x = aliens[i].getPositionX();
                int y = aliens[i].getPositionY();
                gameGrid[x][y] = 'A';
            }
        }
    }

    bool checkWinCondition()
    {
        if (countAliveHumans() == 0)
            return false;

        if (isBossDefeated())
        {
            cout << "\n*** VICTORY! Boss alien defeated! ***" << endl;
            return true;
        }

        if (artifactsCollected >= artifactsNeeded)
        {
            cout << "\n*** VICTORY! All artifacts collected! ***" << endl;
            return true;
        }

        bool allAtExtraction = true;
        for (int i = 0; i < humansSize; i++)
        {
            if (humans[i].checkIfAlive() &&
                (humans[i].getPositionX() != extZoneX || humans[i].getPositionY() != extZoneY))
            {
                allAtExtraction = false;
                break;
            }
        }

        if (allAtExtraction)
        {
            cout << "\n*** VICTORY! All humans reached extraction zone! ***" << endl;
            return true;
        }

        return false;
    }

    bool checkLoseCondition()
    {
        if (countAliveHumans() == 0)
        {
            cout << "\n*** DEFEAT! All humans have been eliminated! ***" << endl;
            return true;
        }

        const int MAX_ROUNDS = 50;
        if (currentRound >= MAX_ROUNDS)
        {
            cout << "\n*** DEFEAT! Mission timer expired! ***" << endl;
            return true;
        }

        return false;
    }

public:
    GameManager() : humans(nullptr), humansSize(0), aliens(nullptr), alienSize(0),
                    powers(nullptr), powerSize(0), weapons(nullptr), weaponsSize(0),
                    environments(nullptr), environmentSize(0)
    {
        gameGrid = new char *[GRID_SIZE];
        for (int i = 0; i < GRID_SIZE; i++)
        {
            gameGrid[i] = new char[GRID_SIZE];
        }

        currentRound = 1;
        artifactsCollected = 0;
        artifactsNeeded = 2;
        missionComplete = false;
        gameOver = false;
        extZoneX = GRID_SIZE - 1;
        extZoneY = GRID_SIZE - 1;
    }

    void clearScreen()
    {
        system("clear || cls");
    }

    void waitForInput()
    {
        cout << "\nPress ENTER to continue...";
        cin.ignore();
        cin.get();
    }

    void displayGameResult()
    {
        clearScreen();
        cout << "==============================================" << endl;
        cout << "              MISSION COMPLETE" << endl;
        cout << "==============================================" << endl;
        cout << "Rounds Survived: " << currentRound << endl;
        cout << "Artifacts Collected: " << artifactsCollected << "/" << artifactsNeeded << endl;
        cout << "Humans Survived: " << countAliveHumans() << "/" << humansSize << endl;
        cout << "Aliens Remaining: " << countAliveAliens() << "/" << alienSize << endl;

        if (checkWinCondition())
        {
            cout << "\n*** VICTORY! Mission Accomplished! ***" << endl;
        }
        else
        {
            cout << "\n*** DEFEAT! Mission Failed! ***" << endl;
        }
        cout << "==============================================" << endl;
    }

    void playRound()
    {
        if (gameOver)
            return;

        if (checkWinCondition() || checkLoseCondition())
        {
            gameOver = true;
            displayGameResult();
            return;
        }

        displayRoundInfo();
        displayGrid();

        for (int i = 0; i < 8; i++)
        {
            processHumanTurn(i);
            if (gameOver)
            {
                displayGameResult();
                return;
            }

            processAlienTurn(i);
            if (gameOver)
            {
                displayGameResult();
                return;
            }
        }

        applyEnvironmentEffects();
        processPoisonEffects();
        updateGrid();

        currentRound++;

        if (!gameOver)
        {
            waitForInput();
            playRound();
        }
        else
        {
            displayGameResult();
        }
    }

    void startGame()
    {
        if (loadAllFiles())
        {
            cout << "\n=== INITIALIZING GAME GRID ===" << endl;
            initializeGrid();
            displayWelcome();
            waitForInput();
            playRound();
        }
        else
        {
            cout << "Failed to initialize game!" << endl;
        }
    }

    ~GameManager()
    {
        delete[] humans;
        delete[] aliens;
        delete[] powers;
        delete[] weapons;
        delete[] environments;

        for (int i = 0; i < GRID_SIZE; i++)
        {
            delete[] gameGrid[i];
        }
        delete[] gameGrid;
    }

    bool loadWeapons(const string &filename)
    {
        weaponsSize = countLines(filename);
        if (weaponsSize == 0)
        {
            cout << "ERROR: No weapons found in file!" << endl;
            return false;
        }

        weapons = new Weapon[weaponsSize];
        ifstream file(filename);

        if (!file.is_open())
        {
            cout << "ERROR: Cannot open weapons file!" << endl;
            return false;
        }

        string line;
        int index = 0;
        while (getline(file, line) && index < weaponsSize)
        {
            if (line.empty())
                continue;

            // Parse: ID Name Type BaseDamage Ammo Range SpecialEffect
            int id, damage, ammo, range;
            string name, type, effect;

            int pos = 0;

            // ID
            int nextPos = line.find(' ', pos);
            id = atoi(line.substr(pos, nextPos - pos).c_str());
            pos = nextPos + 1;

            // Name
            nextPos = line.find(' ', pos);
            name = line.substr(pos, nextPos - pos);
            pos = nextPos + 1;

            // Type
            nextPos = line.find(' ', pos);
            type = line.substr(pos, nextPos - pos);
            pos = nextPos + 1;

            // BaseDamage
            nextPos = line.find(' ', pos);
            damage = atoi(line.substr(pos, nextPos - pos).c_str());
            pos = nextPos + 1;

            // Ammo
            nextPos = line.find(' ', pos);
            ammo = atoi(line.substr(pos, nextPos - pos).c_str());
            pos = nextPos + 1;

            // Range
            nextPos = line.find(' ', pos);
            range = atoi(line.substr(pos, nextPos - pos).c_str());
            pos = nextPos + 1;

            // SpecialEffect (rest of line)
            effect = line.substr(pos);

            weapons[index] = Weapon(id, name, type, damage, ammo, range, effect);
            index++;
        }
        file.close();
        cout << "Loaded " << weaponsSize << " weapons" << endl;
        return true;
    }

    bool loadSuperpowers(const string &filename)
    {
        powerSize = countLines(filename);
        if (powerSize == 0)
        {
            cout << "ERROR: No Superpowers found!" << endl;
            return false;
        }

        powers = new Superpower[powerSize];
        ifstream file(filename);

        if (!file.is_open())
        {
            cout << "ERROR: Cannot open Superpowers file!" << endl;
            return false;
        }

        string line;
        int index = 0;
        while (getline(file, line) && index < powerSize)
        {
            if (line.empty())
                continue;

            // Parse: ID Name Effect Amount
            int id, minAmt, maxAmt;
            string name, effect, amountStr;

            int pos = 0;

            // ID
            int nextPos = line.find(' ', pos);
            id = atoi(line.substr(pos, nextPos - pos).c_str());
            pos = nextPos + 1;

            // Name
            nextPos = line.find(' ', pos);
            name = line.substr(pos, nextPos - pos);
            pos = nextPos + 1;

            // Effect
            nextPos = line.find(' ', pos);
            effect = line.substr(pos, nextPos - pos);
            pos = nextPos + 1;

            // Amount (may be range like "20-25")
            amountStr = line.substr(pos);
            parseRange(amountStr, minAmt, maxAmt);

            powers[index] = Superpower(id, name, effect, minAmt, maxAmt);
            index++;
        }
        file.close();
        cout << "Loaded " << powerSize << " Superpowers" << endl;
        return true;
    }

    bool loadHumans(const string &filename)
    {
        humansSize = countLines(filename);
        if (humansSize == 0)
        {
            cout << "ERROR: No humans found!" << endl;
            return false;
        }

        humans = new Human[humansSize];
        ifstream file(filename);

        if (!file.is_open())
        {
            cout << "ERROR: Cannot open humans file!" << endl;
            return false;
        }

        string line;
        int index = 0;
        while (getline(file, line) && index < humansSize)
        {
            if (line.empty())
                continue;

            // Parse: Name Type Health Stamina Shield WeaponID PowerID
            string name, type;
            int health, stamina, shield, weaponID, powerID;

            int pos = 0;

            // Name
            int nextPos = line.find(' ', pos);
            name = line.substr(pos, nextPos - pos);
            pos = nextPos + 1;

            // Type
            nextPos = line.find(' ', pos);
            type = line.substr(pos, nextPos - pos);
            pos = nextPos + 1;

            // Health
            nextPos = line.find(' ', pos);
            health = atoi(line.substr(pos, nextPos - pos).c_str());
            pos = nextPos + 1;

            // Stamina
            nextPos = line.find(' ', pos);
            stamina = atoi(line.substr(pos, nextPos - pos).c_str());
            pos = nextPos + 1;

            // Shield
            nextPos = line.find(' ', pos);
            shield = atoi(line.substr(pos, nextPos - pos).c_str());
            pos = nextPos + 1;

            // WeaponID
            nextPos = line.find(' ', pos);
            weaponID = atoi(line.substr(pos, nextPos - pos).c_str());
            pos = nextPos + 1;

            // PowerID
            powerID = atoi(line.substr(pos).c_str());

            humans[index] = Human(name, type, health, stamina, shield, weaponID, powerID);
            index++;
        }
        file.close();

        // Link weapons and powers to humans
        for (int i = 0; i < humansSize; i++)
        {
            for (int w = 0; w < weaponsSize; w++)
            {
                if (weapons[w].getID() == humans[i].getWeaponIDToLink())
                {
                    humans[i].linkWeapon(&weapons[w]);
                    break;
                }
            }
            for (int p = 0; p < powerSize; p++)
            {
                if (powers[p].getID() == humans[i].getPowerIDToLink())
                {
                    humans[i].linkPower(&powers[p]);
                    break;
                }
            }
        }

        cout << "Loaded " << humansSize << " humans" << endl;
        return true;
    }

    bool loadAliens(const string &filename)
    {
        alienSize = countLines(filename);
        if (alienSize == 0)
        {
            cout << "ERROR: No aliens found!" << endl;
            return false;
        }

        aliens = new Alien[alienSize];
        ifstream file(filename);

        if (!file.is_open())
        {
            cout << "ERROR: Cannot open aliens file!" << endl;
            return false;
        }

        string line;
        int index = 0;
        while (getline(file, line) && index < alienSize)
        {
            if (line.empty())
                continue;

            // Parse: Name Type Health AttackPower Aggression SpecialAbility
            string name, type, ability;
            int health, attack, aggression;

            int pos = 0;

            // Name
            int nextPos = line.find(' ', pos);
            name = line.substr(pos, nextPos - pos);
            pos = nextPos + 1;

            // Type
            nextPos = line.find(' ', pos);
            type = line.substr(pos, nextPos - pos);
            pos = nextPos + 1;

            // Health
            nextPos = line.find(' ', pos);
            health = atoi(line.substr(pos, nextPos - pos).c_str());
            pos = nextPos + 1;

            // AttackPower
            nextPos = line.find(' ', pos);
            attack = atoi(line.substr(pos, nextPos - pos).c_str());
            pos = nextPos + 1;

            // Aggression
            nextPos = line.find(' ', pos);
            aggression = atoi(line.substr(pos, nextPos - pos).c_str());
            pos = nextPos + 1;

            // SpecialAbility
            ability = line.substr(pos);

            aliens[index] = Alien(name, type, health, attack, aggression, ability);
            index++;
        }
        file.close();
        cout << "Loaded " << alienSize << " aliens" << endl;
        return true;
    }

    bool loadEnvironment(const string &filename)
    {
        environmentSize = countLines(filename);
        if (environmentSize == 0)
        {
            cout << "ERROR: No environment zones found!" << endl;
            return false;
        }

        environments = new Environment[environmentSize];
        ifstream file(filename);

        if (!file.is_open())
        {
            cout << "ERROR: Cannot open environment file!" << endl;
            return false;
        }

        string line;
        int index = 0;
        while (getline(file, line) && index < environmentSize)
        {
            if (line.empty())
                continue;

            // Parse: ZoneName Effect Value
            string zoneName, effectStr;
            int value = 0;

            int pos = 0;

            // ZoneName
            int nextPos = line.find(' ', pos);
            zoneName = line.substr(pos, nextPos - pos);
            pos = nextPos + 1;

            // Effect (rest contains effect type and value)
            effectStr = line.substr(pos);

            // Parse effect string (e.g., "Health+10" or "Health-15")
            string effectType;

            // Find + or -
            int plusPos = effectStr.find('+');
            int minusPos = effectStr.find('-');

            if (plusPos != string::npos)
            {
                effectType = effectStr.substr(0, plusPos);
                value = atoi(effectStr.substr(plusPos + 1).c_str());
            }
            else if (minusPos != string::npos)
            {
                effectType = effectStr.substr(0, minusPos);
                value = -atoi(effectStr.substr(minusPos + 1).c_str());
            }
            else
            {
                effectType = effectStr;
            }

            environments[index] = Environment(zoneName, effectType, value);
            index++;
        }
        file.close();
        cout << "Loaded " << environmentSize << " environment zones" << endl;
        return true;
    }

    bool loadAllFiles()
    {
        cout << "\n=== LOADING GAME DATA ===" << endl;

        bool success = true;
        success = success && loadWeapons("Data/weapon.txt");
        success = success && loadSuperpowers("Data/superpowers.txt");
        success = success && loadHumans("Data/human.txt");
        success = success && loadAliens("Data/alien.txt");
        success = success && loadEnvironment("Data/enviroment.txt");

        if (success)
        {
            cout << "All files loaded successfully!" << endl;
        }
        else
        {
            cout << "Failed to load some files!" << endl;
        }

        return success;
    }
};