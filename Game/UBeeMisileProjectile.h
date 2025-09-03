#pragma once
#include "UProjectile.h"
class UBeeMisileProjectile : public UProjectile
{
public:
	UBeeMisileProjectile(EProjectileType type, FVector startPos, FVector rotation, FVector scale, FVector velocity, float maxBounces = 0, bool bounce = false)
		: UProjectile(type, startPos, rotation, scale, velocity, maxBounces, bounce) {
	}
	virtual void BeginPlay() override;
	 void Update(float deltaTime) override;
	 void OnCollision(UGameObject* other) override;
};