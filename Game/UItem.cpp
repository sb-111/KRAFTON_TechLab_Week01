#include "UItem.h"

void UItem::OnCollision(UGameObject* other)
{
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

EItem UItem::GetItemType()
{
	return ItemType;
}
