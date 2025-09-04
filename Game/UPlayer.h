#pragma once
#include "UGameObject.h"
class UPlayer : public UGameObject {
private:
	float Speed = 1.0f;
	bool bIsinvulnerable = false;

public:
	UPlayer(FVector location, FVector rotation, FVector scale = { 1.0f, 1.0f, 1.0f }, FVector velocity = {0.0f,0.0f,0.0f})
		:UGameObject(location, rotation, velocity, scale) { }

	virtual void BeginPlay() override;
	virtual void OnCollision(UGameObject* other) override;
	virtual void Update(float deltaTime) override;
	void HandleInput(bool left, bool right, bool up, bool down, float deltaTime);
	void UpdateRotationFromVelocity();
	void SetInvulnerable(bool invulnerable);
	bool GetInvulnerable();
};