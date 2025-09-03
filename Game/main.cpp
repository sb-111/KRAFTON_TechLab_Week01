#include "pch.h"
#include "TimeManager.h"
#include "InputManager.h"
#include "Renderer.h"
#include "Sphere.h"
#include "Primitive.h"
#include "UPlayer.h"
#include "UEnemy.h"
#include "UObjectManager.h"

#include <cmath>

// 동적 공 관리를 위한 전역 변수들
UPrimitive** PrimitiveList = nullptr;  // 동적 배열
int CurrentBallCount = 0;              // 현재 공 개수
int MaxBallCapacity = 0;               // 현재 배열 크기
int TargetBallCount = 1;

UObjectManager& ObjectManager = UObjectManager::Instance();

//void CreateBall()
//{
//    // 배열 크기 확장이 필요한 경우
//    if (CurrentBallCount >= MaxBallCapacity)
//    {
//        int newCapacity = MaxBallCapacity == 0 ? 10 : MaxBallCapacity * 2;
//
//        UPrimitive** newList = new UPrimitive * [newCapacity];
//
//        // 기존 데이터 복사
//        for (int i = 0; i < CurrentBallCount; i++)
//        {
//            newList[i] = PrimitiveList[i];
//        }
//
//        // 기존 배열 삭제
//        delete[] PrimitiveList;
//        PrimitiveList = newList;
//        MaxBallCapacity = newCapacity;
//    }
//
//
//    // 임의의 크기 설정 (0.01f ~ 0.08f)
//    float randomRadius = 0.02f + ((float)(rand() % 6)) * 0.01f;
//    newBall->SetRadius(randomRadius);
//
//    // 임의의 위치 설정 (-0.8f ~ 0.8f)
//    newBall->Location.x = ((float)(rand() % 160 - 80)) * 0.01f;
//    newBall->Location.y = ((float)(rand() % 160 - 80)) * 0.01f;
//    newBall->Location.z = 0.0f;
//
//    // 임의의 속도 설정
//    const float maxSpeed = 0.001f;
//    newBall->Velocity.x = ((float)(rand() % 100 - 50)) * maxSpeed * 0.01f;
//    newBall->Velocity.y = ((float)(rand() % 100 - 50)) * maxSpeed * 0.01f;
//    newBall->Velocity.z = 0.0f;
//
//    // 배열에 추가
//    PrimitiveList[CurrentBallCount] = newBall;
//    CurrentBallCount++;
//}

// 좌상단(0,0) 픽셀 기준, 1024x1024 스크린 → 월드(-1..+1)
inline FVector PixelToWorld(int px, int py, int W, int H)
{
    float nx = (static_cast<float>(px) / (W * 0.5f)) - 1.0f; // 0..W → -1..+1
    float ny = 1.0f - (static_cast<float>(py) / (H * 0.5f)); // 0..H(top→down) → +1..-1
    return FVector{ nx, ny, 0.0f };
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
        //CreateBall();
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

//void HandleBallCollision(UBall* ball1, UBall* ball2)
//{
//    // 충돌 벡터 계산
//    float dx = ball2->Location.x - ball1->Location.x;
//    float dy = ball2->Location.y - ball1->Location.y;
//    float dz = ball2->Location.z - ball1->Location.z;
//    float distance = static_cast<float>(sqrt(dx * dx + dy * dy + dz * dz));
//
//    if (distance == 0) return; // 같은 위치 방지
//
//    // 정규화된 충돌 법선
//    float nx = dx / distance;
//    float ny = dy / distance;
//    float nz = dz / distance;
//
//    // 겹침 해결 (질량 비율 기반)
//    float overlap = (ball1->Radius + ball2->Radius) - distance;
//    if (overlap > 0)
//    {
//        float totalMass = ball1->Mass + ball2->Mass;
//        float separation1 = overlap * (ball2->Mass / totalMass);
//        float separation2 = overlap * (ball1->Mass / totalMass);
//
//        ball1->Location.x -= separation1 * nx;
//        ball1->Location.y -= separation1 * ny;
//        ball1->Location.z -= separation1 * nz;
//
//        ball2->Location.x += separation2 * nx;
//        ball2->Location.y += separation2 * ny;
//        ball2->Location.z += separation2 * nz;
//    }
//
//    // 속도를 법선/접선 성분으로 분해
//    // Ball1의 법선/접선 속도 성분
//    float v1n = ball1->Velocity.x * nx + ball1->Velocity.y * ny + ball1->Velocity.z * nz; // 법선 성분
//    float v1tx = ball1->Velocity.x - v1n * nx; // 접선 성분 X
//    float v1ty = ball1->Velocity.y - v1n * ny; // 접선 성분 Y
//    float v1tz = ball1->Velocity.z - v1n * nz; // 접선 성분 Z
//
//    // Ball2의 법선/접선 속도 성분
//    float v2n = ball2->Velocity.x * nx + ball2->Velocity.y * ny + ball2->Velocity.z * nz; // 법선 성분
//    float v2tx = ball2->Velocity.x - v2n * nx; // 접선 성분 X
//    float v2ty = ball2->Velocity.y - v2n * ny; // 접선 성분 Y
//    float v2tz = ball2->Velocity.z - v2n * nz; // 접선 성분 Z
//
//    // 이미 분리되고 있다면 충돌 처리 안 함
//    if (v2n - v1n >= 0) return;
//
//    // 탄성 충돌 공식 (법선 방향만)
//    float m1 = ball1->Mass;
//    float m2 = ball2->Mass;
//
//    // 1차원 탄성 충돌 공식 적용
//    float v1n_new = ((m1 - m2) * v1n + 2 * m2 * v2n) / (m1 + m2);
//    float v2n_new = ((m2 - m1) * v2n + 2 * m1 * v1n) / (m1 + m2);
//
//    // 최종 속도 계산 (법선 + 접선)
//    // Ball1 최종 속도
//    ball1->Velocity.x = v1n_new * nx + v1tx;
//    ball1->Velocity.y = v1n_new * ny + v1ty;
//    ball1->Velocity.z = v1n_new * nz + v1tz;
//
//    // Ball2 최종 속도
//    ball2->Velocity.x = v2n_new * nx + v2tx;
//    ball2->Velocity.y = v2n_new * ny + v2ty;
//    ball2->Velocity.z = v2n_new * nz + v2tz;
//}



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

    // 플레이어 생성
    /*FVector playerPosition = { 0.0f,0.0f,0.0f };
    FVector playerRotation = { 0.0f, 0.0f, 0.0f };
    FVector playerScale = { 0.05f, 0.05f, 0.05f };

    UPlayer* player= new UPlayer(playerPosition, playerRotation, playerScale);*/

    FVector playerPosition = { 0.0f,0.0f,0.0f };
    ObjectManager.Initialize(/*enemyPoolSize=*/256, /*itemPoolSize=*/8);
    ObjectManager.SpawnPlayer(playerPosition);

    //int enemyCount = 10;
    //UEnemy** enemyList = new UEnemy*[enemyCount];

    const int WINDOW_W = 1024, WINDOW_H = 1024;
    const int WINDOW_M = 32;
    const int enemyCount = 100;
    double enemyTimer = 0.0;
    double enemyzz = 1.0;

    for (int i = 0; i < enemyCount; i++) 
    {
        int enemySpawnX = std::rand() % WINDOW_W;
        int enemySpawnY = -(std::rand() % 101);
        FVector enemySpawnPos = PixelToWorld(enemySpawnX, enemySpawnY, WINDOW_W, WINDOW_H);

        const int itemSpawnX = WINDOW_M + (std::rand() % (WINDOW_W - 2 * WINDOW_M));
        const int itemSpawnY = WINDOW_M + (std::rand() % (WINDOW_H - 2 * WINDOW_M));
        FVector itemSpawnPos = PixelToWorld(itemSpawnX, itemSpawnY, WINDOW_W, WINDOW_H);

        ObjectManager.SpawnEnemy(enemySpawnPos);
        ObjectManager.SpawnItem(EItem::BeanBug, itemSpawnPos);
    }

    //for (int i = 0; i < enemyCount; i++)
    //{
    //    int spawnX = std::rand() % 1024;
    //    int spawnY = -(std::rand() % 101);

    //    FVector spawnPos = PixelToWorld(spawnX, spawnY, 1024, 1024);
    //    //FVector playerPosNow = player->Location;
    //    FVector playerPosNow = FVector{ 0.0f,0.0f,0.0f };
    //    FVector dir = NormalizeSafe(FVector{
    //        playerPosNow.x - spawnPos.x,
    //        playerPosNow.y - spawnPos.y,
    //        playerPosNow.z - spawnPos.z
    //    });

    //    const float ENEMY_SPEED = 0.35f;
    //    FVector vel = FVector{ dir.x * ENEMY_SPEED, dir.y * ENEMY_SPEED, 0.0f };

    //    enemyList[i] = new UEnemy(spawnPos, vel);
    //    enemyList[i]->Scale = { 0.03f, 0.03f, 0.03f };
    //}

    // Main Loop (Quit Message가 들어오기 전까지 아래 Loop를 무한히 실행하게 됨)
    while (bIsExit == false)
    {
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
        UTimeManager::Instance().Update();
        UInputManager::Instance().Update();

        // 준비 작업
        renderer.Prepare();
        renderer.PrepareShader();

        /*player->Update(UTimeManager::Instance().GetDeltaTime());
        player->CalculateWorldMatrix();
        player->Render(&renderer, vertexBufferSphere, numVerticesSphere);*/

        const float dt = static_cast<float>(UTimeManager::Instance().GetDeltaTime());
        ObjectManager.UpdateAllObjects(dt);
        ObjectManager.RenderAllObjects(&renderer, vertexBufferSphere, numVerticesSphere);

        
        enemyTimer += UTimeManager::Instance().GetDeltaTime();
        if (enemyTimer > enemyzz)
        {
            for (int i = 0; i < enemyCount; i++)
            {
                int spawnX = std::rand() % WINDOW_W;
                int spawnY = -(std::rand() % 101);

                FVector spawnPos = PixelToWorld(spawnX, spawnY, WINDOW_W, WINDOW_H);
                ObjectManager.SpawnEnemy(spawnPos);
            }
            enemyTimer = 0.0;
        }
        

        // 적 렌더링
        /*for (int i = 0; i < enemyCount; i++)
        {
            UEnemy* enemy = enemyList[i];

            enemy->Update(UTimeManager::Instance().GetDeltaTime());
            enemy->CalculateWorldMatrix();
            enemy->Render(&renderer, vertexBufferSphere, numVerticesSphere);
        }*/
        // 모든 공 
        // 렌더링
        //for (int i = 0; i < CurrentBallCount; i++)
        //{
        //    if (PrimitiveList[i])
        //    {
        //        UBall* ball = static_cast<UBall*>(PrimitiveList[i]);

        //        // 각 공의 위치와 크기로 오프셋과 스케일 설정
        //        float scale = ball->Radius;
        //        renderer.UpdateConstant(ball->Location, scale);
        //        renderer.UpdateTexture(nullptr);
        //        renderer.RenderPrimitive(vertexBufferSphere, numVerticesSphere);
        //    }
        //}

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        // 이후 ImGui UI 컨트롤 추가는 ImGui::NewFrame()과 ImGui::Render() 사이인 여기에 위치합니다.
        ImGui::Begin("Jungle Property Window");
        ////////////////////////////////////

        ImGui::Text("Hello Jungle World!");
        ImGui::Separator();


        ImGui::Separator();

        // 공 개수 입력창
        ImGui::InputInt("Number of Balls", &TargetBallCount);
        if (TargetBallCount < 1) TargetBallCount = 1;

        ObjectManager.DebugDrawInfo();

        // 공 개수 적용
        /*if (TargetBallCount != CurrentBallCount)
        {
            SetBallCount(TargetBallCount);
        }*/
        ImGui::Separator();

        ////////////////////////////////////
        ImGui::End();

        ImGui::Render();
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        // 다 그렸으면 버퍼를 교환
        renderer.SwapBuffer();
        ////////////////////////////////////////////
    }

    // 소멸하는 코드를 여기에 추가합니다.
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    CleanupBalls();

   /* for (int i = 0; i < enemyCount; i++)
    {
        delete enemyList[i];
    }
    delete[] enemyList;*/

    // D3D11 소멸 시키는 함수를 호출합니다.
    renderer.ReleaseVertexBuffer(vertexBufferSphere);

    renderer.ReleaseConstantBuffer();
    renderer.ReleaseShader();
    renderer.Release();

    return 0;
}
