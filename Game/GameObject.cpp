#include "GameObject.h"

// sphere 가정
bool UGameObject::CheckCollision(UGameObject* other)
{

    if (!other) return false;

    // 두 공 중심 사이의 거리 계산 
    float dx = this->Location.x - other->Location.x;
    float dy = this->Location.y - other->Location.y;
    float dz = this->Location.z - other->Location.z;
    float distance = static_cast<float>(sqrt(dx * dx + dy * dy + dz * dz));

    // 반지름의 합과 비교
    float radiusSum = (this->Scale.x + other->Scale.x) / 2;

    return distance < radiusSum;
}

void UGameObject::Render(URenderer* renderer, ID3D11Buffer* vertexBuffer, UINT numVertices)
{
    renderer->UpdateConstant(this->WorldMatrix);
    renderer->UpdateTexture(Texture);
    renderer->RenderPrimitive(vertexBuffer, numVertices);
}

void UGameObject::CalculateWorldMatrix()
{
	DirectX::XMMATRIX matScale = DirectX::XMMatrixScaling(Scale.x, Scale.y, Scale.z);
    DirectX::XMMATRIX matRotation = DirectX::XMMatrixRotationRollPitchYaw(
        DirectX::XMConvertToRadians(Rotation.x),
        DirectX::XMConvertToRadians(Rotation.y),
        DirectX::XMConvertToRadians(Rotation.z)
    ); 
    DirectX::XMMATRIX matTranslation = DirectX::XMMatrixTranslation(Location.x, Location.y, Location.z);

	WorldMatrix = matScale * matRotation * matTranslation;
}
