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
	EProjectileType type;

protected:
	bool bShouldBounce;
	int BounceCount;
	int MaxBounces;
	float rotationSpeed;

public: 
	UProjectile(EProjectileType type, FVector startPos, FVector rotation, FVector scale, FVector velocity, float maxBounces = 0, bool bounce = false)
		:type(type), bShouldBounce(bounce), BounceCount(0), MaxBounces(maxBounces), rotationSpeed(300.0f), UGameObject(startPos, rotation, velocity, scale)
	{
	}
	virtual ~UProjectile() {}
	virtual void Update(float deltaTime) {}
	virtual void OnCollision(UGameObject* other){}
	virtual void HandleWallBounce() {}

	bool GetShouldBounce() { return bShouldBounce; }
	void SetShouldBounce(bool shouldBounce) { bShouldBounce = shouldBounce; }
	EProjectileType GetProjectileType() { return type; }
	void SetProjectileType(EProjectileType newType) { type = newType; }
};