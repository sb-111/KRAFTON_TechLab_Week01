#include "UBeeMisileProjectile.h"

void UBeeMisileProjectile::Update(float deltaTime)
{
    Location.x += Velocity.x * deltaTime;
    Location.y += Velocity.y * deltaTime;
    Location.z += Velocity.z * deltaTime;
}

void UBeeMisileProjectile::OnCollision(UGameObject* other)
{
}
