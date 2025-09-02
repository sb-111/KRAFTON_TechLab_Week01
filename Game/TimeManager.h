#pragma once
#include "pch.h"

class UTimeManager
{
public:
    static UTimeManager& Instance() {
        static UTimeManager inst;
        return inst;
    }

    void Initialize();      // 시작 시 1회 호출
    void Reset();           // 시간 리셋
    void Update();            // 프레임마다 1회 호출

    double GetDeltaTime() const { return DeltaTime; }       // 스케일 적용된 델타(초)
    double GetTotalTime() const { return TotalTime; }       // 스케일 적용 누적(초)

    //void Pause(bool p);
    //bool IsPaused() const { return bPaused; }

private:
    UTimeManager() = default;

    LARGE_INTEGER Frequency{};
    LARGE_INTEGER PreviousTime{};
    LARGE_INTEGER CurrentTime{};
    LARGE_INTEGER StartTime{};

    double DeltaTime = 0.0;
    double UnscaledDeltaTime = 0.0;
    double TotalTime = 0.0;
    double TimeScale = 1.0;

    bool bInitialized = false;
    bool bPaused = false;
};

