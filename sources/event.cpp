#include "event.h"
#include <cstdlib>
#include <iostream>
using namespace std;

// 랜덤 이벤트 발생
void Event::randomEvent(Pet& pet)
{
    // 50% 확률로 이벤트 발생
    int probability = rand() % 100;

    if (probability >= 50)
    {
        cout << "\n오늘은 특별한 일이 없었어요." << endl;
        return;
    }

    // 5가지 이벤트 중 하나 선택
    int event = rand() % 5;

    // 상태 변화 전 값 저장
    int beforeMood = pet.status.mood;
    int beforeHealth = pet.status.health;
    int beforeIntimacy = pet.status.intimacy;

    cout << "\n======================================" << endl;
    cout << "             랜덤 이벤트!" << endl;
    cout << "======================================" << endl;

    switch (event)
    {
    case 0:
        // 선물 발견
        cout << endl;
        cout << pet.name << "가 선물을 발견했습니다!" << endl;

        // 표정 추가
        cout << "\"우와! 선물이다!\"" << endl;

        pet.status.mood += 15;
        break;

    case 1:
        // 감기 걸림
        cout << "\n"
             << pet.name << "가 감기에 걸렸습니다..." << endl;

        // 표정 추가
        cout << "\"몸이 조금 아파요...\"" << endl;

        pet.status.health -= 15;
        break;

    case 2:
        // 특별한 놀이
        cout << "\n"
             << pet.name << "가 새로운 장난감을 발견했습니다!" << endl;

        // 표정 추가
        cout << "\"같이 놀아요!\"" << endl;

        pet.status.mood += 10;
        pet.status.intimacy += 10;
        break;

    case 3:
        // 외로움
        cout << "\n"
             << pet.name << "가 외로움을 느끼고 있습니다..." << endl;
        cout << "\"조금 심심해요...\"" << endl;

        pet.status.mood -= 10;
        break;

    case 4:
        // 행운의 날
        cout << "\n"
             << pet.name << "에게 좋은 일이 생겼습니다!" << endl;
        cout << "\"오늘은 정말 행복한 날이에요!\"" << endl;

        pet.status.health += 5;
        pet.status.mood += 10;
        break;
    }

    // 상태값 범위 제한
    if (pet.status.mood > 100)
        pet.status.mood = 100;
    if (pet.status.mood < 0)
        pet.status.mood = 0;

    if (pet.status.health > 100)
        pet.status.health = 100;
    if (pet.status.health < 0)
        pet.status.health = 0;

    if (pet.status.intimacy > 100)
        pet.status.intimacy = 100;

    // 상태 변화 출력
    cout << "\n[ 상태 변화 ]" << endl;

    if (beforeMood != pet.status.mood)
    {
        cout << "기분   : " << beforeMood
             << " -> " << pet.status.mood << endl;
    }

    if (beforeHealth != pet.status.health)
    {
        cout << "건강   : " << beforeHealth
             << " -> " << pet.status.health << endl;
    }

    if (beforeIntimacy != pet.status.intimacy)
    {
        cout << "친밀도 : " << beforeIntimacy
             << " -> " << pet.status.intimacy << endl;
    }

    cout << endl;
}
