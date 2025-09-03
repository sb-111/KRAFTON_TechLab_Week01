#pragma once

#include "pch.h"
#include "UPlayer.h"
#include "UEnemy.h"
#include "UItem.h"
#include <memory>

class URenderer;
class UObjectManager
{
public:
	static UObjectManager& Instance() {
		static UObjectManager inst;
		return inst;
	}

	void Initialize(size_t enemyPoolSize, size_t itemPoolSize);
	void Cleanup();

	void SpawnPlayer(const FVector& position);
	UEnemy* SpawnEnemy(const FVector& position, float speedMultiplier = 1.0f);
	UItem* SpawnItem(int itemType, const FVector& position);

	void UpdateAllObjects(float deltaTime);
	void RemoveDeadObjects();
	void ClearAllObjects();

	void RenderAllObjects(URenderer* renderer, ID3D11Buffer* sphereBuffer, UINT sphereVertCount);
	void CheckCollisions();
	void CheckBoundaries();

	UPlayer* GetPlayer() const;
	size_t GetEnemyCount() const;
	size_t GetItemCount() const;

	void DebugDrawInfo();

private:
	UObjectManager() = default;
	~UObjectManager() = default;

	template<typename T>
	T* ActivateFromPool(std::vector<std::unique_ptr<T>>& pool);

	void HandlePlayerEnemyCollision(UPlayer* player, UEnemy* enemy);
	void HandlePlayerItemCollision(UPlayer* player, UItem* item);

	std::unique_ptr<UPlayer> Player;
	std::vector<std::unique_ptr<UEnemy>> EnemiesPool;
	std::vector<std::unique_ptr<UItem>> ItemsPool;

	const float WORLD_LEFT = -1.0f;
	const float WORLD_RIGHT = 1.0f;
	const float WORLD_TOP = 1.0f;
	const float WORLD_BOTTOM = -1.0f;
};

template<typename T>
inline T* UObjectManager::ActivateFromPool(std::vector<std::unique_ptr<T>>& pool)
{
	for (auto& ptr : pool) {
		if (!ptr->bIsAlive) {
			ptr->bIsAlive = true;
			return ptr.get();
		}
	}

	auto obj = std::make_unique<T>(FVector{ 0,0,0 }, FVector{ 0,0,0 });
	obj->bIsAlive = true;
	pool.push_back(std::move(obj));
	return pool.back().get();
}
