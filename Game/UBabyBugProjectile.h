#pragma once
#include "UProjectile.h"
class UBabyBugProjectile: public UProjectile
{
private:
	float currentTime = 0.f;
	float departTime = 0.f;
	UGameObject* owner = nullptr;
	bool bIsFirstTime = false;

public:
	UBabyBugProjectile(EProjectileType type,FVector startPos, FVector rotation, FVector scale, FVector velocity, float maxBounces = 0, bool bounce = false)
		: UProjectile(type, startPos, rotation, scale, velocity, maxBounces, bounce) {}
	virtual void BeginPlay() override;
	void Update(float deltaTime) override;
	void OnCollision(UGameObject* other) override;
	void Render(URenderer* renderer, ID3D11Buffer* vertexBuffer, UINT numVertices) override;
	void SetOwner(UGameObject* newOwner) { owner = newOwner; }
	void SetDepartTime(float time) { departTime = time; }
	void SetCurrentTime(float time) { currentTime = time; }
};