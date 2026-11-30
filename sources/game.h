#pragma once

#include "pet.h"
#include "care.h"
#include "event.h"

class Game {
private:
    Care care;
    Event event;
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
