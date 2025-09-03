#include "UProjectile.h"
#include "UEnemy.h"
void UProjectile::OnCollision(UGameObject* other)
{
	if (typeid(*other) == typeid(UEnemy)) {
		delete other;
	}
}

