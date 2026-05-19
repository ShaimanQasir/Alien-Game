#include "GameManager.hpp"
#include <ctime>

int main() {
    srand(time(0));
    GameManager game;
    game.startGame();
    return 0;
}