#pragma once
#include "GameObject.h"
class Player : public UGameObject {
private:

public:
	virtual void OnCollision(UGameObject* other);
	virtual void Update(float deltaTime);
};