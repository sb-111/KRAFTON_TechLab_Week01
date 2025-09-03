#pragma once
#include "UProjectile.h"
class UFlowerShieldProjectile : public UProjectile
{
private:
	float currentTime = 0.0f;
	float deleteTime = 5.0f;
	UGameObject* owner;
public:
	UFlowerShieldProjectile(EProjectileType type, FVector startPos, FVector rotation, FVector scale, FVector velocity, float maxBounces = 0, bool bounce = false)
		: UProjectile(type, startPos, rotation, scale, velocity, maxBounces, bounce) {}

	virtual void BeginPlay() override;
	void Update(float deltaTime) override;
	void OnCollision(UGameObject* other) override;
	void SetOwner(UGameObject* newOwner) { owner = newOwner; }
};