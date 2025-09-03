#pragma once

class ID3D11VertexShader;
class ID3D11PixelShader;
class ID3D11InputLayout;
class ID3D11Device;

class UShader
{
public:
    UShader(ID3D11Device* device);
    void Create(const std::wstring& path, std::vector<D3D11_INPUT_ELEMENT_DESC> layout, unsigned int stride);

private:
    ID3D11Device* Device;

    ID3D11VertexShader* VertexShader;
    ID3D11PixelShader* PixelShader;
    ID3D11InputLayout* InputLayout;

    unsigned int Stride;
};

