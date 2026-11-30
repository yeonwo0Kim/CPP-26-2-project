#include "care.h"
#include "display.h"
#include "input.h"
#include <iostream>
using namespace std;

// 먹이주기 기능
void Care::giveFood(Pet& pet)
{
    int choice;

    cout << "\n======================================" << endl;
    cout << "              먹이 주기";
    cout << "\n======================================" << endl;

    cout << "\n어떤 먹이를 줄까요?\n"
         << endl;
    cout << "1. 먹이주기" << endl;
    cout << "2. 돌아가기" << endl;
    cout << "\n선택 : ";
    choice = inputNumber();

    // 올바른 메뉴 번호가 입력될 때까지 반복
    while (choice < 1 || choice > 2)
    {
        cout << "잘못된 선택입니다. 1~2 사이의 숫자를 입력해주세요." << endl;
        cout << "\n선택 : ";
        choice = inputNumber();
    }

    // 돌아가기
    if (choice == 2)
    {
        cout << "\n먹이 주기를 취소했습니다." << endl;
        return;
    }

    int beforeHunger = pet.status.hunger;
    int beforeMood = pet.status.mood;

    // 배고픔 감소
    pet.status.hunger -= 25;

    if (pet.status.hunger < 0)
        pet.status.hunger = 0;

    // 기분 증가
    pet.status.mood += 10;

    if (pet.status.mood > 100)
        pet.status.mood = 100;

    cout << "\n"
         << pet.name << "가 맛있게 밥을 먹었습니다!" << endl;
    cout << endl;
    display.showPet(pet);
    cout << "                 \"잘 먹었어요!\"" << endl;

    cout << "\n"
         << endl;
    cout << "[ 상태 변화 ]" << endl;
    cout << "배고픔 : " << beforeHunger << " -> " << pet.status.hunger << endl;
    cout << "기분   : " << beforeMood << " -> " << pet.status.mood << endl;
    cout << endl;

    // 먹이 주기 횟수 증가
    pet.dailyRecord.food++;
    pet.totalRecord.food++;
}

// 놀아주기 기능
void Care::playWithPet(Pet& pet)
{
    int choice;

    cout << "\n======================================" << endl;
    cout << "                놀아주기" << endl;
    cout << "======================================" << endl;

    // 피로도가 너무 높으면 놀 수 없음
    if (pet.status.fatigue >= 80)
    {
        cout << "\n"
             << pet.name << "가 너무 피곤해서 놀 수 없어요..." << endl;
        cout << "먼저 쉬게 해주세요!" << endl;
        return;
    }

    cout << "\n어떤 놀이를 할까요?\n"
         << endl;
    cout << "1. 공놀이" << endl;
    cout << "2. 숨바꼭질" << endl;
    cout << "3. 장난감 놀이" << endl;
    cout << "4. 돌아가기" << endl;

    cout << "\n선택 : ";
    choice = inputNumber();

    // 올바른 메뉴 번호가 입력될 때까지 반복
    while (choice < 1 || choice > 4)
    {
        cout << "잘못된 선택입니다. 1~4 사이의 숫자를 입력해주세요." << endl;
        cout << "\n선택 : ";
        choice = inputNumber();
    }

    if (choice == 4)
    {
        cout << "\n놀아주기를 취소했습니다." << endl;
        return;
    }

    // 상태 변화 전 값 저장
    int beforeMood = pet.status.mood;
    int beforeIntimacy = pet.status.intimacy;
    int beforeFatigue = pet.status.fatigue;

    // 놀이 종류에 따른 상태 변화
    switch (choice)
    {
    case 1: // 공놀이
        pet.status.mood += 20;
        pet.status.intimacy += 10;
        pet.status.fatigue += 15;

        cout << "\n"
             << pet.name << "에게 공을 던졌습니다!" << endl;

        cout << "\n     ( o.o )              O" << endl;

        cout << "\n"
             << pet.name << "가 공을 향해 달려갑니다..." << endl;

        cout << "\n                  ( ^.^ ) O" << endl;

        cout << "\n\"" << "공을 잡았어요! " << "\"" << endl;
        break;

    case 2: // 숨바꼭질
        pet.status.mood += 15;
        pet.status.intimacy += 8;
        pet.status.fatigue += 10;

        cout << "\n"
             << pet.name << "가 어딘가에 숨었습니다..." << endl;

        cout << "\n     | 문 |  ..." << endl;

        cout << "\n어디에 숨었을까요?" << endl;
        cout << "문 뒤를 살펴봅니다..." << endl;

        cout << "\n     | 문 | ( O.O ) !" << endl;

        cout << "\n\"" << "앗! 들켰다!" << "\"" << endl;
        break;

    case 3: // 장난감 놀이
        pet.status.mood += 15;
        pet.status.intimacy += 7;
        pet.status.fatigue += 5;

        cout << "\n"
             << pet.name << "에게 장난감을 건네주었습니다!" << endl;

        cout << "\n     ( o.o )  [★ ]" << endl;

        cout << "\n"
             << pet.name << "가 장난감을 가지고 놉니다." << endl;

        cout << "\n     ( ^.^ ) ~ [★ ]" << endl;

        cout << "\n\"" << "우와! 내가 좋아하는 장난감이에요!" << "\"" << endl;
        break;
    }

    // 능력치는 최대 100까지만 증가
    if (pet.status.mood > 100)
        pet.status.mood = 100;
    if (pet.status.intimacy > 100)
        pet.status.intimacy = 100;
    if (pet.status.fatigue > 100)
        pet.status.fatigue = 100;

    // 기존 공통 반응 삭제
    display.showPet(pet);
    cout << "                 \"정말 재미있어요!\"" << endl;

    cout << "\n[ 상태 변화 ]" << endl;
    cout << "기분   : " << beforeMood << " -> " << pet.status.mood << endl;
    cout << "친밀도 : " << beforeIntimacy << " -> " << pet.status.intimacy << endl;
    cout << "피로도 : " << beforeFatigue << " -> " << pet.status.fatigue << endl;
    cout << endl;

    // 놀아주기 횟수 추가
    pet.dailyRecord.play++;
    pet.totalRecord.play++;
}

// 씻기기 기능
void Care::washPet(Pet& pet)
{
    int choice;

    cout << "\n======================================" << endl;
    cout << "                씻기기" << endl;
    cout << "======================================" << endl;

    cout << "\n무엇을 할까요?\n"
         << endl;
    cout << "1. 씻기기" << endl;
    cout << "2. 돌아가기" << endl;

    cout << "\n선택 : ";
    choice = inputNumber();

    // 올바른 메뉴 번호가 입력될 때까지 반복
    while (choice < 1 || choice > 2)
    {
        cout << "잘못된 선택입니다. 1~2 사이의 숫자를 입력해주세요." << endl;
        cout << "\n선택 : ";
        choice = inputNumber();
    }

    // 돌아가기
    if (choice == 2)
    {
        cout << "\n씻기기를 취소했습니다." << endl;
        return;
    }

    // 청결도가 높으면 씻기지 않음
    if (pet.status.cleanliness >= 90)
    {
        cout << "\n"
             << pet.name << "는 이미 깨끗해요!" << endl;
        cout << "지금은 씻지 않아도 될 것 같아요." << endl;
        return;
    }

    // 상태 변화 전 값 저장
    int beforeCleanliness = pet.status.cleanliness;
    int beforeMood = pet.status.mood;
    int beforeIntimacy = pet.status.intimacy;

    // 씻기기에 따른 상태 변화
    pet.status.cleanliness += 30;
    pet.status.mood += 10;
    pet.status.intimacy += 5;

    // 능력치는 최대 100까지만 증가
    if (pet.status.cleanliness > 100)
        pet.status.cleanliness = 100;
    if (pet.status.mood > 100)
        pet.status.mood = 100;
    if (pet.status.intimacy > 100)
        pet.status.intimacy = 100;

    cout << "\n"
         << pet.name << "를 깨끗하게 씻겨주었습니다!" << endl;

    display.showPet(pet);
    cout << "                 \"상쾌해요!\"" << endl;

    cout << "\n[ 상태 변화 ]" << endl;
    cout << "청결도 : " << beforeCleanliness << " -> " << pet.status.cleanliness << endl;
    cout << "기분   : " << beforeMood << " -> " << pet.status.mood << endl;
    cout << "친밀도 : " << beforeIntimacy << " -> " << pet.status.intimacy << endl;
    cout << endl;

    // 씻기기 횟수 증가
    pet.dailyRecord.wash++;
    pet.totalRecord.wash++;
}

// 재우기 기능
void Care::sleepPet(Pet& pet)
{
    int choice;

    cout << "\n======================================" << endl;
    cout << "                재우기" << endl;
    cout << "======================================" << endl;

    cout << "\n무엇을 할까요?\n"
         << endl;
    cout << "1. 재우기" << endl;
    cout << "2. 돌아가기" << endl;

    cout << "\n선택 : ";
    choice = inputNumber();

    // 올바른 메뉴 번호가 입력될 때까지 반복
    while (choice < 1 || choice > 2)
    {
        cout << "잘못된 선택입니다. 1~2 사이의 숫자를 입력해주세요." << endl;
        cout << "\n선택 : ";
        choice = inputNumber();
    }

    // 돌아가기
    if (choice == 2)
    {
        cout << "\n재우기를 취소했습니다." << endl;
        return;
    }

    // 피로도가 낮으면 재우지 않음
    if (pet.status.fatigue <= 30)
    {
        cout << "\n"
             << pet.name << "는 피곤하지 않아요!" << endl;
        cout << "지금은 자지 않아도 될 것 같아요." << endl;
        return;
    }

    // 상태 변화 전 값 저장
    int beforeFatigue = pet.status.fatigue;
    int beforeHealth = pet.status.health;
    int beforeHunger = pet.status.hunger;

    cout << "\n"
         << pet.name << "가 잠자리에 들었습니다..." << endl;

    display.showPet(pet);
    cout << "                 \"잘 자요... Zzz\"" << endl;

    // 잠을 자면서 상태 변화
    pet.status.fatigue -= 40;
    pet.status.health += 5;
    pet.status.hunger += 10;

    // 상태 범위 제한
    if (pet.status.fatigue < 0)
        pet.status.fatigue = 0;
    if (pet.status.health > 100)
        pet.status.health = 100;
    if (pet.status.hunger > 100)
        pet.status.hunger = 100;

    cout << "\n"
         << pet.name << "가 푹 자고 일어났습니다!" << endl;

    display.showPet(pet);
    cout << "                 \"잘 잤어요!\"" << endl;

    cout << "\n[ 상태 변화 ]" << endl;
    cout << "피로도 : " << beforeFatigue << " -> " << pet.status.fatigue << endl;
    cout << "건강   : " << beforeHealth << " -> " << pet.status.health << endl;
    cout << "배고픔 : " << beforeHunger << " -> " << pet.status.hunger << endl;

    cout << endl;

    // 재우기 횟수 증가
    pet.dailyRecord.sleep++;
    pet.totalRecord.sleep++;
}

// 대화하기 기능
void Care::talkWithPet(Pet& pet)
{
    int choice;

    cout << "\n======================================" << endl;
    cout << "                대화하기" << endl;
    cout << "======================================" << endl;

    cout << "\n"
         << pet.name << "와 어떤 이야기를 나눌까요?\n"
         << endl;
    cout << "1. 칭찬하기" << endl;
    cout << "2. 일상 이야기하기" << endl;
    cout << "3. 애정 표현하기" << endl;
    cout << "4. 돌아가기" << endl;

    cout << "\n선택 : ";
    choice = inputNumber();

    // 올바른 메뉴 번호가 입력될 때까지 반복
    while (choice < 1 || choice > 4)
    {
        cout << "잘못된 선택입니다. 1~4 사이의 숫자를 입력해주세요." << endl;
        cout << "\n선택 : ";
        choice = inputNumber();
    }

    if (choice == 4)
    {
        cout << "\n대화를 종료했습니다." << endl;
        return;
    }

    // 상태 변화 전 값 저장
    int beforeMood = pet.status.mood;
    int beforeIntimacy = pet.status.intimacy;

    // 대화 주제에 따른 반응
    switch (choice)
    {
    case 1:
        cout << "\n"
             << pet.name << "를 칭찬해 주었습니다!" << endl;
        cout << "\"정말요? 기분이 좋아요!\"" << endl;
        pet.status.mood += 10;
        pet.status.intimacy += 10;
        break;

    case 2:
        cout << "\n"
             << pet.name << "에게 오늘 있었던 일을 이야기했습니다!" << endl;
        cout << "\"우와! 정말 재미있는 이야기네요!\"" << endl;
        pet.status.mood += 10;
        pet.status.intimacy += 15;
        break;

    case 3:
        cout << "\n"
             << pet.name << "에게 애정을 표현했습니다!" << endl;
        cout << "\"저도 정말 좋아해요!\"" << endl;
        pet.status.mood += 15;
        pet.status.intimacy += 20;
        break;
    }

    // 능력치는 최대 100까지만 증가
    if (pet.status.mood > 100)
        pet.status.mood = 100;
    if (pet.status.intimacy > 100)
        pet.status.intimacy = 100;

    display.showPet(pet);

    cout << "\n[ 상태 변화 ]" << endl;
    cout << "기분   : " << beforeMood << " -> " << pet.status.mood << endl;
    cout << "친밀도 : " << beforeIntimacy << " -> " << pet.status.intimacy << endl;

    cout << endl;

    // 대화하기 횟수 증가
    pet.dailyRecord.talk++;
    pet.totalRecord.talk++;
}