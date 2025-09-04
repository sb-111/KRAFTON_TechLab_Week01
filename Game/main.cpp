#include "pch.h"
#include "UGameManager.h"
#include "UTimeManager.h"
#include "UInputManager.h"
#include "UObjectManager.h"
#include "URenderer.h"
#include "Sphere.h"
#include "UPlayer.h"
#include "USoundManager.h"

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
        UInputManager::Instance().SetKeyState(static_cast<int>(wParam), true);
        break;
    case WM_KEYUP:
        UInputManager::Instance().SetKeyState(static_cast<int>(wParam), false);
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

    // Renderer Class를 생성합니다.
    URenderer renderer;
    renderer.Create(hWnd);
    renderer.CreateShader();
    renderer.CreateConstantBuffer();

    // ImGui를 생성
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    ImGui_ImplWin32_Init((void*)hWnd);
    ImGui_ImplDX11_Init(renderer.Device, renderer.DeviceContext);

    UINT numVerticesSphere = sizeof(sphere_vertices) / sizeof(FVertexSimple);
    ID3D11Buffer* vertexBufferSphere = renderer.CreateVertexBuffer(sphere_vertices, sizeof(sphere_vertices));

    UINT numVerticesCube = sizeof(cube_texture_vertices) / sizeof(FVertexTexture);
    ID3D11Buffer* vertexBufferCube = renderer.CreateVertexBuffer(cube_texture_vertices, sizeof(cube_texture_vertices));

	// 게임 매니저 초기화
    UGameManager::Instance().Initialize(vertexBufferCube, numVerticesCube, &renderer);

    // 타이머 초기화
    UTimeManager::Instance().Initialize();

    // 사운드 초기화
    if (!USoundManager::Instance().Initialize())
    {
        return -1;
    }
    USoundManager::Instance().LoadSound(_T("BGM.wav"), "bgm_main");
    USoundManager::Instance().LoadSound(_T("fx_enemy_dead.wav"), "enemy_dead");
    USoundManager::Instance().LoadSound(_T("fx_babybug_projectile.wav"), "babybug_projectile");
    USoundManager::Instance().LoadSound(_T("fx_beanbug_wall_collision.wav"), "beanbug_wall_collision");
    USoundManager::Instance().LoadSound(_T("fx_FlowerShield_projectile.wav"), "FlowerShield_projectile");
    USoundManager::Instance().LoadSound(_T("fx_beemissile_projectile.wav"), "beemissile_projectile");

    bool bIsExit = false;

    while (bIsExit == false)
    {
        MSG msg;

        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);

            DispatchMessage(&msg);

            if (msg.message == WM_QUIT)
            {
                bIsExit = true;
                break;
            }
        }

        ////////////////////////////////////////////
        // 매번 실행되는 코드를 여기에 추가합니다.
        
        UGameManager::Instance().Update();

		UGameManager::Instance().BeginRender(&renderer);

		UGameManager::Instance().Render(&renderer);

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        if (UGameManager::Instance().GetState() != EGameState::MAIN)
        {
            ImGui::Begin("Lady Bug");
            ////////////////////////////////////

            ImGui::Text("Current Score : %d", UGameManager::Instance().GetScore());
            if (UGameManager::Instance().GetState() == EGameState::GAME_OVER)
            {
                ImGui::OpenPopup("Final Score");
                if (ImGui::BeginPopupModal("Final Score", NULL, ImGuiWindowFlags_AlwaysAutoResize))
                {
                    ImGui::Text("Your Score : %d", UGameManager::Instance().GetScore());
                    ImGui::Separator();
                    ImGui::Text("Press SPACE to restart");
                    ImGui::Separator();
                    ImGui::Text("Produced By");
                    ImGui::Text("Lee JeongBeom");
                    ImGui::Text("Park SunHa");
                    ImGui::Text("Heo SeungBeen");
                    ImGui::Text("Jung SeokYoung");

                    //ImGui::Text("")
                    if (ImGui::Button("Close"))
                    {
                        ImGui::CloseCurrentPopup();
                        PostQuitMessage(0);
                    }
                    ImGui::EndPopup();
                }
            }
            ////////////////////////////////////
            ImGui::End();
        }

        ImGui::Render();
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

		UGameManager::Instance().EndRender(&renderer);
        ////////////////////////////////////////////
    }

	UObjectManager::Instance().Cleanup();

    // 소멸하는 코드를 여기에 추가합니다.
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    // D3D11 소멸 시키는 함수를 호출합니다.
    renderer.ReleaseVertexBuffer(vertexBufferCube);
    renderer.ReleaseConstantBuffer();
    renderer.ReleaseShader();
    renderer.Release();

    // 사운드 해제
    USoundManager::Instance().Release();
    return 0;
}
