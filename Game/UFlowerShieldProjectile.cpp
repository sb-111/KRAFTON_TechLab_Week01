#include "UFlowerShieldProjectile.h"
#include "UTimeManager.h"
#include "UEnemy.h"
#include "UPlayer.h"

void UFlowerShieldProjectile::Update(float deltaTime)
{
	currentTime += UTimeManager::Instance().GetDeltaTime();
	// 시간 경과 시
	if (currentTime >= deleteTime)
	{
		this->bIsAlive = false; // Projectile 삭제 예약
		dynamic_cast<UPlayer*>(this->owner)->SetInvulnerable(false); // 플레이어 무적 해제 
		return;
	}
	// 쉴드는 플레이어와 동일 좌표
	this->Location.x = this->owner->Location.x;
	this->Location.y = this->owner->Location.y;
	// z축 회전
	this->Rotation.z += this->rotationSpeed * deltaTime;

}

void UFlowerShieldProjectile::OnCollision(UGameObject* other)
{
	// Enemy와 충돌 시 Enemy 삭제 예약
	if (typeid(*other) == typeid(UEnemy))
	{
		other->bIsAlive = false;
	}
}
