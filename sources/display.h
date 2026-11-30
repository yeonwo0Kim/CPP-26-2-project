#pragma once
#include "pet.h"

class Display {
public:
    void showMainMenu();
    void showType(const Pet& pet);
    void showBar(string title, int value);
    void showPet(const Pet& pet);
    void showInfo(const Pet& pet);
    void showNeeds(const Pet& pet);
    void showGameScreen(const Pet& pet, int day);
    void showStatus(const Pet& pet);
    void showDailyResult(const Pet& pet, int day);
};