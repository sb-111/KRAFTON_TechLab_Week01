#pragma once
#include "pch.h"
#include <memory>
#include <queue>
#include <vector>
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
    UProjectile* SpawnProjectile(EProjectileType type, UGameObject* owner, const FVector& customVelocity, float delayTime = 0.0f);
    void CreateBackGround(URenderer* renderer);

    UPlayer* GetPlayer() { return Player.get(); }
    UBackGround* GetBackGround() { return BackGround.get(); }
    const std::vector<std::unique_ptr<UEnemy>>& GetActiveEnemies() { return ActiveEnemies; }
    const std::vector<std::unique_ptr<UItem>>& GetActiveItems() { return ActiveItems; }
    const std::vector<std::unique_ptr<UProjectile>>& GetActiveProjectiles() { return ActiveProjectiles; }

    void Update();
    void RenderAllObjects(URenderer* renderer, ID3D11Buffer* sphereBuffer, UINT sphereVertCount);
    void RenderBackground(URenderer* renderer, ID3D11Buffer* sphereBuffer, UINT sphereVertCount);
    void CheckBoundaries();

private:
    UObjectManager() = default;
    ~UObjectManager() = default;

    // 팩토리 메서드들
    std::unique_ptr<UEnemy> CreateEnemyObject();
    std::unique_ptr<UItem> CreateItemObject();
    std::unique_ptr<UProjectile> CreateProjectileByType(EProjectileType type);

    template<typename T>
    void UpdateActiveObjects(std::vector<std::unique_ptr<T>>& activeList, std::queue<std::unique_ptr<T>>& pool, float deltaTime);

private:
    // 플레이어 (단일 객체)
    std::unique_ptr<UPlayer> Player;
    std::unique_ptr<UBackGround> BackGround;

    // 적 풀 관리
    std::queue<std::unique_ptr<UEnemy>> EnemyPool;
    std::vector<std::unique_ptr<UEnemy>> ActiveEnemies;

    // 아이템 풀 관리  
    std::queue<std::unique_ptr<UItem>> ItemPool;
    std::vector<std::unique_ptr<UItem>> ActiveItems;

    // 투사체 풀 관리
    std::queue<std::unique_ptr<UProjectile>> ProjectilePool;
    std::vector<std::unique_ptr<UProjectile>> ActiveProjectiles;

    // 풀 크기 설정
    size_t MaxEnemyPoolSize = 50;
    size_t MaxItemPoolSize = 30;
    size_t MaxProjectilePoolSize = 100;
};

template<typename T>
void UObjectManager::UpdateActiveObjects(std::vector<std::unique_ptr<T>>& activeList, std::queue<std::unique_ptr<T>>& pool, float deltaTime)
{
    auto it = activeList.begin();
    while (it != activeList.end())
    {
        auto& obj = *it;
        if (!obj || !obj->bIsAlive)
        {
            // 비활성화된 객체를 풀에 반환
            if (obj) {
                obj->bIsAlive = false;
                obj->Location = { 0.0f, 0.0f, 0.0f };
                obj->Velocity = { 0.0f, 0.0f, 0.0f };
                obj->Rotation = { 0.0f, 0.0f, 0.0f };
                pool.push(std::move(obj));
            }
            it = activeList.erase(it);
        }
        else
        {
            // 활성 객체 업데이트
            obj->Update(deltaTime);
            obj->CalculateWorldMatrix();
            ++it;
        }
    }
}