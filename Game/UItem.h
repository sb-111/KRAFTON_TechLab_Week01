#pragma once
#include "UGameObject.h"

enum class EItemType
{
	FlowerShield,
	BeeMisile,
	BabyBug,
	BeanBug
};

class UItem : public UGameObject 
{
private:
	EItemType ItemType;
	float LifeTime;
	float MaxLifeTime;
public:
	UItem(EItemType itemType, FVector location, FVector rotation, FVector velocity, FVector scale = { 1.0f, 1.0f, 1.0f }) :
		ItemType(itemType), LifeTime(0), MaxLifeTime(10.0f), UGameObject(location, rotation, velocity, scale){}
	virtual ~UItem(){}
	virtual void BeginPlay() override;
	virtual void OnCollision(UGameObject* other);
	virtual void Update(float deltaTime);
	EItemType GetItemType();
	void SetItemType(EItemType newType) { ItemType = newType; }
};