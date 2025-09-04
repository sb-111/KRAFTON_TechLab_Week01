#include "UBeeMisileProjectile.h"
#include "UEnemy.h"
#include "UResourceManager.h"

void UBeeMisileProjectile::BeginPlay()
{
	Texture = UResourceManager::Instance().GetTextures(L"BeeMisileProjectile");
	Mesh = UResourceManager::Instance().GetMesh(L"Cube");
	Shader = UResourceManager::Instance().GetShader(L"Default");
}

void UBeeMisileProjectile::Update(float deltaTime)
{
    Location.x += Velocity.x * deltaTime;
    Location.y += Velocity.y * deltaTime;
    Location.z += Velocity.z * deltaTime;
}

void UBeeMisileProjectile::OnCollision(UGameObject* other)
{
	// UEnemy와 충돌 -> UEnemy 삭제 예약
	if (typeid(*other) == typeid(UEnemy))
	{
		other->bIsAlive = false;
	}
}
