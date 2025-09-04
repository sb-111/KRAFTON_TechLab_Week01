#pragma once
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
#include <xaudio2.h>
#include <windows.h>
#include <fstream>
#include <tchar.h>
#include <unordered_map>
struct FSound
{
    WAVEFORMATEX wfx;
    std::vector<BYTE> audioData;
};
class USoundManager {
public:
    static USoundManager& Instance()
    {
        static USoundManager inst;
        return inst;
    }

    bool Initialize();
    bool LoadSound(const TCHAR* filename, const std::string& key);
    void Release();

    void PlaySfx(const std::string& key);
    void PlayBgm(const std::string& key);
    void StopBgm();

    HRESULT FindChunk(HANDLE hFile, DWORD fourcc, DWORD& dwChunkSize, DWORD& dwChunkDataPosition);
    HRESULT ReadChunkData(HANDLE hFile, void* buffer, DWORD buffersize, DWORD bufferoffset);
private:
    USoundManager();
    ~USoundManager();

    IXAudio2* pXAudio2;
    IXAudio2MasteringVoice* pMasterVoice;
    std::unordered_map<std::string, FSound> soundBank;

    IXAudio2SourceVoice* pBgmSourceVoice;

    WAVEFORMATEXTENSIBLE wfx = { 0 };
    XAUDIO2_BUFFER buffer = { 0 };
    const TCHAR* FilePath = _T("BGM.wav");
};