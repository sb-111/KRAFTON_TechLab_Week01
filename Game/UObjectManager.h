#pragma once
#include "pch.h"
#include <memory>
#include "UPlayer.h"
#include "UEnemy.h"
#include "UItem.h"
#include "UProjectile.h"
#include "BackGround.h"

class URenderer;
class UGameObject;
enum class EItemType;
enum class EProjectileType;

class UObjectManager
{
public:
	static UObjectManager& Instance() {
		static UObjectManager inst;
		return inst;
	}

	void Initialize(size_t enemyPoolSize, size_t itemPoolSize, size_t projectilePoolSize);
	void Cleanup();

	void SpawnPlayer();
	UEnemy* SpawnEnemy(const FVector& position, float speedMultiplier = 1.0f);
	UItem* SpawnItem(EItemType itemType, const FVector& position);
	UProjectile* SpawnProjectile(EProjectileType type, UGameObject* owner);
	std::unique_ptr<UProjectile> CreateProjectileByType(EProjectileType type, UGameObject* owner);
	void CreateBackGround(URenderer* renderer);

	UPlayer* GetPlayer() { return Player.get(); }
	const std::vector<std::unique_ptr<UEnemy>>& GetEnemies() { return EnemiesPool; }
	const std::vector<std::unique_ptr<UItem>>& GetItems() { return ItemsPool; }
	const std::vector<std::unique_ptr<UProjectile>>& GetProjectiles() { return ProjectilesPool; }

	void Update();
	void RenderAllObjects(URenderer* renderer, ID3D11Buffer* sphereBuffer, UINT sphereVertCount);
	void CheckBoundaries();

	void DebugDrawInfo();

private:
	UObjectManager() = default;
	~UObjectManager() = default;

	template<typename T>
	T* ActivateFromPool(std::vector<std::unique_ptr<T>>& pool);

	std::unique_ptr<UPlayer> Player;
	std::unique_ptr<UBackGround> BackGround;
	std::vector<std::unique_ptr<UEnemy>> EnemiesPool;
	std::vector<std::unique_ptr<UItem>> ItemsPool;
	std::vector<std::unique_ptr<UProjectile>> ProjectilesPool;
};

template<typename T>
inline T* UObjectManager::ActivateFromPool(std::vector<std::unique_ptr<T>>& pool)
{
	for (auto& ptr : pool) 
	{
		if (!ptr->bIsAlive) 
		{
			ptr->bIsAlive = true;
			return ptr.get();
		}
	}
	return nullptr;
}
