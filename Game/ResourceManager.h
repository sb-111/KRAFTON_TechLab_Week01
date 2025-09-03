#pragma once
#include "pch.h"

class UResourceManager
{
public:
    static UResourceManager& Instance() {
        static UResourceManager inst;
        return inst;
    }

    void Initialize(ID3D11Device* device);

    ID3D11ShaderResourceView* GetTextures(const std::wstring& Name);
    void LoadTextures(const std::wstring&);

private:
    UResourceManager() = default;

    void CreateDefaultResources();
    void CreateDefaultTextures();

    std::map<std::wstring, ID3D11ShaderResourceView*> Textures;

    ID3D11Device* Device;
};

