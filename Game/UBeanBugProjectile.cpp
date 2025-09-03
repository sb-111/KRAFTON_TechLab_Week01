#include "UBeanBugProjectile.h"
#include "TimeManager.h"
void UBeanBugProjectile::Update(float deltaTime)
{
	currentTime += UTimeManager::Instance().GetDeltaTime();
<<<<<<< HEAD
	if (currentTime > deleteTime)
=======
	if (currentTime >= deleteTime) 
>>>>>>> main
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
			this->Velocity.x *= -1.0f;
			BounceCount++;
		}
		if (this->Location.x < -1.0f + this->Scale.x)
		{
			this->Velocity.x *= -1.0f;
			BounceCount++;
		}
		if (this->Location.y > 1.0f - this->Scale.y)
		{
			this->Velocity.y *= -1.0f;
			BounceCount++;
		}
		if (this->Location.y < -1.0f + this->Scale.y)
		{
			this->Velocity.y *= -1.0f;
			BounceCount++;
		}
	}
}

void UBeanBugProjectile::OnCollision(UGameObject* other)
{
}
