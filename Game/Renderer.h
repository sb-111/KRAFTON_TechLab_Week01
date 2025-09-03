#pragma once
#include "pch.h"

class URenderer
{
public:
    // Direct3D 11 장치(Device)와 장치 컨텍스트(Device Context) 및 스왑 체인(Swap Chain)을 관리하기 위한 포인터들
    ID3D11Device* Device = nullptr; // GPU와 통신하기 위한 Direct3D 장치
    ID3D11DeviceContext* DeviceContext = nullptr; // GPU 명령 실행을 담당하는 컨텍스트
    IDXGISwapChain* SwapChain = nullptr; // 프레임 버퍼를 교체하는 데 사용되는 스왑 체인

    // 렌더링에 필요한 리소스 및 상태를 관리하기 위한 변수들
    ID3D11Texture2D* FrameBuffer = nullptr; // 화면 출력용 텍스처
    ID3D11RenderTargetView* FrameBufferRTV = nullptr; // 텍스처를 렌더 타겟으로 사용하는 뷰
    ID3D11RasterizerState* RasterizerState = nullptr; // 래스터라이저 상태(컬링, 채우기 모드 등 정의)
    ID3D11Buffer* ConstantBuffer = nullptr; // 쉐이더에 데이터를 전달하기 위한 상수 버퍼

    FLOAT ClearColor[4] = { 0.025f, 0.025f, 0.025f, 1.0f }; // 화면을 초기화(clear)할 때 사용할 색상 (RGBA)
    D3D11_VIEWPORT ViewportInfo; // 렌더링 영역을 정의하는 뷰포트 정보

    ID3D11VertexShader* SimpleVertexShader;
    ID3D11PixelShader* SimplePixelShader;
    ID3D11InputLayout* SimpleInputLayout;
    unsigned int Stride;

    ID3D11BlendState* BlendState = nullptr;

    ID3D11ShaderResourceView* TestTextureView;
    ID3D11SamplerState* SamplerState = nullptr;

    struct FConstants
    {
        FVector Offset;
        float Scale;
    };

    struct FConstantWorld
    {
        DirectX::XMMATRIX WorldMatrix;
        float UVOffset;
        float padding[3];              // 12바이트 패딩 (합쳐서 16바이트)
    };

    std::map<std::string, ID3D11ShaderResourceView*> Textures;
public:
    // 렌더러 초기화 함수
    void Create(HWND hWindow);

    // Direct3D 장치 및 스왑 체인을 생성하는 함수
    void CreateDeviceAndSwapChain(HWND hWindow);

    // Direct3D 장치 및 스왑 체인을 해제하는 함수
    void ReleaseDeviceAndSwapChain();

    // 프레임 버퍼를 생성하는 함수
    void CreateFrameBuffer();

    // 프레임 버퍼를 해제하는 함수
    void ReleaseFrameBuffer();

    // 래스터라이저 상태를 생성하는 함수
    void CreateRasterizerState();

    // 래스터라이저 상태를 해제하는 함수
    void ReleaseRasterizerState();

    // 렌더러에 사용된 모든 리소스를 해제하는 함수
    void Release();

    // 스왑 체인의 백 버퍼와 프론트 버퍼를 교체하여 화면에 출력
    void SwapBuffer();

    void CreateShader();

    void ReleaseShader();

    void Prepare();

    void PrepareShader();

    void RenderPrimitive(ID3D11Buffer* pBuffer, UINT numVertices);

    ID3D11Buffer* CreateVertexBuffer(FVertexSimple* vertices, UINT byteWidth);
    ID3D11Buffer* CreateVertexBuffer(FVertexTexture* vertices, UINT byteWidth);

    void ReleaseVertexBuffer(ID3D11Buffer* vertexBuffer);

    void CreateConstantBuffer();

    void ReleaseConstantBuffer();

    void UpdateConstant(FVector Offset, float Scale = 1.0f);

    void UpdateConstant(DirectX::XMMATRIX WorldMatrix, float UVOffset = 0.f);

    void CreateDefaultTextrues();

    HRESULT CreateTextureFromFile(ID3D11Device* device, const std::wstring& filePath, ID3D11ShaderResourceView** ppSRV);

    void ReleaseTextures();

    void UpdateTexture(ID3D11ShaderResourceView* Texture);

    void UpdateShader(class UShader* shader);
};