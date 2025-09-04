#include "pch.h"
#include "UGameManager.h"
#include "UTimeManager.h"
#include "UInputManager.h"
#include "UObjectManager.h"
#include "URenderer.h"
#include "Sphere.h"
#include "UPlayer.h"
#include <xaudio2.h>
#include <windows.h>
#include <fstream>
#include <tchar.h>

///
#ifdef _XBOX //Big-Endian
#define fourccRIFF 'RIFF'
#define fourccDATA 'data'
#define fourccFMT 'fmt '
#define fourccWAVE 'WAVE'
#define fourccXWMA 'XWMA'
#define fourccDPDS 'dpds'
#endif

#ifndef _XBOX //Little-Endian
#define fourccRIFF 'FFIR'
#define fourccDATA 'atad'
#define fourccFMT ' tmf'
#define fourccWAVE 'EVAW'
#define fourccXWMA 'AMWX'
#define fourccDPDS 'sdpd'
#endif
HRESULT FindChunk(HANDLE hFile, DWORD fourcc, DWORD& dwChunkSize, DWORD& dwChunkDataPosition)
{
    HRESULT hr = S_OK;
    if (INVALID_SET_FILE_POINTER == SetFilePointer(hFile, 0, NULL, FILE_BEGIN))
        return HRESULT_FROM_WIN32(GetLastError());

    DWORD dwChunkType;
    DWORD dwChunkDataSize;
    DWORD dwRIFFDataSize = 0;
    DWORD dwFileType;
    DWORD bytesRead = 0;
    DWORD dwOffset = 0;

    while (hr == S_OK)
    {
        DWORD dwRead;
        if (0 == ReadFile(hFile, &dwChunkType, sizeof(DWORD), &dwRead, NULL))
            hr = HRESULT_FROM_WIN32(GetLastError());

        if (0 == ReadFile(hFile, &dwChunkDataSize, sizeof(DWORD), &dwRead, NULL))
            hr = HRESULT_FROM_WIN32(GetLastError());

        switch (dwChunkType)
        {
        case fourccRIFF:
            dwRIFFDataSize = dwChunkDataSize;
            dwChunkDataSize = 4;
            if (0 == ReadFile(hFile, &dwFileType, sizeof(DWORD), &dwRead, NULL))
                hr = HRESULT_FROM_WIN32(GetLastError());
            break;

        default:
            if (INVALID_SET_FILE_POINTER == SetFilePointer(hFile, dwChunkDataSize, NULL, FILE_CURRENT))
                return HRESULT_FROM_WIN32(GetLastError());
        }

        dwOffset += sizeof(DWORD) * 2;

        if (dwChunkType == fourcc)
        {
            dwChunkSize = dwChunkDataSize;
            dwChunkDataPosition = dwOffset;
            return S_OK;
        }

        dwOffset += dwChunkDataSize;

        if (bytesRead >= dwRIFFDataSize) return S_FALSE;

    }

    return S_OK;
}
HRESULT ReadChunkData(HANDLE hFile, void* buffer, DWORD buffersize, DWORD bufferoffset)
{
    HRESULT hr = S_OK;
    if (INVALID_SET_FILE_POINTER == SetFilePointer(hFile, bufferoffset, NULL, FILE_BEGIN))
        return HRESULT_FROM_WIN32(GetLastError());
    DWORD dwRead;
    if (0 == ReadFile(hFile, buffer, buffersize, &dwRead, NULL))
        hr = HRESULT_FROM_WIN32(GetLastError());
    return hr;
}
HRESULT PlayAudio(IXAudio2* pXAudio2, const WAVEFORMATEX& wfx, XAUDIO2_BUFFER& buffer)
{
    HRESULT hr = S_OK;

    // SourceVoice 생성
    IXAudio2SourceVoice* pSourceVoice = nullptr;
    if (FAILED(hr = pXAudio2->CreateSourceVoice(&pSourceVoice, &wfx)))
    {
        // 실패 시 종료
        return hr;
    }

    //// 재생할 오디오 데이터로 XAUDIO2_BUFFER 설정
    //XAUDIO2_BUFFER buffer = { 0 };
    //buffer.AudioBytes = static_cast<UINT32>(audioData.size()); // 데이터 크기
    //buffer.pAudioData = audioData.data();                      // 데이터 포인터
    //buffer.Flags = XAUDIO2_END_OF_STREAM;                      // 버퍼의 끝

    // SourceVoice에 오디오 버퍼 제출
    if (FAILED(hr = pSourceVoice->SubmitSourceBuffer(&buffer)))
    {
        pSourceVoice->DestroyVoice();
        return hr;
    }

    // SourceVoice 재생 시작
    if (FAILED(hr = pSourceVoice->Start(0)))
    {
        pSourceVoice->DestroyVoice();
        return hr;
    }

    return S_OK;
}
///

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

    // 사운드 초기화
    HRESULT hr = ::CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    if (FAILED(hr)) return hr;
    // XAudio2 엔진 인스턴스 생성
    IXAudio2* pXAudio2 = nullptr;
    if (FAILED(hr = XAudio2Create(&pXAudio2, 0, XAUDIO2_DEFAULT_PROCESSOR))) 
    {
        CoUninitialize();
        return hr;
    }
    // 마스터링 보이스 생성
    IXAudio2MasteringVoice* pMasterVoice = nullptr;
    if (FAILED(hr = pXAudio2->CreateMasteringVoice(&pMasterVoice, XAUDIO2_DEFAULT_CHANNELS, XAUDIO2_DEFAULT_SAMPLERATE, 0, nullptr, nullptr)))
    {
        pXAudio2->Release();
        CoUninitialize();
        return hr;
    }
    // CreateFile로 오디오 파일 열기
    WAVEFORMATEXTENSIBLE wfx = { 0 };
    XAUDIO2_BUFFER buffer = { 0 };
    const TCHAR* FilePath = _T("BGM.wav");
    HANDLE hFile = CreateFile(
        FilePath,
        GENERIC_READ,
        FILE_SHARE_READ,
        NULL,
        OPEN_EXISTING,
        0,
        NULL
    );
    if (INVALID_HANDLE_VALUE == hFile)
        return HRESULT_FROM_WIN32(GetLastError());

    if (INVALID_SET_FILE_POINTER == SetFilePointer(hFile, 0, NULL, FILE_BEGIN))
        return HRESULT_FROM_WIN32(GetLastError());
    // 오디오 파일에서 RIFF 청크를 찾아 파일 유형 확인
    DWORD dwChunkSize;
    DWORD dwChunkPosition;
    //check the file type, should be fourccWAVE or 'XWMA'
    FindChunk(hFile, fourccRIFF, dwChunkSize, dwChunkPosition);
    DWORD filetype;
    ReadChunkData(hFile, &filetype, sizeof(DWORD), dwChunkPosition);
    if (filetype != fourccWAVE) // 'WAVE' 아니면 실패
        return S_FALSE;
    // 'fmt' 청크를 찾아 해당 내용을 WAVEFORMATEXTENSIBLE 구조로 복사
    FindChunk(hFile, fourccFMT, dwChunkSize, dwChunkPosition);
    ReadChunkData(hFile, &wfx, dwChunkSize, dwChunkPosition);
    // '데이터' 청크를 찾아 해당 내용을 버퍼로 읽기
    //fill out the audio data buffer with the contents of the fourccDATA chunk
    FindChunk(hFile, fourccDATA, dwChunkSize, dwChunkPosition);
    BYTE* pDataBuffer = new BYTE[dwChunkSize];
    ReadChunkData(hFile, pDataBuffer, dwChunkSize, dwChunkPosition);
    // XAUDIO2_BUFFER 구조 채우기
    buffer.AudioBytes = dwChunkSize;  //size of the audio buffer in bytes
    buffer.pAudioData = pDataBuffer;  //buffer containing audio data
    buffer.Flags = XAUDIO2_END_OF_STREAM; // tell the source voice not to expect any data after this buffer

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

    // 배경음 재생
    PlayAudio(pXAudio2, (WAVEFORMATEX&)wfx, buffer);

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
    CloseHandle(hFile);
    delete[] pDataBuffer;
    pXAudio2->Release();
    CoUninitialize();

    return 0;
}
