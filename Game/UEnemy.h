#pragma once
#include "UGameObject.h"

class UEnemy : public UGameObject
{
public:
	UEnemy(FVector location, FVector velocity, FVector rotation = {0.0f, 0.0f, 0.0f})
		: UGameObject(location, rotation, velocity) {}

	virtual void BeginPlay() override;
	virtual void OnCollision(UGameObject* other) override;
	virtual void Update(float deltaTime) override;

private:

};
