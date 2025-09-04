#include "UBabyBugProjectile.h"
#include "UTimeManager.h"
#include "UResourceManager.h"
#include "USoundManager.h"
#include "UEnemy.h"

void UBabyBugProjectile::BeginPlay()
{
	Texture = UResourceManager::Instance().GetTextures(L"BabyBugProjectile");
	Mesh = UResourceManager::Instance().GetMesh(L"Cube");
	Shader = UResourceManager::Instance().GetShader(L"Default");
}

void UBabyBugProjectile::Update(float deltaTime)
{
	currentTime += UTimeManager::Instance().GetDeltaTime();

	if (currentTime < departTime)
		return;

	if (!bIsFirstTime)
	{
		USoundManager::Instance().PlaySfx("babybug_projectile");
		this->Location.x = this->owner->Location.x;
		this->Location.y = this->owner->Location.y;
		bIsFirstTime = true;
	}
	this->Location.x += this->Velocity.x * deltaTime;
	this->Location.y += this->Velocity.y * deltaTime;
}

void UBabyBugProjectile::OnCollision(UGameObject* other)
{
	if (typeid(*other) == typeid(UEnemy))
	{
		other->bIsAlive = false;
	}
}

void UBabyBugProjectile::Render(URenderer* renderer, ID3D11Buffer* vertexBuffer, UINT numVertices)
{
	if (currentTime < departTime)
		return;

	UGameObject::Render(renderer, vertexBuffer, numVertices);
}