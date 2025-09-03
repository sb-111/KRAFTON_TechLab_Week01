#include "UEnemy.h"

void UEnemy::OnCollision(UGameObject* other)
{
}

void UEnemy::Update(float deltaTime)
{
    Location.x += Velocity.x * deltaTime;
    Location.y += Velocity.y * deltaTime;
    Location.z += Velocity.z * deltaTime;
}
