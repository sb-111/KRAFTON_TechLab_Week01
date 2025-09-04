#include "UObjectManager.h"
#include "UGameManager.h"
#include "URenderer.h"
#include "UTimeManager.h"
#include "UPlayer.h"
#include "UEnemy.h"
#include "UItem.h"
#include "UFlowerShieldProjectile.h"
#include "UBeeMisileProjectile.h"
#include "UBabyBugProjectile.h"
#include "UBeanBugProjectile.h"
#include "UBackGround.h"
#include <cmath>

UObjectManager::~UObjectManager()
{
    Cleanup();
    BackGround.reset();
}

void UObjectManager::Initialize(size_t enemyPoolSize, size_t itemPoolSize, size_t projectilePoolSize)
{
    MaxEnemyPoolSize = enemyPoolSize;
    MaxItemPoolSize = itemPoolSize;
    MaxProjectilePoolSize = projectilePoolSize;

    // 적 풀 초기화
    for (size_t i = 0; i < MaxEnemyPoolSize; ++i)
    {
        auto enemy = CreateEnemyObject();
        enemy->bIsAlive = false;
        EnemyPool.push(std::move(enemy));
    }

    // 아이템 풀 초기화
    for (size_t i = 0; i < MaxItemPoolSize; ++i)
    {
        auto item = CreateItemObject();
        item->bIsAlive = false;
        ItemPool.push(std::move(item));
    }

    // 투사체 풀 초기화 (각 타입별로 균등 분배)
    for (size_t i = 0; i < MaxProjectilePoolSize; ++i)
    {
        EProjectileType type = static_cast<EProjectileType>(i % 4);
        auto projectile = CreateProjectileByType(type);
        projectile->bIsAlive = false;
        ProjectilePool.push(std::move(projectile));
    }
}

void UObjectManager::Cleanup()
{
    Player.reset();

    // 활성 객체들 정리
    ActiveEnemies.clear();
    ActiveItems.clear();
    ActiveProjectiles.clear();

    // 풀 정리
    while (!EnemyPool.empty()) {
        EnemyPool.pop();
    }
    while (!ItemPool.empty()) {
        ItemPool.pop();
    }
    while (!ProjectilePool.empty()) {
        ProjectilePool.pop();
    }
}

void UObjectManager::SpawnPlayer()
{
    const FVector playerPosition = { 0.0f, 0.0f, 0.0f };
    const FVector playerRotation = { 0.0f, 0.0f, 0.0f };
    const FVector playerScale = { 0.07f, 0.07f, 0.07f };

    Player = std::make_unique<UPlayer>(playerPosition, playerRotation, playerScale);
    Player->bIsAlive = true;
    Player->BeginPlay();
}

UEnemy* UObjectManager::SpawnEnemy(const FVector& position, float speedMultiplier)
{
    if (EnemyPool.empty()) {
        return nullptr;
    }

    // 풀에서 적 가져오기
    auto enemy = std::move(EnemyPool.front());
    EnemyPool.pop();

    // 적 설정
    enemy->Location = position;
    enemy->bIsAlive = true;

    if (Player && Player->bIsAlive) {
        FVector dir = NormalizeSafe(FVector{
            Player->Location.x - enemy->Location.x,
            Player->Location.y - enemy->Location.y,
            0.0f
            });

        const float ENEMY_SPEED = 0.05f * speedMultiplier;
        enemy->Velocity = { dir.x * ENEMY_SPEED, dir.y * ENEMY_SPEED, 0.0f };

        // 회전 설정
        float targetZRotationRad = atan2f(-enemy->Velocity.x, enemy->Velocity.y);
        float targetZRotationDeg = DirectX::XMConvertToDegrees(targetZRotationRad);
        enemy->Rotation.z = targetZRotationDeg;
    }

    enemy->Scale = { 0.05f, 0.05f, 0.05f };
    enemy->BeginPlay();

    UEnemy* enemyPtr = enemy.get();
    ActiveEnemies.push_back(std::move(enemy));

    return enemyPtr;
}

UItem* UObjectManager::SpawnItem(EItemType itemType, const FVector& position)
{
    if (ItemPool.empty()) {
        return nullptr;
    }

    // 풀에서 아이템 가져오기
    auto item = std::move(ItemPool.front());
    ItemPool.pop();

    // 아이템 설정
    item->SetItemType(itemType);
    item->Location = position;
    item->bIsAlive = true;

    const float ITEM_SPEED = 0.2f;
    float angle = static_cast<float>(std::rand()) / RAND_MAX * 2.0f * 3.14159f;
    FVector dir{ std::cos(angle), std::sin(angle), 0.0f };
    item->Velocity = FVector{ dir.x * ITEM_SPEED, dir.y * ITEM_SPEED, 0.0f };
    item->Scale = { 0.06f, 0.06f, 0.06f };

    item->BeginPlay();

    UItem* itemPtr = item.get();
    ActiveItems.push_back(std::move(item));

    return itemPtr;
}

UProjectile* UObjectManager::SpawnProjectile(EProjectileType type, UGameObject* owner)
{
    return SpawnProjectile(type, owner, owner->Velocity, 0.0f);
}

UProjectile* UObjectManager::SpawnProjectile(EProjectileType type, UGameObject* owner, const FVector& customVelocity, float delayTime)
{
    if (ProjectilePool.empty()) 
    {
        return nullptr;
    }

    // 원하는 타입의 투사체 찾기
    UProjectile* selectedProjectile = nullptr;
    std::queue<std::unique_ptr<UProjectile>> tempQueue;

    while (!ProjectilePool.empty())
    {
        auto projectile = std::move(ProjectilePool.front());
        ProjectilePool.pop();

        if (projectile->GetProjectileType() == type && !selectedProjectile) {
            selectedProjectile = projectile.get();

            // 투사체 설정
            projectile->Location = owner->Location;
            projectile->Velocity = customVelocity;
            projectile->bIsAlive = true;

            switch (type)
            {
            case EProjectileType::FlowerShieldProjectile:
                if (auto flowerShield = dynamic_cast<UFlowerShieldProjectile*>(projectile.get())) {
                    flowerShield->SetOwner(owner);
                }
                projectile->Scale = { 0.1f, 0.1f, 0.1f };
                break;
            case EProjectileType::BeeMisileProjectile:
                projectile->Scale = { 0.2f, 0.2f, 0.3f };
                projectile->Velocity = { 0.0f, 0.2f, 0.0f };
                break;
            case EProjectileType::BabyBugProjectile:
                projectile->Scale = { 0.025f, 0.025f, 0.025f };
                break;
            case EProjectileType::BeanBugProjectile:
                projectile->Scale = { 0.1f, 0.1f, 0.1f };
                break;
            }

            projectile->BeginPlay();
            ActiveProjectiles.push_back(std::move(projectile));
        }
        else 
        {
            tempQueue.push(std::move(projectile));
        }
    }

    // 사용하지 않은 투사체들 다시 풀에 반환
    while (!tempQueue.empty())
    {
        ProjectilePool.push(std::move(tempQueue.front()));
        tempQueue.pop();
    }

    return selectedProjectile;
}

void UObjectManager::CreateBackGround(URenderer* renderer)
{
    BackGround = std::make_unique<UBackGround>();
    BackGround->Location = { 0,0,0 };
    BackGround->Rotation = { 0,0,0 };
    BackGround->Scale = { 1,1,1 };
    BackGround->Texture = renderer->Textures["MainMenu"];
    BackGround->bIsAlive = true;
    BackGround->Update(0.f);
}


void UObjectManager::Update()
{
    float deltaTime = static_cast<float>(UTimeManager::Instance().GetDeltaTime());

    // 배경 업데이트
    if (BackGround && BackGround->bIsAlive) {
        BackGround->Update(deltaTime);
    }

    // 플레이어 업데이트
    if (Player && Player->bIsAlive) {
        Player->Update(deltaTime);
        Player->CalculateWorldMatrix();
    }

    // 활성 객체들 업데이트 및 비활성화된 객체 풀 반환
    UpdateActiveObjects(ActiveEnemies, EnemyPool, deltaTime);
    UpdateActiveObjects(ActiveItems, ItemPool, deltaTime);
    UpdateActiveObjects(ActiveProjectiles, ProjectilePool, deltaTime);

    // 경계 체크
    CheckBoundaries();
}

void UObjectManager::RenderAllObjects(URenderer* renderer, ID3D11Buffer* vertexBuffer, UINT vertexCount)
{
    // 배경 렌더링
    if (BackGround && BackGround->bIsAlive) {
        BackGround->Render(renderer, vertexBuffer, vertexCount);
    }

    // 투사체 렌더링 (뒤에서부터)
    for (const auto& projectile : ActiveProjectiles) {
        if (projectile && projectile->bIsAlive) {
            projectile->Render(renderer, vertexBuffer, vertexCount);
        }
    }

    // 적 렌더링
    for (const auto& enemy : ActiveEnemies) {
        if (enemy && enemy->bIsAlive) {
            enemy->Render(renderer, vertexBuffer, vertexCount);
        }
    }

    // 아이템 렌더링
    for (const auto& item : ActiveItems) {
        if (item && item->bIsAlive) {
            item->Render(renderer, vertexBuffer, vertexCount);
        }
    }

    // 플레이어 렌더링 (앞에서)
    if (Player && Player->bIsAlive) {
        Player->Render(renderer, vertexBuffer, vertexCount);
    }
}

void UObjectManager::RenderBackground(URenderer* renderer, ID3D11Buffer* sphereBuffer, UINT sphereVertCount)
{
    if (BackGround && BackGround->bIsAlive) {
        BackGround->Render(renderer, sphereBuffer, sphereVertCount);
    }
}

void UObjectManager::CheckBoundaries()
{
    // 적들 경계 체크
    for (auto& enemy : ActiveEnemies) {
        if (enemy && UGameManager::Instance().IsOutOfWorld(enemy.get())) {
            enemy->bIsAlive = false;
        }
    }

    // 투사체들 경계 체크
    for (auto& projectile : ActiveProjectiles) {
        if (projectile && UGameManager::Instance().IsOutOfWorld(projectile.get())) {
            if (!projectile->GetShouldBounce()) {
                projectile->bIsAlive = false;
            }
        }
    }
}

std::unique_ptr<UEnemy> UObjectManager::CreateEnemyObject()
{
    FVector position = { 0.0f, 0.0f, 0.0f };
    FVector velocity = { 0.0f, 0.0f, 0.0f };
    return std::make_unique<UEnemy>(position, velocity);
}

std::unique_ptr<UItem> UObjectManager::CreateItemObject()
{
    FVector position = { 0.0f, 0.0f, 0.0f };
    FVector rotation = { 0.0f, 0.0f, 0.0f };
    FVector velocity = { 0.0f, 0.0f, 0.0f };
    return std::make_unique<UItem>(EItemType::FlowerShield, position, rotation, velocity);
}

std::unique_ptr<UProjectile> UObjectManager::CreateProjectileByType(EProjectileType type)
{
    FVector position = { 0.0f, 0.0f, 0.0f };
    FVector rotation = { 0.0f, 0.0f, 0.0f };
    FVector scale = { 0.1f, 0.1f, 0.1f };
    FVector velocity = { 0.0f, 0.0f, 0.0f };

    switch (type)
    {
    case EProjectileType::FlowerShieldProjectile:
        return std::make_unique<UFlowerShieldProjectile>(type, position, rotation, scale, velocity, 0.0f, false);

    case EProjectileType::BeeMisileProjectile:
        return std::make_unique<UBeeMisileProjectile>(type, position, rotation, scale, velocity, 0.0f, false);

    case EProjectileType::BabyBugProjectile:
        return std::make_unique<UBabyBugProjectile>(type, position, rotation, scale, velocity, 0.0f, false);

    case EProjectileType::BeanBugProjectile:
        return std::make_unique<UBeanBugProjectile>(type, position, rotation, scale, velocity, 5.0f, true);

    default:
        return nullptr;
    }
}
