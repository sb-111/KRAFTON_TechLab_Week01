#include "UBackGround.h"

void UBackGround::Update(float deltaTime)
{
    UVOffset += (deltaTime * 0.1f);

    CalculateWorldMatrix();
}

void UBackGround::Render(URenderer* renderer, ID3D11Buffer* vertexBuffer, UINT numVertices)
{
    renderer->UpdateConstant(this->WorldMatrix, UVOffset);
    renderer->UpdateTexture(Texture);
    renderer->RenderPrimitive(vertexBuffer, numVertices);
}
