#pragma once
#include "pet.h"
#include "display.h"

class Care {
private:
    Display display;

public:
    void giveFood(Pet& pet);
    void playWithPet(Pet& pet);
    void washPet(Pet& pet);
    void sleepPet(Pet& pet);
    void talkWithPet(Pet& pet);
};