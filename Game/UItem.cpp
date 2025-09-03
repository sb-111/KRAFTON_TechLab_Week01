#include "UItem.h"
#include "UPlayer.h"
#include "UProjectile.h"
#include "UFlowerShieldProjectile.h"
#include "UBeeMisileProjectile.h"
#include "UBabyBugProjectile.h"
#include "UBeanBugProjectile.h"
void UItem::OnCollision(UGameObject* other)
{
	if (typeid(*other) != typeid(UPlayer)) return;
	switch (this->ItemType)
	{
	case EItemType::FlowerShield:
		//UGameObject* flowerShieldProjectile = new UFlowerShieldProjectile(EProjectileType::FlowerShieldProjectile, {1.0f,1.0f,1.0f},)
		break;
	case EItemType::BeeMisile:
		break;
	case EItemType::BabyBug:
		break;
	case EItemType::BeanBug:
		break;
	default:
		break;
	}


	bIsAlive = false;
	//delete this;
	/*if (this->CheckCollision(other)) 
	{
		delete this;
	}*/
}

void UItem::Update(float deltaTime)
{
	this->Location.x += this->Velocity.x * deltaTime;
	this->Location.y += this->Velocity.y * deltaTime;
	if (this->Location.x > 1.0f - this->Scale.x)
	{
		this->Velocity.x *= -1.0f;
	}
	if (this->Location.x < -1.0f + this->Scale.x) 
	{
		this->Velocity.x *= -1.0f;
	}
	if (this->Location.y > 1.0f - this->Scale.y)
	{
		this->Velocity.y *= -1.0f;
	}
	if (this->Location.y < -1.0f + this->Scale.y)
	{
		this->Velocity.y *= -1.0f;
	}
}

EItemType UItem::GetItemType()
{
	return ItemType;
}
