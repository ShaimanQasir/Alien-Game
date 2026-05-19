# 🛸 Human vs Alien: Planet Xerox-9
> A tactical, grid-based, command-line turn-based survival strategy RPG built in C++.

Welcome to **Human vs Alien on Planet Xerox-9**! As the Commander of the Human Expeditionary Force, you must navigate a hostile, dynamically loaded alien environment, collect precious artifacts, combat alien forces, and safely reach the extraction zone before the rounds run out.

---

## 🎮 Game Objectives

To secure victory, your team must successfully achieve all of the following:
*   **🎯 Retrieve Artifacts**: Collect a minimum of `2` rare artifacts, drop-chance based on defeated alien forces.
*   **⚔️ Neutralize Hostiles**: Defeat the alien swarm, including high-HP alien boss threats.
*   **🏃 Escape to Safety**: Reach the designated Extraction Zone marked with **`E`** on the grid.
*   **⏰ Survive the Timer**: Accomplish all tasks and extract in less than `20 rounds`.

---

## 🚀 Key Features

*   **Dynamic Data Engine**: All game entities are dynamically configured and loaded at startup from raw database text files (`weapon.txt`, `superpowers.txt`, `human.txt`, `alien.txt`, and `enviroment.txt`), enabling zero-code gameplay balance tuning.
*   **Rich Tactical Combat**: Grid-based positioning where movement ranges, weapon ranges, and area-of-effect calculations dictate the flow of turn-based battle.
*   **Character Archetypes**: Features specialized character classes such as **Medics** (who can execute custom teammate healing abilities) and **Soldiers** equipped with distinct weaponry and active superpowers.
*   **Environmental Hazard Engine**: Hostile environment zones (e.g., toxic atmospheric sectors) with random trigger probabilities (25% chance per turn) affecting shields and health, alongside poison damage-over-time status effects.
*   **Recursive Game Mechanics**: Uses a clean, stack-oriented recursive game loop (`playRound()`) for state transitions and round simulation rather than a typical monolithic while loop.
*   **Stunning CLI Visualizer**: Clear grid display system with custom borders and descriptive round summaries keeping you constantly updated on team status.

---

## 🛠️ Tech Stack & OOP Design Architecture

This project was built to demonstrate robust **Object-Oriented Programming (OOP)** paradigms in modern C++:

*   **Inheritance & Polymorphism**: A unified base class hierarchy for characters (`Human` and `Alien`), dynamically linked properties (`Weapon`, `Superpower`), and unique specialized behaviors overridden in derived classes.
*   **Encapsulation**: Clean separation of state variables, grid data structures, and game configuration elements inside safe class interfaces.
*   **Dynamic Memory Management**: Utilizes pointer vectors (`vector<Human*>`, `vector<Alien*>`, etc.) initialized at run-time and properly disposed of via explicit custom class destructors.
*   **Robust File I/O Parsing**: Robust standard template library stringstream parsing of data tables with custom file-existence handling and comments recognition.

---

## 👾 CLI Legend & Grid System

The game simulates an `8x8 grid` environment:

```txt
    0   1   2   3   4   5   6   7   
  +---+---+---+---+---+---+---+---+
0 | H | . | . | . | . | . | . | . |
  +---+---+---+---+---+---+---+---+
1 | . | . | . | . | . | A | . | . |
  +---+---+---+---+---+---+---+---+
...
7 | . | . | . | . | . | . | . | E |
  +---+---+---+---+---+---+---+---+

Legend:
  H = Human Squad Member
  A = Alien Force Hostile
  E = Extraction Zone Point
  . = Unexplored/Empty Sector
```

---

## ⚙️ Configuration File Structure

The project relies on external data blocks to establish parameters. Make sure these files reside in the same folder as the binary:

### `human.txt`
```txt
Name       Class/Type  Health  Stamina  Shield  WeaponID  PowerID
John       Soldier     100     50       50      1         1
Sarah      Medic       80      40       30      2         2
```

### `alien.txt`
```txt
Name       Class/Type  Health  Attack   Aggression  Ability
Zergling   Swarmer     50      12       80          Leap
Overlord   Boss        200     25       95          ShieldRegen
```

---

## 📥 How to Compile and Run

Ensure you have a C++ compiler supporting at least **C++17** standard guidelines installed.

### Using GCC / G++ (Linux/Mac/MinGW)
```bash
# Clone the workspace and navigate inside
cd ConsoleBasedAlienGame

# Compile all source files into an executable
g++ -std=c++17 main.cpp GameManager.cpp Human.cpp Alien.cpp Superpower.cpp Weapon.cpp Environment.cpp -o xerox9_game

# Run the game
./xerox9_game
```

### Using MSVC (Windows Command Prompt)
```cmd
cl /EHsc main.cpp GameManager.cpp Human.cpp Alien.cpp Superpower.cpp Weapon.cpp Environment.cpp /Fe:xerox9_game.exe
xerox9_game.exe
```
