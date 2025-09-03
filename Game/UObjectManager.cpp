#include "UObjectManager.h"
#include "UPlayer.h"
#include "UEnemy.h"
#include "UItem.h"
#include "UProjectile.h"
#include <cmath>

void UObjectManager::Initialize(size_t enemyPoolSize, size_t itemPoolSize, size_t projectilePoolSize)
{
	// EnemiesPool 초기화
	EnemiesPool.reserve(enemyPoolSize);
	for (size_t i = 0; i < enemyPoolSize; ++i)
	{
		auto enemy = std::make_unique<UEnemy>(FVector{ 0.f,0.f,0.f }, FVector{ 0.f,0.f,0.f });
		enemy->bIsAlive = false;
		EnemiesPool.push_back(std::move(enemy));
	}

	// ItemsPool 초기화
	ItemsPool.reserve(itemPoolSize);
	for (size_t i = 0; i < itemPoolSize; ++i)
	{
		auto it = std::make_unique<UItem>(EItemType::FlowerShield, FVector{ 0.f,0.f,0.f }, FVector{ 0.f,0.f,0.f }, FVector{ 0.f,0.f,0.f });
		it->bIsAlive = false;
		ItemsPool.push_back(std::move(it));
	}

	// ProjectilesPool 초기화
	ProjectilesPool.reserve(projectilePoolSize);
	for (size_t i = 0; i < projectilePoolSize; ++i)
	{
		auto it = std::make_unique<UProjectile>(EItemType::FlowerShield, FVector{ 0.f,0.f,0.f }, FVector{ 0.f,0.f,0.f }, FVector{ 0.f,0.f,0.f });
	}
}

void UObjectManager::Cleanup()
{
	/*Player.reset();
	EnemiesPool.clear();
	ItemsPool.clear();*/

	if (Player) {
		Player->bIsAlive = false;
		Player.reset();
	}

	for (auto& e : EnemiesPool) {
		e->bIsAlive = false;
	}

	for (auto& it : ItemsPool) {
		it->bIsAlive = false;
		//it->LifeTime = 0.0f;
	}
}

void UObjectManager::SpawnPlayer(const FVector& position)
{
	const FVector kDefaultRotation{ 0.f, 0.f, 0.f };
	const FVector kDefaultScale{ 0.05f, 0.05f, 0.05f };
	const FVector kZeroVelocity{ 0.f, 0.f, 0.f };

	Player = std::make_unique<UPlayer>(position, kDefaultRotation, kDefaultScale, kZeroVelocity);
	Player->bIsAlive = true;
}

static inline FVector NormalizeSafe(const FVector& v, float eps = 1e-6f)
{
	const float len2 = v.x * v.x + v.y * v.y + v.z * v.z;
	if (len2 < eps) return FVector{ 0,0,0 };
	const float inv = 1.0f / std::sqrt(len2);
	return FVector{ v.x * inv, v.y * inv, v.z * inv };
}

UEnemy* UObjectManager::SpawnEnemy(const FVector& position, float speedMultiplier)
{
	UEnemy* enemy = ActivateFromPool(EnemiesPool);
	if (!enemy)	return nullptr;

	enemy->Location = position;

	FVector dir = NormalizeSafe(FVector{
		Player->Location.x - enemy->Location.x,
		Player->Location.y - enemy->Location.y,
		0.0f
	});

	const float ENEMY_SPEED = 0.35f * (speedMultiplier > 0.f ? speedMultiplier : 1.0f);
	enemy->Velocity = { dir.x * ENEMY_SPEED, dir.y * ENEMY_SPEED, 0.0f };
	enemy->Scale = { 0.03f, 0.03f, 0.03f };
	enemy->bIsAlive = true;

	return enemy;
}

UItem* UObjectManager::SpawnItem(EItemType itemType, const FVector& position)
{
	UItem* item = ActivateFromPool(ItemsPool);
	if (!item)	return nullptr;

	const float ITEM_SPEED = 0.2f;
	float angle = static_cast<float>(std::rand()) / RAND_MAX * 2.0f * 3.14159f;
	FVector dir{ std::cos(angle), std::sin(angle), 0.0f };
	item->Velocity = FVector{ dir.x * ITEM_SPEED, dir.y * ITEM_SPEED, 0.0f };

	item->Location = position;
	item->Scale = { 0.04f, 0.04f, 0.04f };
	item->bIsAlive = true;

	return item;
}

UProjectile* UObjectManager::SpawnProjectile(EItemType type, UGameObject* owner)
{
	return nullptr;
}

void UObjectManager::UpdateAllObjects(float deltaTime)
{
	if (Player && Player->bIsAlive) {
		Player->Update(deltaTime);
		Player->CalculateWorldMatrix();
	}

	const float MARGIN = 0.2f;
	for (auto& e : EnemiesPool) {
		if (!e->bIsAlive)	continue;
		e->Update(deltaTime);

		const FVector& p = e->Location;
		if (p.x < WORLD_LEFT - MARGIN || p.x > WORLD_RIGHT + MARGIN ||
			p.y < WORLD_BOTTOM - MARGIN || p.y > WORLD_TOP + MARGIN) {
			e->bIsAlive = false;
		}
	}

	for (auto& it : ItemsPool) {
		if (!it->bIsAlive)	continue;
		it->Update(deltaTime);
	}
}

void UObjectManager::RenderAllObjects(URenderer* renderer, ID3D11Buffer* sphereBuffer, UINT sphereVertCount)
{
	if (Player && Player->bIsAlive) {
		Player->Render(renderer, sphereBuffer, sphereVertCount);
	}

	for (auto& e : EnemiesPool) {
		if (!e->bIsAlive)	continue;
		e->CalculateWorldMatrix();
		e->Render(renderer, sphereBuffer, sphereVertCount);
	}

	for (auto& it : ItemsPool) {
		if (!it->bIsAlive)	continue;
		it->CalculateWorldMatrix();
		it->Render(renderer, sphereBuffer, sphereVertCount);
	}
}

void UObjectManager::DebugDrawInfo()
{
	int aliveCount = 0;
	int deadCount = 0;

	for (auto& e : EnemiesPool) {
		if (e->bIsAlive) aliveCount++;
		else deadCount++;
	}

	ImGui::Begin("ObjectManager Debug");
	ImGui::Text("Enemies Total : %d", (int)EnemiesPool.size());
	ImGui::Text("Enemies Alive : %d", aliveCount);
	ImGui::Text("Enemies Dead  : %d", deadCount);
	ImGui::End();
}