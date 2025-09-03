#pragma once
#include "pch.h"
#include <memory>
//#include "UPlayer.h"
//#include "UEnemy.h"
//#include "UItem.h"

class URenderer;
class UGameObject;
class UEnemy;
class UItem;
class UPlayer;
class UProjectile;
enum class EItemType;

class UObjectManager
{
public:
	static UObjectManager& Instance() {
		static UObjectManager inst;
		return inst;
	}

	void Initialize(size_t enemyPoolSize, size_t itemPoolSize, size_t projectilePoolSize);
	void Cleanup();

	void SpawnPlayer(const FVector& position);
	UEnemy* SpawnEnemy(const FVector& position, float speedMultiplier = 1.0f);
	UItem* SpawnItem(EItemType itemType, const FVector& position);
	UProjectile* SpawnProjectile(EItemType type, UGameObject* owner);

	void UpdateAllObjects(float deltaTime);

	void RenderAllObjects(URenderer* renderer, ID3D11Buffer* sphereBuffer, UINT sphereVertCount);

	//UPlayer* GetPlayer() const;
	//size_t GetEnemyCount() const;
	//size_t GetItemCount() const;

	void DebugDrawInfo();

private:
	UObjectManager() = default;
	~UObjectManager() = default;

	template<typename T>
	T* ActivateFromPool(std::vector<std::unique_ptr<T>>& pool);

	std::unique_ptr<UPlayer> Player;
	std::vector<std::unique_ptr<UEnemy>> EnemiesPool;
	std::vector<std::unique_ptr<UItem>> ItemsPool;
	std::vector<std::unique_ptr<UProjectile>> ProjectilesPool;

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

	/*auto obj = std::make_unique<T>(FVector{ 0,0,0 }, FVector{ 0,0,0 });
	obj->bIsAlive = true;
	pool.push_back(std::move(obj));*/
	return nullptr;
}
