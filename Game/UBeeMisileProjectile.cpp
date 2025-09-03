#include "UBeeMisileProjectile.h"
#include "UEnemy.h"
void UBeeMisileProjectile::Update(float deltaTime)
{
    Location.x += Velocity.x * deltaTime;
    Location.y += Velocity.y * deltaTime;
    Location.z += Velocity.z * deltaTime;
}

void UBeeMisileProjectile::OnCollision(UGameObject* other)
{
	// UEnemy와 충돌 -> UEnemy 삭제 예약
	if (typeid(*other) == typeid(UEnemy))
	{
		other->bIsAlive = false;
	}
}
