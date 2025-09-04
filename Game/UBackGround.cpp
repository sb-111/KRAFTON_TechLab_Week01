#include "UBackGround.h"
#include "UResourceManager.h"
#include "UMesh.h"
#include "UShader.h"

void UBackGround::BeginPlay()
{
    Texture = UResourceManager::Instance().GetTextures(L"MainMenu");
    Mesh = UResourceManager::Instance().GetMesh(L"Cube");
    Shader = UResourceManager::Instance().GetShader(L"Default");
}

void UBackGround::Update(float deltaTime)
{
    UVOffset += (deltaTime * 0.1f);

    CalculateWorldMatrix();
}

void UBackGround::Render(URenderer* renderer, ID3D11Buffer* vertexBuffer, UINT numVertices)
{
    renderer->UpdateShader(Shader);
    renderer->UpdateConstant(this->WorldMatrix, UVOffset);
    if (!Texture)
        return;
    renderer->UpdateTexture(Texture);
    if (!Mesh)
        return;
    renderer->RenderPrimitive(Mesh->GetBuffer(), Mesh->GetNumVertices(), Shader->GetStride());
}
