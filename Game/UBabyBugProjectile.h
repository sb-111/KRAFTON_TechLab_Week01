#pragma once
#include "UProjectile.h"
class UBabyBugProjectile: public UProjectile
{
private:
	float currentTime = 0.f;
	float departTime;
	UGameObject* owner;
	bool bIsFirstTime = false;

public:
	UBabyBugProjectile(EProjectileType type, UGameObject* owner, FVector startPos, FVector rotation, FVector scale, FVector velocity, float departTime, float maxBounces = 0, bool bounce = false)
		: owner(owner), departTime(departTime), UProjectile(type, startPos, rotation, scale, velocity, maxBounces, bounce) {}
	void Update(float deltaTime) override;
	void OnCollision(UGameObject* other) override;
	void Render(URenderer* renderer, ID3D11Buffer* vertexBuffer, UINT numVertices) override;
};