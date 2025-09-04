#include "pch.h"
#include "UShader.h"

UShader::UShader(ID3D11Device* device): Device(device) {}

void UShader::Create(const std::wstring& path, std::vector<D3D11_INPUT_ELEMENT_DESC> layout, unsigned int stride)
{
    ID3DBlob* vertexshaderCSO;
    ID3DBlob* pixelshaderCSO;

    D3DCompileFromFile(path.c_str(), nullptr, nullptr, "mainVS", "vs_5_0", 0, 0, &vertexshaderCSO, nullptr);

    Device->CreateVertexShader(vertexshaderCSO->GetBufferPointer(), vertexshaderCSO->GetBufferSize(), nullptr, &VertexShader);

    D3DCompileFromFile(path.c_str(), nullptr, nullptr, "mainPS", "ps_5_0", 0, 0, &pixelshaderCSO, nullptr);

    Device->CreatePixelShader(pixelshaderCSO->GetBufferPointer(), pixelshaderCSO->GetBufferSize(), nullptr, &PixelShader);

    Device->CreateInputLayout(layout.data(), layout.size(), vertexshaderCSO->GetBufferPointer(), vertexshaderCSO->GetBufferSize(), &InputLayout);

    Stride = stride;

    vertexshaderCSO->Release();
    pixelshaderCSO->Release();
}

void UShader::Release()
{
    VertexShader->Release();
    PixelShader->Release();
    InputLayout->Release();
}
