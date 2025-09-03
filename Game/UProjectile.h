#pragma once
#include "GameObject.h"
enum class EProjectileType
{
	FlowerShieldProjectile,
	BeeMisileProjectile,
	BabyBugProjectile,
	BeanBugProjectile
};
class UProjectile : public UGameObject 
{
private:
	EProjectileType Type;
protected:
	bool bShouldBounce;
	int BounceCount;
	int MaxBounces;
public: 
	UProjectile(EProjectileType type, FVector startPos, FVector rotation, FVector scale, FVector velocity, float maxBounces = 0, bool bounce = false)
		:Type(type), bShouldBounce(bounce), BounceCount(0), MaxBounces(maxBounces), UGameObject(startPos, rotation, velocity, scale)
	{
	}
	virtual ~UProjectile() {}
	virtual void Update(float deltaTime) = 0;
	virtual void OnCollision(UGameObject* other) = 0;
	virtual void HandleWallBounce() {}
	bool GetShouldBounce() { return bShouldBounce; }
};