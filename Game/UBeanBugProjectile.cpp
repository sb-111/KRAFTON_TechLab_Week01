#include "UBeanBugProjectile.h"
#include "UEnemy.h"
#include "UTimeManager.h"
#include "USoundManager.h"

void UBeanBugProjectile::Update(float deltaTime)
{
	currentTime += UTimeManager::Instance().GetDeltaTime();

	if (currentTime >= deleteTime) 
	{
		this->bIsAlive = false;
		return;
	}
	if (BounceCount > MaxBounces)
	{
		this->bIsAlive = false;
		return;
	}
	this->Location.x += this->Velocity.x * deltaTime;
	this->Location.y += this->Velocity.y * deltaTime;
	if (this->bShouldBounce)
	{
		if (this->Location.x > 1.0f - this->Scale.x)
		{
			USoundManager::Instance().PlaySfx("beanbug_wall_collision");
			this->Location.x = 1.0f - this->Scale.x;
			this->Velocity.x *= -1.0f;
			BounceCount++;
		}
		if (this->Location.x < -1.0f + this->Scale.x)
		{
			USoundManager::Instance().PlaySfx("beanbug_wall_collision");
			this->Location.x = -1.0f + this->Scale.x;
			this->Velocity.x *= -1.0f;
			BounceCount++;
		}
		if (this->Location.y > 1.0f - this->Scale.y)
		{
			USoundManager::Instance().PlaySfx("beanbug_wall_collision");
			this->Location.y = 1.0f - this->Scale.y;
			this->Velocity.y *= -1.0f;
			BounceCount++;
		}
		if (this->Location.y < -1.0f + this->Scale.y)
		{
			USoundManager::Instance().PlaySfx("beanbug_wall_collision");
			this->Location.y = -1.0f + this->Scale.y;
			this->Velocity.y *= -1.0f;
			BounceCount++;
		}
	}

	this->Rotation.z += this->rotationSpeed * deltaTime;
}

void UBeanBugProjectile::OnCollision(UGameObject* other)
{
	// UEnemy와 충돌 -> UEnemy 삭제 예약
	if (typeid(*other) == typeid(UEnemy))
	{
		other->bIsAlive = false;
	}
}
