#include "UEnemy.h"
#include "UResourceManager.h"

void UEnemy::BeginPlay()
{
    Texture = UResourceManager::Instance().GetTextures(L"Enemy");
    Mesh = UResourceManager::Instance().GetMesh(L"Cube");
    Shader = UResourceManager::Instance().GetShader(L"Default");
}

void UEnemy::OnCollision(UGameObject* other)
{
}

void UEnemy::Update(float deltaTime)
{
    Location.x += Velocity.x * deltaTime;
    Location.y += Velocity.y * deltaTime;
    Location.z += Velocity.z * deltaTime;
}
