#include "UTimeManager.h"

void UTimeManager::Initialize() {
    if (bInitialized) return;
    QueryPerformanceFrequency(&Frequency);
    QueryPerformanceCounter(&StartTime);
    PreviousTime = StartTime;
    bInitialized = true;
}

void UTimeManager::Reset() {
    QueryPerformanceCounter(&StartTime);
    PreviousTime = StartTime;
    DeltaTime = UnscaledDeltaTime = 0.0;
    TotalTime = 0.0;
}

void UTimeManager::Update() {
    if (!bInitialized) Initialize();

    QueryPerformanceCounter(&CurrentTime);

    // 지난 프레임~이번 프레임 사이 실제 경과 시간(초)
    UnscaledDeltaTime =
        static_cast<double>(CurrentTime.QuadPart - PreviousTime.QuadPart) /
        static_cast<double>(Frequency.QuadPart);

    // 너무 큰 델타(브레이크포인트 후 등) 클램프
    if (UnscaledDeltaTime > 0.25) UnscaledDeltaTime = 0.25; // 4FPS 이하 방지   

    // 일시정지면 스케일 적용 델타를 0으로
    if (bPaused) DeltaTime = 0.0;
    else DeltaTime = UnscaledDeltaTime * TimeScale;

    TotalTime += DeltaTime;
    PreviousTime = CurrentTime;
}
