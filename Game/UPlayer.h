#pragma once
#include "GameObject.h"
class UPlayer : public UGameObject {
private:

public:
	UPlayer(FVector location, FVector rotation, FVector scale = { 1.0f, 1.0f, 1.0f }, FVector velocity = {0.0f,0.0f,0.0f})
		:UGameObject(location, rotation, velocity, scale) { }

	virtual void OnCollision(UGameObject* other) override;
	virtual void Update(float deltaTime) override;
};