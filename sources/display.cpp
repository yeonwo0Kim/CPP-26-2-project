#include "display.h"
#include <iostream>
using namespace std;

// 펫 유형에 따른 이름 출력
void Display::showType(const Pet& pet)
{
    switch (pet.type)
    {
    case PetType::COZY:
        cout << "포근이" << endl;
        break;
    case PetType::CURIOUS:
        cout << "호기심이" << endl;
        break;
    case PetType::ACTIVE:
        cout << "활발이" << endl;
        break;
    }
}

// 상태 막대 출력 함수
void Display::showBar(string title, int value)
{
    cout << title << " : ";

    int filled = value / 5; // 0~100을 20칸으로 나누기

    for (int i = 0; i < 20; i++)
    {
        if (i < filled)
        {
            cout << "■";
        }
        else
        {
            cout << "□";
        }
    }

    cout << " " << value << "/100" << endl;
}

// 펫 그림 출력
void Display::showPet(const Pet& pet)
{
    cout << endl;

    switch (pet.type)
    {
    case PetType::COZY:
        cout << "                  ( o.o )\n";
        break;
    case PetType::CURIOUS:
        cout << "                  ( O.O )\n";
        break;

    case PetType::ACTIVE:
        cout << "                   ( ^.^ )\n";
        break;
    }
    cout << endl;
}

// 펫 탄생 화면
void Display::showInfo(const Pet& pet)
{
    cout << "\n======================================" << endl;
    cout << "                 탄생!";
    cout << "\n======================================" << endl;

    showPet(pet);

    cout << "                     " << pet.name << endl;
    cout << "            \"안녕! 앞으로 잘 부탁해!\"" << endl;
    cout << "\n"
         << pet.name << "가 태어났습니다!" << endl;

    cout << "\n[ 펫 정보 ]" << endl;
    cout << "이름       : " << pet.name << endl;
    cout << "유형       : ";

    showType(pet);
    cout << endl;
    cout << "육성 기간  : " << pet.raisingDays << "일" << endl;

    cout << "\n [ 초기 상태 ]" << endl;

    cout << "배고픔 : " << pet.status.hunger << endl;
    cout << "피로도 : " << pet.status.fatigue << endl;
    cout << "기분   : " << pet.status.mood << endl;
    cout << "건강   : " << pet.status.health << endl;
    cout << "청결도 : " << pet.status.cleanliness << endl;
    cout << "친밀도 : " << pet.status.intimacy << endl;

    cout << endl;
}

// 펫의 현재 요구 출력
void Display::showNeeds(const Pet& pet)
{
    cout << "\n"
         << endl;
    cout << "[ 현재 요구 ]" << endl;

    bool hasNeed = false;

    if (pet.status.hunger >= 70)
    {
        cout << "! 배가 고파요." << endl;
        hasNeed = true;
    }

    if (pet.status.fatigue >= 70)
    {
        cout << "! 졸려요..." << endl;
        hasNeed = true;
    }

    if (pet.status.mood <= 30)
    {
        cout << "! 심심해요..." << endl;
        hasNeed = true;
    }

    if (pet.status.health <= 40)
    {
        cout << "! 몸이 좋지 않아요..." << endl;
        hasNeed = true;
    }

    if (pet.status.cleanliness <= 40)
    {
        cout << "! 씻고 싶어요." << endl;
        hasNeed = true;
    }

    if (pet.status.intimacy >= 80)
    {
        cout << "! 같이 있어서 좋아요!" << endl;
        hasNeed = true;
    }

    if (!hasNeed)
    {
        cout << "지금은 특별히 필요한 것이 없어요!" << endl;
    }
}

//  날짜 별 화면 출력
void Display::showGameScreen(const Pet& pet, int day)
{
    cout << "\n======================================" << endl;
    cout << "              DAY " << day;
    cout << "\n======================================" << endl;

    showPet(pet);
    cout << "                     " << pet.name << endl;

    cout << "\n"
         << endl;
    cout << "[ 펫 상태 ]" << endl;

    showBar("배고픔", pet.status.hunger);
    showBar("피로도", pet.status.fatigue);
    showBar("기분  ", pet.status.mood);
    showBar("건강  ", pet.status.health);
    showBar("청결도", pet.status.cleanliness);
    showBar("친밀도", pet.status.intimacy);

    showNeeds(pet);

    cout << "\n"
         << endl;
    cout << "무엇을 해줄까요?" << endl;
    cout << endl;
    cout << "1. 먹이 주기" << endl;
    cout << "2. 놀아주기" << endl;
    cout << "3. 씻기기" << endl;
    cout << "4. 재우기" << endl;
    cout << "5. 대화하기" << endl;
    cout << "6. 상태 확인" << endl;
    cout << "7. 하루 마무리" << endl;
    cout << "8. 새로운 펫 만들기" << endl;
    cout << "9. 게임 종료" << endl;
    cout << "\n"
         << endl;
}

// 펫 상태 확인
void Display::showStatus(const Pet& pet)
{
    cout << "\n======================================" << endl;
    cout << "              상태 확인";
    cout << "\n======================================" << endl;

    showPet(pet);
    cout << "                     " << pet.name << endl;

    cout << "\n[ 현재 상태 ]" << endl;

    showBar("배고픔", pet.status.hunger);
    showBar("피로도", pet.status.fatigue);
    showBar("기분  ", pet.status.mood);
    showBar("건강  ", pet.status.health);
    showBar("청결도", pet.status.cleanliness);
    showBar("친밀도", pet.status.intimacy);

    showNeeds(pet);

    cout << "\n"
         << endl;
}

// 하루 마무리 화면
void Display::showDailyResult(const Pet& pet, int day)
{
    cout << "\n======================================" << endl;
    cout << "           DAY " << day << " 결과" << endl;
    cout << "======================================" << endl;

    cout << "\n오늘 " << pet.name << "와 함께한 하루!" << endl;

    cout << "\n[ 오늘의 돌봄 기록 ]" << endl;
    cout << "먹이 주기 : " << pet.dailyRecord.food << "회" << endl;
    cout << "놀아주기  : " << pet.dailyRecord.play << "회" << endl;
    cout << "씻기기    : " << pet.dailyRecord.wash << "회" << endl;
    cout << "재우기    : " << pet.dailyRecord.sleep << "회" << endl;
    cout << "대화하기  : " << pet.dailyRecord.talk << "회" << endl;

    cout << "\n[ 현재 상태 ]" << endl;
    cout << "배고픔 : " << pet.status.hunger << endl;
    cout << "피로도 : " << pet.status.fatigue << endl;
    cout << "기분   : " << pet.status.mood << endl;
    cout << "건강   : " << pet.status.health << endl;
    cout << "청결도 : " << pet.status.cleanliness << endl;
    cout << "친밀도 : " << pet.status.intimacy << endl;

    cout << "\n======================================" << endl;
}

// 메인 메뉴 출력
void Display::showMainMenu()
{
    cout << "\n======================================" << endl;
    cout << "             MY LITTLE PET" << endl;
    cout << "=======================================" << endl;

    cout << "\n          나만의 펫을 키워보세요!" << endl;
    cout << "\n                  (｡･ω･｡)" << endl;
    cout << "\n"
         << endl;

    cout << "1. 새 게임 시작" << endl;
    cout << "2. 종료" << endl;
}