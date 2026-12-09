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

// 하루 마무리가 확정된 시점의 상태 누적
void Pet::recordDailyStatus() {

    if (recordedDays >= raisingDays) {
        return;
    }

    statusSum[0] += status.hunger;
    statusSum[1] += status.fatigue;
    statusSum[2] += status.mood;
    statusSum[3] += status.health;
    statusSum[4] += status.cleanliness;
    statusSum[5] += status.intimacy;
    recordedDays++;
}

// 육성 기간의 평균 상태 반환
AverageStatus Pet::getAverageStatus() const
{
    if (recordedDays == 0)
        return {};

    double days = recordedDays;
    return {statusSum[0] / days, statusSum[1] / days,
            statusSum[2] / days, statusSum[3] / days,
            statusSum[4] / days, statusSum[5] / days};
}

// 육성 기간에 따른 외형 성장
bool Pet::updateGrowth()
{
    int before = growthStage;
    double progress = static_cast<double>(recordedDays) / raisingDays;

    if (progress >= 2.0 / 3.0)
        growthStage = 2;
    else if (progress >= 1.0 / 3.0)
        growthStage = 1;
    else
        growthStage = 0;

    return before != growthStage;
}

// 평균 상태와 누적 돌봄 기록에 따른 최종 진화
EvolutionType Pet::determineEvolutionType() const
{
    AverageStatus avg = getAverageStatus();

    // 전체 돌봄 행동 횟수
    double total = static_cast<double>(totalRecord.food) 
        + totalRecord.play
        + totalRecord.wash 
        + totalRecord.sleep 
        + totalRecord.talk;

    // 0으로 나누는 오류 방지
    if (total == 0)
        total = 1;

    // 행복형 점수
    double happy = 0.6 * (avg.mood + avg.intimacy) / 2
                 + 40.0 * totalRecord.talk / total;

    // 건강형 함수
    double healthy = 0.6 * (avg.health + avg.cleanliness + 100 - avg.hunger) / 3
                   + 40.0 * (static_cast<double>(totalRecord.food) 
                   + totalRecord.wash) / total;
    
    // 활발형 점수
    double active = 0.6 * (avg.mood + avg.health) / 2
                  + 40.0 * totalRecord.play / total;

    // 느긋형 점수
    double relaxed = 0.6 * (100 - avg.fatigue)
                   + 40.0 * totalRecord.sleep / total;

    // 가장 높은 점수의 진화 유형 결정
    EvolutionType result = EvolutionType::HAPPY;
    double best = happy;

    if (healthy > best) { 
        best = healthy; 
        result = EvolutionType::HEALTHY; 
    }
    if (active > best) { 
        best = active; 
        result = EvolutionType::ACTIVE; 
    }
    if (relaxed > best) { 
        best = relaxed;
        result = EvolutionType::RELAXED; 
    }
    return result;
}