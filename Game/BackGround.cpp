#include "BackGround.h"

void UBackGround::Update(float deltaTime)
{
    DeltaTime = deltaTime;
}

void UBackGround::Render(URenderer* renderer, ID3D11Buffer* vertexBuffer, UINT numVertices)
{
    if (!Texture)
    {
        Texture = renderer->Textures["Map"];
    }
    renderer->UpdateConstant(this->WorldMatrix, DeltaTime);
    renderer->UpdateTexture(Texture);
    renderer->RenderPrimitive(vertexBuffer, numVertices);
}
