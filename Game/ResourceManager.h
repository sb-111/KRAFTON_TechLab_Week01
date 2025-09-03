#pragma once
#include "pch.h"

class UMesh;
class UShader;

class UResourceManager
{
public:
    static UResourceManager& Instance() {
        static UResourceManager inst;
        return inst;
    }
    ~UResourceManager();

    void Initialize(ID3D11Device* device);

    ID3D11ShaderResourceView* GetTextures(const std::wstring& Name);
    void LoadTextures(const std::wstring&);
    UMesh* GetMesh(const std::wstring& Name);
    UShader* GetShader(const std::wstring& Name);
    
private:
    UResourceManager() = default;

    void CreateDefaultTextures();
    //ID3D11ShaderResourceView
    void CreateDefaultMesh();
    //vertexBuffer, Stride
    void CreateDefaultShader();
    //vertex, pixel Shader, inputlayout

    std::map<std::wstring, ID3D11ShaderResourceView*> Textures;
    std::map<std::wstring, UMesh*> Meshs;
    std::map<std::wstring, UShader*> Shaders;

    ID3D11Device* Device;
};

