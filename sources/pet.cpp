#include "pet.h"
#include "input.h"
#include <iostream>
#include <cstdlib>
using namespace std;

// 생성자
Pet::Pet(string name, PetType type, int raisingDays)
{
    this->name = name;
    this->type = type;
    this->raisingDays = raisingDays;

    setInitialStatus();
}

// 초기 상태 설정
void Pet::setInitialStatus()
{
    switch (type)
    {
    case PetType::COZY:
        status = {30, 20, 70, 80, 70, 50};
        break;
    case PetType::CURIOUS:
        status = {40, 20, 60, 80, 70, 50};
        break;
    case PetType::ACTIVE:
        status = {35, 30, 75, 85, 65, 50};
        break;
    }
}

// 하루 경과에 따른 상태 변화
void Pet::nextDay()
{
    cout << "\n[ 하루 경과에 따른 상태 변화 ]" << endl;

    // 상태 변화
    status.hunger += 20;
    status.fatigue += 10;
    status.mood -= 5;
    status.cleanliness -= 10;

    // 배고픔이 심하거나 청결도가 낮으면 건강 감소
    if (status.hunger >= 80 || status.cleanliness <= 20)
    {
        status.health -= 10;
    }

    // 상태 범위 제한
    if (status.hunger > 100)
        status.hunger = 100;

    if (status.fatigue > 100)
        status.fatigue = 100;

    if (status.mood < 0)
        status.mood = 0;

    if (status.cleanliness < 0)
        status.cleanliness = 0;

    if (status.health < 0)
        status.health = 0;

    cout << "배고픔이 증가했습니다." << endl;
    cout << "피로도가 증가했습니다." << endl;
    cout << "기분이 감소했습니다." << endl;
    cout << "청결도가 감소했습니다." << endl;

    if (status.hunger >= 80 || status.cleanliness <= 20)
    {
        cout << "건강 관리가 필요합니다!" << endl;
    }
}

// 하루 돌봄 기룩 초기화
void Pet::resetDailyRecord()
{
    dailyRecord = CareRecord();
}

// 육성 기간 반환
int Pet::getRaisingDays()
{
    return raisingDays;
}