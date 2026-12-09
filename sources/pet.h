#pragma once

#include <iostream>
#include <string>
using namespace std;

// 캐릭터 유형
enum class PetType {
    COZY = 1,
    CURIOUS,
    ACTIVE
};

// 최종 진화 유형
enum class EvolutionType {
    HAPPY,
    HEALTHY,
    ACTIVE,
    RELAXED
};

// 펫의 기본 상태
struct PetStatus {
    int hunger;       // 배고픔
    int fatigue;      // 피로도
    int mood;         // 기분
    int health;       // 건강
    int cleanliness;  // 청결도
    int intimacy;     // 친밀도
};

// 돌봄 행동 기록
struct CareRecord {
    int food = 0;
    int play = 0;
    int wash = 0;
    int sleep = 0;
    int talk = 0;
};

// 전체 기간의 평균 상태
struct AverageStatus {
    double hunger, fatigue, mood, health, cleanliness, intimacy;
};

class Pet {
    friend class Care;
    friend class Event;
    friend class Display;

private:
    string name;
    PetType type;
    PetStatus status;
    int raisingDays; // 키운 일수
    int recordedDays = 0; // 마무리한 날짜 수
    int growthStage = 0; // 0 : 초기, 1: 중반, 2: 최종
    long long statusSum[6] = {};

    CareRecord dailyRecord; // 하루 돌봄 기록
    CareRecord totalRecord; // 전체 누적 돌봄 기록

public:
    Pet(string name, PetType type, int raisingDays);

    void setInitialStatus();

    void nextDay();
    void resetDailyRecord();
    int getRaisingDays();
    void recordDailyStatus();
    AverageStatus getAverageStatus() const;
    bool updateGrowth();
    EvolutionType determineEvolutionType() const;
};

