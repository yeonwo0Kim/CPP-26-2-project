#pragma once

#include "pet.h"
#include "care.h"

class Game {
private:
    Care care;
    int day;  
    
public:
    Game();
    void start();
    void showMainMenu();
    void startNewGame();
    bool playGame(Pet& pet);

    bool endDay(Pet& pet);

    bool restartGame();
    bool exitGame();
};
