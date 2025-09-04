#include "UItem.h"
#include "UGameManager.h"
#include "UPlayer.h"

void UItem::OnCollision(UGameObject* other)
{
	if (typeid(*other) != typeid(UPlayer)) return;

	bIsAlive = false;
}

void UItem::Update(float deltaTime)
{
	this->Location.x += this->Velocity.x * deltaTime;
	this->Location.y += this->Velocity.y * deltaTime;
	if (this->Location.x > 1.0f - this->Scale.x)
	{
		this->Location.x = 1.0f - this->Scale.x;
		this->Velocity.x *= -1.0f;
	}
	if (this->Location.x < -1.0f + this->Scale.x) 
	{
		this->Location.x = -1.0f + this->Scale.x;
		this->Velocity.x *= -1.0f;
	}
	if (this->Location.y > 1.0f - this->Scale.y)
	{
		this->Location.y = 1.0f - this->Scale.y;
		this->Velocity.y *= -1.0f;
	}
	if (this->Location.y < -1.0f + this->Scale.y)
	{
		this->Location.y = -1.0f + this->Scale.y;
		this->Velocity.y *= -1.0f;
	}
}

EItemType UItem::GetItemType()
{
	return ItemType;
}
