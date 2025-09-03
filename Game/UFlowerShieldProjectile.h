#pragma once
#include "UProjectile.h"
class UFlowerShieldProjectile : public UProjectile
{
public:
	UFlowerShieldProjectile(EProjectileType type, FVector startPos, FVector rotation, FVector scale, FVector velocity, float maxBounces = 0, bool bounce = false)
		: UProjectile(type, startPos, rotation, scale, velocity, maxBounces, bounce) {}

	void Update(float deltaTime) override;
	void OnCollision(UGameObject* other) override;
};