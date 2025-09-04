#include "USoundManager.h"
class VoiceCallback : public IXAudio2VoiceCallback
{
public:
    void OnBufferEnd(void* pBufferContext) override {
        if (pBufferContext) {
            reinterpret_cast<IXAudio2SourceVoice*>(pBufferContext)->DestroyVoice();
        }
    }
    void OnVoiceProcessingPassStart(UINT32 BytesRequired) override {}
    void OnVoiceProcessingPassEnd() override {}
    void OnStreamEnd() override {}
    void OnBufferStart(void* pBufferContext) override {}
    void OnLoopEnd(void* pBufferContext) override {}
    void OnVoiceError(void* pBufferContext, HRESULT Error) override {}
};
static VoiceCallback sfxCallback;

USoundManager::USoundManager(): pXAudio2(nullptr), pMasterVoice(nullptr), pBgmSourceVoice(nullptr)
{
}

USoundManager::~USoundManager()
{
    Release();
}

bool USoundManager::Initialize()
{
    // 사운드 초기화
    HRESULT hr;
    if (FAILED(hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED))) return false;
    if (FAILED(hr = XAudio2Create(&pXAudio2, 0, XAUDIO2_DEFAULT_PROCESSOR))) 
    {
        CoUninitialize();
        return false;
    }
    if (FAILED(hr = pXAudio2->CreateMasteringVoice(&pMasterVoice)))
    {
        CoUninitialize();
        return false;
    }
    return true;
}
void USoundManager::Release()
{
    StopBgm();

    soundBank.clear();

    if (pMasterVoice) {
        pMasterVoice->DestroyVoice();
        pMasterVoice = nullptr;
    }
    if (pXAudio2) {
        pXAudio2->Release();
        pXAudio2 = nullptr;
    }
    CoUninitialize();
}
bool USoundManager::LoadSound(const TCHAR* filename, const std::string& key)
{
    HANDLE hFile = CreateFile(filename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    if (INVALID_HANDLE_VALUE == hFile) {
        return false;
    }

    DWORD dwChunkSize;
    DWORD dwChunkPosition;

    // RIFF 청크 확인
    FindChunk(hFile, fourccRIFF, dwChunkSize, dwChunkPosition);
    DWORD filetype;
    ReadChunkData(hFile, &filetype, sizeof(DWORD), dwChunkPosition);
    if (filetype != fourccWAVE) {
        CloseHandle(hFile);
        return false;
    }

    FSound newSound; // 로드할 사운드 데이터를 담을 객체

    // 'fmt' 청크를 찾아 FSound의 wfx 멤버에 복사
    FindChunk(hFile, fourccFMT, dwChunkSize, dwChunkPosition);
    ReadChunkData(hFile, &newSound.wfx, dwChunkSize, dwChunkPosition);

    // 'data' 청크를 찾아 FSound의 audioData 멤버(vector)에 읽기
    FindChunk(hFile, fourccDATA, dwChunkSize, dwChunkPosition);
    newSound.audioData.resize(dwChunkSize); // 벡터 크기 할당
    ReadChunkData(hFile, newSound.audioData.data(), dwChunkSize, dwChunkPosition);

    CloseHandle(hFile);

    // 해시맵 저장
    soundBank[key] = newSound;
    return true;
}

void USoundManager::PlaySfx(const std::string& key)
{
    auto it = soundBank.find(key);
    if (it == soundBank.end()) return; // 사운드 없음

    FSound& sound = it->second;
    IXAudio2SourceVoice* pSourceVoice = nullptr;

    if (FAILED(pXAudio2->CreateSourceVoice(&pSourceVoice, &sound.wfx, 0, XAUDIO2_DEFAULT_FREQ_RATIO, &sfxCallback))) return;

    XAUDIO2_BUFFER buffer = { 0 };
    buffer.AudioBytes = sound.audioData.size();
    buffer.pAudioData = sound.audioData.data();
    buffer.Flags = XAUDIO2_END_OF_STREAM;
    buffer.pContext = pSourceVoice;

    pSourceVoice->SubmitSourceBuffer(&buffer);
    pSourceVoice->Start(0);
}

void USoundManager::PlayBgm(const std::string& key)
{
    auto it = soundBank.find(key);
    if (it == soundBank.end()) return;

    StopBgm(); // 기존 BGM이 있다면 정지

    FSound& sound = it->second;
    if (FAILED(pXAudio2->CreateSourceVoice(&pBgmSourceVoice, &sound.wfx))) return;

    XAUDIO2_BUFFER buffer = { 0 };
    buffer.AudioBytes = sound.audioData.size();
    buffer.pAudioData = sound.audioData.data();
    buffer.Flags = XAUDIO2_END_OF_STREAM;
    buffer.LoopCount = XAUDIO2_LOOP_INFINITE;

    pBgmSourceVoice->SubmitSourceBuffer(&buffer);
    pBgmSourceVoice->Start(0);
}

void USoundManager::StopBgm()
{
    if (pBgmSourceVoice)
    {
        pBgmSourceVoice->Stop(0);
        pBgmSourceVoice->DestroyVoice();
        pBgmSourceVoice = nullptr;
    }
}


HRESULT USoundManager::FindChunk(HANDLE hFile, DWORD fourcc, DWORD& dwChunkSize, DWORD& dwChunkDataPosition)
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
HRESULT USoundManager::ReadChunkData(HANDLE hFile, void* buffer, DWORD buffersize, DWORD bufferoffset)
{
    HRESULT hr = S_OK;
    if (INVALID_SET_FILE_POINTER == SetFilePointer(hFile, bufferoffset, NULL, FILE_BEGIN))
        return HRESULT_FROM_WIN32(GetLastError());
    DWORD dwRead;
    if (0 == ReadFile(hFile, buffer, buffersize, &dwRead, NULL))
        hr = HRESULT_FROM_WIN32(GetLastError());
    return hr;
}