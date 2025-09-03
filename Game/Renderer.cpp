#include "Renderer.h"
#include "Shader.h"

void URenderer::Create(HWND hWindow)
{
    // Direct3D 장치 및 스왑 체인 생성f
    CreateDeviceAndSwapChain(hWindow);

    // 프레임 버퍼 생성
    CreateFrameBuffer();

    // 래스터라이저 상태 생성
    CreateRasterizerState();

    // 깊이 스텐실 버퍼 및 블렌드 상태는 이 코드에서는 다루지 않음
    // 블렌딩 상태 생성 (기존 래스터라이저 상태 생성 다음에)
    D3D11_BLEND_DESC blendDesc = {};
    blendDesc.RenderTarget[0].BlendEnable = TRUE;
    blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
    blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
    blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
    blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
    blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

    Device->CreateBlendState(&blendDesc, &BlendState);

    //샘플러 상태 생성
    D3D11_SAMPLER_DESC sampDesc = {};
    sampDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sampDesc.AddressU = D3D11_TEXTURE_ADDRESS_BORDER;
    sampDesc.AddressV = D3D11_TEXTURE_ADDRESS_BORDER;
    sampDesc.AddressW = D3D11_TEXTURE_ADDRESS_BORDER;
    sampDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
    sampDesc.MinLOD = 0;
    sampDesc.MaxLOD = D3D11_FLOAT32_MAX;

    Device->CreateSamplerState(&sampDesc, &SamplerState);
}

void URenderer::CreateDeviceAndSwapChain(HWND hWindow)
{
    // 지원하는 Direct3D 기능 레벨을 정의
    D3D_FEATURE_LEVEL featurelevels[] = { D3D_FEATURE_LEVEL_11_0 };

    // 스왑 체인 설정 구조체 초기화
    DXGI_SWAP_CHAIN_DESC swapchaindesc = {};
    swapchaindesc.BufferDesc.Width = 0; // 창 크기에 맞게 자동으로 설정
    swapchaindesc.BufferDesc.Height = 0; // 창 크기에 맞게 자동으로 설정
    swapchaindesc.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM; // 색상 포맷
    swapchaindesc.SampleDesc.Count = 1; // 멀티 샘플링 비활성화
    swapchaindesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT; // 렌더 타겟으로 사용
    swapchaindesc.BufferCount = 2; // 더블 버퍼링
    swapchaindesc.OutputWindow = hWindow; // 렌더링할 창 핸들
    swapchaindesc.Windowed = TRUE; // 창 모드
    swapchaindesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD; // 스왑 방식

    // Direct3D 장치와 스왑 체인을 생성
    D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
        D3D11_CREATE_DEVICE_BGRA_SUPPORT | D3D11_CREATE_DEVICE_DEBUG,
        featurelevels, ARRAYSIZE(featurelevels), D3D11_SDK_VERSION,
        &swapchaindesc, &SwapChain, &Device, nullptr, &DeviceContext);

    // 생성된 스왑 체인의 정보 가져오기
    SwapChain->GetDesc(&swapchaindesc);

    // 뷰포트 정보 설정
    ViewportInfo = { 0.0f, 0.0f, (float)swapchaindesc.BufferDesc.Width, (float)swapchaindesc.BufferDesc.Height, 0.0f, 1.0f };
}

void URenderer::ReleaseDeviceAndSwapChain()
{
    if (DeviceContext)
    {
        DeviceContext->Flush(); // 남아있는 GPU 명령 실행
    }

    if (SwapChain)
    {
        SwapChain->Release();
        SwapChain = nullptr;
    }

    if (Device)
    {
        Device->Release();
        Device = nullptr;
    }

    if (DeviceContext)
    {
        DeviceContext->Release();
        DeviceContext = nullptr;
    }
}

void URenderer::CreateFrameBuffer()
{
    // 스왑 체인으로부터 백 버퍼 텍스처 가져오기
    SwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&FrameBuffer);

    // 렌더 타겟 뷰 생성
    D3D11_RENDER_TARGET_VIEW_DESC framebufferRTVdesc = {};
    framebufferRTVdesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM_SRGB; // 색상 포맷
    framebufferRTVdesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D; // 2D 텍스처

    Device->CreateRenderTargetView(FrameBuffer, &framebufferRTVdesc, &FrameBufferRTV);
}

void URenderer::ReleaseFrameBuffer()
{
    if (FrameBuffer)
    {
        FrameBuffer->Release();
        FrameBuffer = nullptr;
    }

    if (FrameBufferRTV)
    {
        FrameBufferRTV->Release();
        FrameBufferRTV = nullptr;
    }
}

void URenderer::CreateRasterizerState()
{
    D3D11_RASTERIZER_DESC rasterizerdesc = {};
    rasterizerdesc.FillMode = D3D11_FILL_SOLID; // 채우기 모드
    rasterizerdesc.CullMode = D3D11_CULL_BACK; // 백 페이스 컬링

    Device->CreateRasterizerState(&rasterizerdesc, &RasterizerState);
}

void URenderer::ReleaseRasterizerState()
{
    if (RasterizerState)
    {
        RasterizerState->Release();
        RasterizerState = nullptr;
    }
}

void URenderer::Release()
{
    RasterizerState->Release();

    // 렌더 타겟을 초기화
    DeviceContext->OMSetRenderTargets(0, nullptr, nullptr);

    ReleaseFrameBuffer();
    ReleaseDeviceAndSwapChain();
}

void URenderer::SwapBuffer()
{
    SwapChain->Present(1, 0); // 1: VSync 활성화
}

void URenderer::CreateShader()
{
    ID3DBlob* vertexshaderCSO;
    ID3DBlob* pixelshaderCSO;

    D3DCompileFromFile(L"ShaderW1.hlsl", nullptr, nullptr, "mainVS", "vs_5_0", 0, 0, &vertexshaderCSO, nullptr);

    Device->CreateVertexShader(vertexshaderCSO->GetBufferPointer(), vertexshaderCSO->GetBufferSize(), nullptr, &SimpleVertexShader);

    D3DCompileFromFile(L"ShaderW1.hlsl", nullptr, nullptr, "mainPS", "ps_5_0", 0, 0, &pixelshaderCSO, nullptr);

    Device->CreatePixelShader(pixelshaderCSO->GetBufferPointer(), pixelshaderCSO->GetBufferSize(), nullptr, &SimplePixelShader);

    D3D11_INPUT_ELEMENT_DESC layout[] =
    {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        //{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
    };

    Device->CreateInputLayout(layout, ARRAYSIZE(layout), vertexshaderCSO->GetBufferPointer(), vertexshaderCSO->GetBufferSize(), &SimpleInputLayout);

    Stride = sizeof(FVertexTexture);

    vertexshaderCSO->Release();
    pixelshaderCSO->Release();
}

void URenderer::ReleaseShader()
{
    if (SimpleInputLayout)
    {
        SimpleInputLayout->Release();
        SimpleInputLayout = nullptr;
    }

    if (SimplePixelShader)
    {
        SimplePixelShader->Release();
        SimplePixelShader = nullptr;
    }

    if (SimpleVertexShader)
    {
        SimpleVertexShader->Release();
        SimpleVertexShader = nullptr;
    }
}

void URenderer::Prepare()
{
    DeviceContext->ClearRenderTargetView(FrameBufferRTV, ClearColor);

    DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    DeviceContext->RSSetViewports(1, &ViewportInfo);
    DeviceContext->RSSetState(RasterizerState);

    DeviceContext->OMSetRenderTargets(1, &FrameBufferRTV, nullptr);
    DeviceContext->OMSetBlendState(BlendState, nullptr, 0xffffffff);
}

void URenderer::PrepareShader()
{
    // 버텍스 쉐이더에 상수 버퍼를 설정합니다.
    if (ConstantBuffer)
    {
        DeviceContext->VSSetConstantBuffers(0, 1, &ConstantBuffer);
        DeviceContext->PSSetConstantBuffers(0, 1, &ConstantBuffer);
    }

    // 픽셀 셰이더에 샘플러를 설정합니다.
    if (SamplerState)
    {
        DeviceContext->PSSetSamplers(0, 1, &SamplerState);
    }
}

void URenderer::RenderPrimitive(ID3D11Buffer* pBuffer, UINT numVertices)
{
    UINT offset = 0;
    DeviceContext->IASetVertexBuffers(0, 1, &pBuffer, &Stride, &offset);

    DeviceContext->Draw(numVertices, 0);
}

ID3D11Buffer* URenderer::CreateVertexBuffer(FVertexSimple* vertices, UINT byteWidth)
{
    // 2. Create a vertex buffer
    D3D11_BUFFER_DESC vertexbufferdesc = {};
    vertexbufferdesc.ByteWidth = byteWidth;
    vertexbufferdesc.Usage = D3D11_USAGE_IMMUTABLE; // will never be updated 
    vertexbufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA vertexbufferSRD = { vertices };

    ID3D11Buffer* vertexBuffer;

    Device->CreateBuffer(&vertexbufferdesc, &vertexbufferSRD, &vertexBuffer);

    //Should Remove
    CreateDefaultTextrues();
    return vertexBuffer;
}

ID3D11Buffer* URenderer::CreateVertexBuffer(FVertexTexture* vertices, UINT byteWidth)
{
    D3D11_BUFFER_DESC vertexbufferdesc = {};
    vertexbufferdesc.ByteWidth = byteWidth;
    vertexbufferdesc.Usage = D3D11_USAGE_IMMUTABLE; // will never be updated 
    vertexbufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA vertexbufferSRD = { vertices };

    ID3D11Buffer* vertexBuffer;

    Device->CreateBuffer(&vertexbufferdesc, &vertexbufferSRD, &vertexBuffer);

    return vertexBuffer;
}

void URenderer::ReleaseVertexBuffer(ID3D11Buffer* vertexBuffer)
{
    vertexBuffer->Release();
}

void URenderer::CreateConstantBuffer()
{
    D3D11_BUFFER_DESC constantbufferdesc = {};
    constantbufferdesc.ByteWidth = sizeof(FConstantWorld) + 0xf & 0xfffffff0; // ensure constant buffer size is multiple of 16 bytes
    constantbufferdesc.Usage = D3D11_USAGE_DYNAMIC; // will be updated from CPU every frame
    constantbufferdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    constantbufferdesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

    Device->CreateBuffer(&constantbufferdesc, nullptr, &ConstantBuffer);
}

void URenderer::ReleaseConstantBuffer()
{
    if (ConstantBuffer)
    {
        ConstantBuffer->Release();
        ConstantBuffer = nullptr;
    }
}

void URenderer::UpdateConstant(FVector Offset, float Scale)
{ 
    if (ConstantBuffer)
    {
        D3D11_MAPPED_SUBRESOURCE constantbufferMSR;

        DeviceContext->Map(ConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &constantbufferMSR); // update constant buffer every frame
        FConstants* constants = (FConstants*)constantbufferMSR.pData;
        {
            constants->Offset = Offset;
            constants->Scale = Scale;
        }
        DeviceContext->Unmap(ConstantBuffer, 0);
    }
}

void URenderer::UpdateConstant(DirectX::XMMATRIX WorldMatrix, float UVOffset)
{
    if (ConstantBuffer)
    {
        D3D11_MAPPED_SUBRESOURCE constantbufferMSR;

        DeviceContext->Map(ConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &constantbufferMSR); // update constant buffer every frame
        FConstantWorld* constants = (FConstantWorld*)constantbufferMSR.pData;
        {
            constants->WorldMatrix = WorldMatrix;
            constants->UVOffset = UVOffset;
        }
        DeviceContext->Unmap(ConstantBuffer, 0);
    }
}

//Deprecated
void URenderer::CreateDefaultTextrues()
{
    ID3D11ShaderResourceView* playerTexture = nullptr;
    ID3D11ShaderResourceView* enemyTexture = nullptr;
    ID3D11ShaderResourceView* mainMenuTexture = nullptr;
    ID3D11ShaderResourceView* mapTexture = nullptr;

    ID3D11ShaderResourceView* FlowerShieldTexture = nullptr;
    ID3D11ShaderResourceView* BeeMisileTexture = nullptr;
    ID3D11ShaderResourceView* BabyBugTexture = nullptr;
    ID3D11ShaderResourceView* BeanBugTexture = nullptr;

    ID3D11ShaderResourceView* FlowerShieldProjectileTexture = nullptr;
    ID3D11ShaderResourceView* BeeMisileProjectileTexture = nullptr;
    ID3D11ShaderResourceView* BabyBugProjectileTexture = nullptr;
    ID3D11ShaderResourceView* BeanBugProjectileTexture = nullptr;


    HRESULT hr = CreateTextureFromFile(Device, L"Player.png", &playerTexture);
    if (SUCCEEDED(hr))
    {
        Textures["Player"] = playerTexture;
    }

    hr = CreateTextureFromFile(Device, L"Enemy.png", &enemyTexture);
    if (SUCCEEDED(hr))
    {
        Textures["Enemy"] = enemyTexture;
    }

    hr = CreateTextureFromFile(Device, L"MainMenu.png", &mainMenuTexture);
    if (SUCCEEDED(hr))
    {
        Textures["MainMenu"] = mainMenuTexture;
    }
    hr = CreateTextureFromFile(Device, L"Map.png", &mapTexture);
    if (SUCCEEDED(hr))
    {
        Textures["Map"] = mapTexture;
    }

    hr = CreateTextureFromFile(Device, L"FlowerShield.png", &FlowerShieldTexture);
    if (SUCCEEDED(hr))
    {
        Textures["FlowerShield"] = FlowerShieldTexture;
    }
    hr = CreateTextureFromFile(Device, L"FlowerShieldProjectile.png", &FlowerShieldProjectileTexture);
    if (SUCCEEDED(hr))
    {
        Textures["FlowerShieldProjectile"] = FlowerShieldProjectileTexture;
    }

    hr = CreateTextureFromFile(Device, L"BeeMisile.png", &BeeMisileTexture);
    if (SUCCEEDED(hr))
    {
        Textures["BeeMisile"] = BeeMisileTexture;
    }
    hr = CreateTextureFromFile(Device, L"BeeMisileProjectile.png", &BeeMisileProjectileTexture);
    if (SUCCEEDED(hr))
    {
        Textures["BeeMisileProjectile"] = BeeMisileProjectileTexture;
    }

    hr = CreateTextureFromFile(Device, L"BabyBug.png", &BabyBugTexture);
    if (SUCCEEDED(hr))
    {
        Textures["BabyBug"] = BabyBugTexture;
    }
    hr = CreateTextureFromFile(Device, L"BabyBugProjectile.png", &BabyBugProjectileTexture);
    if (SUCCEEDED(hr))
    {
        Textures["BabyBugProjectile"] = BabyBugProjectileTexture;
    }

    hr = CreateTextureFromFile(Device, L"BeanBug.png", &BeanBugTexture);
    if (SUCCEEDED(hr))
    {
        Textures["BeanBug"] = BeanBugTexture;
    }
    hr = CreateTextureFromFile(Device, L"BeanBugProjectile.png", &BeanBugProjectileTexture);
    if (SUCCEEDED(hr))
    {
        Textures["BeanBugProjectile"] = BeanBugProjectileTexture;
    }
}
HRESULT URenderer::CreateTextureFromFile(ID3D11Device* device, const std::wstring& filePath, ID3D11ShaderResourceView** ppSRV)
{
    DirectX::TexMetadata md;
    DirectX::ScratchImage img;

    HRESULT hr = DirectX::LoadFromWICFile(filePath.c_str(), DirectX::WIC_FLAGS_NONE, &md, img);
    if (FAILED(hr))
    {
        return hr;
    }
    hr = DirectX::CreateShaderResourceView(device, img.GetImages(), img.GetImageCount(), md, ppSRV);

    return hr;
}
void URenderer::ReleaseTextures()
{
    for (auto texture : Textures)
    {
        if(texture.second)
        {
            texture.second->Release();
        }
    }

    Textures.clear();
}

void URenderer::UpdateTexture(ID3D11ShaderResourceView* Texture)
{
    if (Texture)
    {
        DeviceContext->PSSetShaderResources(0, 1, &Texture);
    }
    else
    {
        DeviceContext->PSSetShaderResources(0, 1, &Textures["Player"]);
    }
}

void URenderer::UpdateShader(UShader* shader)
{
    DeviceContext->VSSetShader(shader->GetVertexShader(), nullptr, 0);
    DeviceContext->PSSetShader(shader->GetPixelShader(), nullptr, 0);
    DeviceContext->IASetInputLayout(shader->GetInputLayout());
}
