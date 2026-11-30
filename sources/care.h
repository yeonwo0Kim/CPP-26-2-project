#pragma once

#include "pet.h"

class Care {
public:
    void giveFood(Pet& pet);
    void playWithPet(Pet& pet);
    void washPet(Pet& pet);
    void sleepPet(Pet& pet);
    void talkWithPet(Pet& pet);
};