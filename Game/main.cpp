#include "pch.h"
#include "TimeManager.h"
#include "InputManager.h"
#include "Renderer.h"
#include "Sphere.h"
#include "Primitive.h"

class UBall : public UPrimitive
{
public:
    FVector Location;   // 위치
    FVector Velocity;   // 속도  
    float Radius;       // 크기
    float Mass;         // 질량

    static int TotalNumBalls;

    UBall()
    {
        // 기본값 설정
        Location = FVector(0.0f, 0.0f, 0.0f);
        Velocity = FVector(0.0f, 0.0f, 0.0f);
        Radius = 0.05f;
        Mass = Radius * 3.14159f;

        // 총 개수 증가
        TotalNumBalls++;
    }

    ~UBall()
    {
        // 총 개수 감소
        TotalNumBalls--;
    }

    // 업데이트
    virtual void Update(float deltaTime) override
    {
    }

    // 충돌 감지
    virtual bool CheckCollision(UPrimitive* other) override
    {
        UBall* otherBall = dynamic_cast<UBall*>(other);
        if (!otherBall) return false;

        // 두 공 중심 사이의 거리 계산
        float dx = Location.x - otherBall->Location.x;
        float dy = Location.y - otherBall->Location.y;
        float dz = Location.z - otherBall->Location.z;
        float distance = static_cast<float>(sqrt(dx * dx + dy * dy + dz * dz));

        // 반지름의 합과 비교
        float radiusSum = Radius + otherBall->Radius;

        return distance < radiusSum;
    }

    void SetRadius(float newRadius)
    {
        Radius = newRadius;
        Mass = Radius * 3.14159f; // 질량 = 반지름에 비례
    }
};

// static 변수 정의 및 초기화
int UBall::TotalNumBalls = 0;

// 동적 공 관리를 위한 전역 변수들
UPrimitive** PrimitiveList = nullptr;  // 동적 배열
int CurrentBallCount = 0;              // 현재 공 개수
int MaxBallCapacity = 0;               // 현재 배열 크기
int TargetBallCount = 1;

void CreateBall()
{
    // 배열 크기 확장이 필요한 경우
    if (CurrentBallCount >= MaxBallCapacity)
    {
        int newCapacity = MaxBallCapacity == 0 ? 10 : MaxBallCapacity * 2;

        UPrimitive** newList = new UPrimitive * [newCapacity];

        // 기존 데이터 복사
        for (int i = 0; i < CurrentBallCount; i++)
        {
            newList[i] = PrimitiveList[i];
        }

        // 기존 배열 삭제
        delete[] PrimitiveList;
        PrimitiveList = newList;
        MaxBallCapacity = newCapacity;
    }

    // 새 공 생성
    UBall* newBall = new UBall();

    // 임의의 크기 설정 (0.01f ~ 0.08f)
    float randomRadius = 0.02f + ((float)(rand() % 6)) * 0.01f;
    newBall->SetRadius(randomRadius);

    // 임의의 위치 설정 (-0.8f ~ 0.8f)
    newBall->Location.x = ((float)(rand() % 160 - 80)) * 0.01f;
    newBall->Location.y = ((float)(rand() % 160 - 80)) * 0.01f;
    newBall->Location.z = 0.0f;

    // 임의의 속도 설정
    const float maxSpeed = 0.001f;
    newBall->Velocity.x = ((float)(rand() % 100 - 50)) * maxSpeed * 0.01f;
    newBall->Velocity.y = ((float)(rand() % 100 - 50)) * maxSpeed * 0.01f;
    newBall->Velocity.z = 0.0f;

    // 배열에 추가
    PrimitiveList[CurrentBallCount] = newBall;
    CurrentBallCount++;
}

// 임의의 공 삭제 함수
void DeleteRandomBall()
{
    if (CurrentBallCount <= 0) return;

    // 임의의 인덱스 선택
    int randomIndex = rand() % CurrentBallCount;

    // 해당 공 삭제
    delete PrimitiveList[randomIndex];

    // 배열 재정렬 (빈 공간 제거)
    for (int i = randomIndex; i < CurrentBallCount - 1; i++)
    {
        PrimitiveList[i] = PrimitiveList[i + 1];
    }

    CurrentBallCount--;
}

// 원하는 개수만큼 공 조정
void SetBallCount(int targetCount)
{
    while (CurrentBallCount < targetCount)
    {
        CreateBall();
    }
    while (CurrentBallCount > targetCount)
    {
        DeleteRandomBall();
    }
}

// 모든 공과 배열 정리
void CleanupBalls()
{
    // 모든 공 삭제
    for (int i = 0; i < CurrentBallCount; i++)
    {
        delete PrimitiveList[i];
    }

    // 배열 삭제
    delete[] PrimitiveList;
    PrimitiveList = nullptr;
    CurrentBallCount = 0;
    MaxBallCapacity = 0;
}

void HandleBallCollision(UBall* ball1, UBall* ball2)
{
    // 충돌 벡터 계산
    float dx = ball2->Location.x - ball1->Location.x;
    float dy = ball2->Location.y - ball1->Location.y;
    float dz = ball2->Location.z - ball1->Location.z;
    float distance = static_cast<float>(sqrt(dx * dx + dy * dy + dz * dz));

    if (distance == 0) return; // 같은 위치 방지

    // 정규화된 충돌 법선
    float nx = dx / distance;
    float ny = dy / distance;
    float nz = dz / distance;

    // 겹침 해결 (질량 비율 기반)
    float overlap = (ball1->Radius + ball2->Radius) - distance;
    if (overlap > 0)
    {
        float totalMass = ball1->Mass + ball2->Mass;
        float separation1 = overlap * (ball2->Mass / totalMass);
        float separation2 = overlap * (ball1->Mass / totalMass);

        ball1->Location.x -= separation1 * nx;
        ball1->Location.y -= separation1 * ny;
        ball1->Location.z -= separation1 * nz;

        ball2->Location.x += separation2 * nx;
        ball2->Location.y += separation2 * ny;
        ball2->Location.z += separation2 * nz;
    }

    // 속도를 법선/접선 성분으로 분해
    // Ball1의 법선/접선 속도 성분
    float v1n = ball1->Velocity.x * nx + ball1->Velocity.y * ny + ball1->Velocity.z * nz; // 법선 성분
    float v1tx = ball1->Velocity.x - v1n * nx; // 접선 성분 X
    float v1ty = ball1->Velocity.y - v1n * ny; // 접선 성분 Y
    float v1tz = ball1->Velocity.z - v1n * nz; // 접선 성분 Z

    // Ball2의 법선/접선 속도 성분
    float v2n = ball2->Velocity.x * nx + ball2->Velocity.y * ny + ball2->Velocity.z * nz; // 법선 성분
    float v2tx = ball2->Velocity.x - v2n * nx; // 접선 성분 X
    float v2ty = ball2->Velocity.y - v2n * ny; // 접선 성분 Y
    float v2tz = ball2->Velocity.z - v2n * nz; // 접선 성분 Z

    // 이미 분리되고 있다면 충돌 처리 안 함
    if (v2n - v1n >= 0) return;

    // 탄성 충돌 공식 (법선 방향만)
    float m1 = ball1->Mass;
    float m2 = ball2->Mass;

    // 1차원 탄성 충돌 공식 적용
    float v1n_new = ((m1 - m2) * v1n + 2 * m2 * v2n) / (m1 + m2);
    float v2n_new = ((m2 - m1) * v2n + 2 * m1 * v1n) / (m1 + m2);

    // 최종 속도 계산 (법선 + 접선)
    // Ball1 최종 속도
    ball1->Velocity.x = v1n_new * nx + v1tx;
    ball1->Velocity.y = v1n_new * ny + v1ty;
    ball1->Velocity.z = v1n_new * nz + v1tz;

    // Ball2 최종 속도
    ball2->Velocity.x = v2n_new * nx + v2tx;
    ball2->Velocity.y = v2n_new * ny + v2ty;
    ball2->Velocity.z = v2n_new * nz + v2tz;
}

// 마우스 위치에서 가장 가까운 볼 찾기
int FindBallAtPosition(float worldX, float worldY)
{
    int closestBall = -1;
    float closestDistance = FLT_MAX;

    for (int i = 0; i < CurrentBallCount; i++)
    {
        if (PrimitiveList[i])
        {
            UBall* ball = static_cast<UBall*>(PrimitiveList[i]);

            // 마우스 위치와 볼 중심 사이의 거리
            float dx = worldX - ball->Location.x;
            float dy = worldY - ball->Location.y;
            float distance = static_cast<float>(sqrt(dx * dx + dy * dy));

            // 볼 영역 안에 클릭했고, 가장 가까운 볼인지 확인
            if (distance <= ball->Radius && distance < closestDistance)
            {
                closestDistance = distance;
                closestBall = i;
            }
        }
    }

    return closestBall;
}

// 지정된 위치의 볼을 5개로 분열
void SplitBallAtPosition(float worldX, float worldY)
{
    int ballIndex = FindBallAtPosition(worldX, worldY);
    if (ballIndex == -1) return; // 클릭된 볼이 없음

    UBall* originalBall = static_cast<UBall*>(PrimitiveList[ballIndex]);

    // 새로운 볼의 크기 계산 (반으로 줄이되, 최솟값 0.02)
    float newRadius = originalBall->Radius * 0.5f;
    if (newRadius < 0.02f) return; // 너무 작아지면 분열 안 함

    // 원래 볼의 정보 저장
    FVector originalLocation = originalBall->Location;
    FVector originalVelocity = originalBall->Velocity;

    // 원래 볼 삭제
    delete PrimitiveList[ballIndex];

    // 배열에서 제거 (뒤의 요소들을 앞으로 이동)
    for (int i = ballIndex; i < CurrentBallCount - 1; i++)
    {
        PrimitiveList[i] = PrimitiveList[i + 1];
    }
    CurrentBallCount--;

    // 5개의 새로운 볼 생성
    for (int i = 0; i < 5; i++)
    {
        // 배열 크기 확장 확인
        if (CurrentBallCount >= MaxBallCapacity)
        {
            int newCapacity = MaxBallCapacity == 0 ? 10 : MaxBallCapacity * 2;
            UPrimitive** newList = new UPrimitive * [newCapacity];

            for (int j = 0; j < CurrentBallCount; j++)
            {
                newList[j] = PrimitiveList[j];
            }

            delete[] PrimitiveList;
            PrimitiveList = newList;
            MaxBallCapacity = newCapacity;
        }

        // 새 볼 생성
        UBall* newBall = new UBall();
        newBall->SetRadius(newRadius);

        // 원점 중심으로 원형 배치
        float angle = (float)i * 2.0f * 3.14159f / 5.0f; // 72도씩 분배
        float spawnDistance = newRadius * 2.5f; // 적당한 간격으로 배치

        newBall->Location.x = originalLocation.x + static_cast<float>(cos(angle)) * spawnDistance;
        newBall->Location.y = originalLocation.y + static_cast<float>(sin(angle)) * spawnDistance;
        newBall->Location.z = originalLocation.z;

        // 방사형으로 퍼지는 속도 설정
        float speedMultiplier = 0.25f;
        newBall->Velocity.x = originalVelocity.x + static_cast<float>(cos(angle)) * speedMultiplier * 0.005f;
        newBall->Velocity.y = originalVelocity.y + static_cast<float>(sin(angle)) * speedMultiplier * 0.005f;
        newBall->Velocity.z = originalVelocity.z;

        // 배열에 추가
        PrimitiveList[CurrentBallCount] = newBall;
        CurrentBallCount++;
    }

    TargetBallCount = CurrentBallCount;
}

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

// 각종 메시지를 처리할 함수
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam))
    {
        return true;
    }
    
    switch (message)
    {
    case WM_KEYDOWN:
        UInputManager::Instance().SetKeyState(wParam, true);
        break;
    case WM_KEYUP:
        UInputManager::Instance().SetKeyState(wParam, false);
        break;
    case WM_DESTROY:
        // Signal that the app should quit
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }

    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
    // 윈도우 클래스 이름
    WCHAR WindowClass[] = L"JungleWindowClass";

    // 윈도우 타이틀바에 표시될 이름
    WCHAR Title[] = L"Game Tech Lab";

    // 각종 메시지를 처리할 함수인 WndProc의 함수 포인터를 WindowClass 구조체에 넣는다.
    WNDCLASSW wndclass = { 0, WndProc, 0, 0, 0, 0, 0, 0, 0, WindowClass };

    // 윈도우 클래스 등록
    RegisterClassW(&wndclass);

    // 1024 x 1024 크기에 윈도우 생성
    HWND hWnd = CreateWindowExW(0, WindowClass, Title, WS_POPUP | WS_VISIBLE | WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1024, 1024,
        nullptr, nullptr, hInstance, nullptr);

    // 각종 생성하는 코드를 여기에 추가합니다.
    // Renderer Class를 생성합니다.
    URenderer renderer;

    // D3D11 생성하는 함수를 호출합니다.
    renderer.Create(hWnd);

    // 렌더러 생성 직후에 쉐이더를 생성하는 함수를 호출합니다.
    renderer.CreateShader();
    renderer.CreateConstantBuffer();

    // ImGui를 생성합니다.
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    ImGui_ImplWin32_Init((void*)hWnd);
    ImGui_ImplDX11_Init(renderer.Device, renderer.DeviceContext);

    UINT numVerticesSphere = sizeof(sphere_vertices) / sizeof(FVertexSimple);
    ID3D11Buffer* vertexBufferSphere = renderer.CreateVertexBuffer(sphere_vertices, sizeof(sphere_vertices));

    bool bIsExit = false;

    // FPS 제한을 위한 설정
    const int targetFPS = 60;
    const double targetFrameTime = 1000.0 / targetFPS; // 한 프레임의 목표 시간 (밀리초 단위)

    // 타이머 초기화
    UTimeManager::Instance().Initialize();
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);

    LARGE_INTEGER startTime, endTime;
    double elapsedTime = 0.0;

    // Main Loop (Quit Message가 들어오기 전까지 아래 Loop를 무한히 실행하게 됨)
    while (bIsExit == false)
    {
        // 루프 시작 시간 기록
        QueryPerformanceCounter(&startTime);
        MSG msg;

        // 처리할 메시지가 더 이상 없을때 까지 수행
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            // 키 입력 메시지를 번역
            TranslateMessage(&msg);

            // 메시지를 적절한 윈도우 프로시저에 전달, 메시지가 위에서 등록한 WndProc 으로 전달됨
            DispatchMessage(&msg);

            if (msg.message == WM_QUIT)
            {
                bIsExit = true;
                break;
            }
        }

        ////////////////////////////////////////////
        // 매번 실행되는 코드를 여기에 추가합니다.

        // 준비 작업
        renderer.Prepare();
        renderer.PrepareShader();

        // 모든 공 렌더링
        for (int i = 0; i < CurrentBallCount; i++)
        {
            if (PrimitiveList[i])
            {
                UBall* ball = static_cast<UBall*>(PrimitiveList[i]);

                // 각 공의 위치와 크기로 오프셋과 스케일 설정
                float scale = ball->Radius;
                renderer.UpdateConstant(ball->Location, scale);
                renderer.UpdateTexture(nullptr);
                renderer.RenderPrimitive(vertexBufferSphere, numVerticesSphere);
            }
        }

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        // 이후 ImGui UI 컨트롤 추가는 ImGui::NewFrame()과 ImGui::Render() 사이인 여기에 위치합니다.
        ImGui::Begin("Jungle Property Window");
        ////////////////////////////////////

        ImGui::Text("Hello Jungle World!");
        ImGui::Separator();

        ImGui::Text("Total Created: %d", UBall::TotalNumBalls);

        ImGui::Separator();

        // 공 개수 입력창
        ImGui::InputInt("Number of Balls", &TargetBallCount);
        if (TargetBallCount < 1) TargetBallCount = 1;

        // 공 개수 적용
        if (TargetBallCount != CurrentBallCount)
        {
            SetBallCount(TargetBallCount);
        }
        ImGui::Separator();

        ////////////////////////////////////
        ImGui::End();

        ImGui::Render();
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        // 다 그렸으면 버퍼를 교환
        renderer.SwapBuffer();
        ////////////////////////////////////////////

        do
        {
            Sleep(0);

            // 루프 종료 시간 기록
            QueryPerformanceCounter(&endTime);

            // 한 프레임이 소요된 시간 계산 (밀리초 단위로 변환)
            elapsedTime = (endTime.QuadPart - startTime.QuadPart) * 1000.0 / frequency.QuadPart;

        } while (elapsedTime < targetFrameTime);
    }

    // 소멸하는 코드를 여기에 추가합니다.
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    CleanupBalls();

    // D3D11 소멸 시키는 함수를 호출합니다.
    renderer.ReleaseVertexBuffer(vertexBufferSphere);

    renderer.ReleaseConstantBuffer();
    renderer.ReleaseShader();
    renderer.Release();

    return 0;
}
