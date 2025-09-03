#include "UObjectManager.h"
#include "GameManager.h"
#include "Renderer.h"
#include "TimeManager.h"
#include "UPlayer.h"
#include "UEnemy.h"
#include "UItem.h"
#include "UFlowerShieldProjectile.h"
#include "UBeeMisileProjectile.h"
#include "UBabyBugProjectile.h" 
#include "UBeanBugProjectile.h"
#include "BackGround.h"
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
		auto it = std::make_unique<UItem>(static_cast<EItemType>(i % 4), FVector{0.f,0.f,0.f}, FVector{0.f,0.f,0.f}, FVector{0.f,0.f,0.f});
		it->bIsAlive = false;
		ItemsPool.push_back(std::move(it));
	}

	// ProjectilesPool 초기화
	ProjectilesPool.reserve(projectilePoolSize);
	for (size_t i = 0; i < projectilePoolSize; ++i)
	{
		auto it = CreateProjectileByType(static_cast<EProjectileType>(i % 4), nullptr);
		it->bIsAlive = false;
		ProjectilesPool.push_back(std::move(it));
	}
}

void UObjectManager::Cleanup()
{
	Player.reset();
	EnemiesPool.clear();
	ItemsPool.clear();
	ProjectilesPool.clear();
}

void UObjectManager::SpawnPlayer()
{
	const FVector playerPosition = { 0.0f,0.0f,0.0f };
	const FVector playerRotation = { 0.0f, 0.0f, 0.0f };
	const FVector playerScale = { 0.05f, 0.05f, 0.05f };

	Player = std::make_unique<UPlayer>(playerPosition, playerRotation, playerScale);
	Player->bIsAlive = true;
	Player->BeginPlay();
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

	const float ENEMY_SPEED = 0.05f * speedMultiplier;
	enemy->Velocity = { dir.x * ENEMY_SPEED, dir.y * ENEMY_SPEED, 0.0f };
	enemy->Scale = { 0.05f, 0.05f, 0.05f };
	enemy->bIsAlive = true;

	float targetZRotationRad = atan2f(-enemy->Velocity.x, enemy->Velocity.y);
	float targetZRotationDeg = DirectX::XMConvertToDegrees(targetZRotationRad);

	float currentAngle = enemy->Rotation.z;
	float deltaAngle = targetZRotationDeg - currentAngle;

	if (deltaAngle > 180.0f)
	{
		deltaAngle -= 360.0f;
	}
	else if (deltaAngle < -180.0f)
	{
		deltaAngle += 360.0f;
	}

	enemy->Rotation.z += deltaAngle;

	enemy->BeginPlay();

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

	item->SetItemType(itemType);
	item->Location = position;
	item->Scale = { 0.06f, 0.06f, 0.06f };
	item->bIsAlive = true;

	item->BeginPlay();

	return item;
}

UProjectile* UObjectManager::SpawnProjectile(EProjectileType type, UGameObject* owner)
{
	// 풀에서 비활성화된 슬롯 찾기
	UProjectile* projectile = nullptr;

	for (auto& ptr : ProjectilesPool)
	{
		if (!ptr->bIsAlive)
		{
			if (ptr->GetProjectileType() == type)
			{
				projectile = ptr.get();
				break;
			}
		}
	}

	// 사용 가능한 객체가 없으면 새로 생성
	if (!projectile)
	{
		std::unique_ptr<UProjectile> newProjectile = CreateProjectileByType(type, owner);
		if (newProjectile)
		{
			projectile = newProjectile.get();
			ProjectilesPool.push_back(std::move(newProjectile));
		}
	}

	if (projectile)
	{
		// 공통 초기화
		projectile->Location = owner->Location;
		projectile->Velocity = owner->Velocity;
		projectile->bIsAlive = true;

		// 타입별 크기 설정
		switch (type)
		{
		case EProjectileType::FlowerShieldProjectile:
		{
			static_cast<UFlowerShieldProjectile*>(projectile)->SetOwner(owner);
			projectile->Scale = { 0.1f, 0.1f, 0.1f };
		}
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
	}

	projectile->BeginPlay();

	return projectile;
}

std::unique_ptr<UProjectile> UObjectManager::CreateProjectileByType(EProjectileType type, UGameObject* owner)
{
	FVector position;
	FVector rotation;
	FVector scale;
	FVector velocity;

	if (owner) 
	{
		position = owner->Location;
		rotation = { 0.0f, 0.0f, 0.0f };
		scale = { 0.1f, 0.1f, 0.1f };
		velocity = owner->Velocity;
	}
	else
	{
		position = { 0.0f, 0.0f, 0.0f };
		rotation = { 0.0f, 0.0f, 0.0f };
		scale = { 0.1f, 0.1f, 0.1f };
		velocity = { 0.0f, 0.0f, 0.0f };
	}

	switch (type)
	{
	case EProjectileType::FlowerShieldProjectile:
		return std::make_unique<UFlowerShieldProjectile>(type, position, rotation, scale, velocity, 3.0f, true);

	case EProjectileType::BeeMisileProjectile:
		return std::make_unique<UBeeMisileProjectile>(type, position, rotation, scale, velocity, 0.0f, false);

	case EProjectileType::BabyBugProjectile:
		return std::make_unique<UBabyBugProjectile>(type, position, rotation, scale, velocity, 1.0f, true);

	case EProjectileType::BeanBugProjectile:
		return std::make_unique<UBeanBugProjectile>(type, position, rotation, scale, velocity, 4.0f, true);

	default:
		return nullptr;
	}
}

void UObjectManager::CreateBackGround(URenderer* renderer)
{
	BackGround = std::make_unique<UBackGround>();
	BackGround->Location = { 0,0,0 };
	BackGround->Rotation = { 0,0,0 };
	BackGround->Scale = { 1,1,1 };
	BackGround->Texture = renderer->Textures["Map"];
	BackGround->bIsAlive = true;
	BackGround->BeginPlay();
}


void UObjectManager::Update()
{
	float deltaTime = static_cast<float>(UTimeManager::Instance().GetDeltaTime());

	if (BackGround && BackGround->bIsAlive) 
	{
		BackGround->Update(deltaTime);
	}

	if (Player && Player->bIsAlive) 
	{
		Player->Update(deltaTime);
		Player->CalculateWorldMatrix();
	}

	for (auto& enemy : EnemiesPool) 
	{
		if (enemy && enemy->bIsAlive)
		{
			enemy->Update(deltaTime);
			enemy->CalculateWorldMatrix();
		}
	}

	for (auto& item : ItemsPool) 
	{
		if (item && item->bIsAlive)
		{
			item->Update(deltaTime);
			item->CalculateWorldMatrix();
		}
	}

	for (auto& projectile : ProjectilesPool) 
	{
		if (projectile && projectile->bIsAlive)
		{
			projectile->Update(deltaTime);
			projectile->CalculateWorldMatrix();
		}
	}

	// 경계 체크
	CheckBoundaries();
}

void UObjectManager::RenderAllObjects(URenderer* renderer, ID3D11Buffer* vertexBuffer, UINT vertexCount)
{
	if (BackGround && BackGround->bIsAlive)
	{
		BackGround->Render(renderer, vertexBuffer, vertexCount);
	}

	for (auto& projectiles : ProjectilesPool)
	{
		if (projectiles && projectiles->bIsAlive)
		{
			projectiles->Render(renderer, vertexBuffer, vertexCount);
		}
	}

	for (auto& enemy : EnemiesPool) 
	{
		if (enemy && enemy->bIsAlive)
		{
			enemy->Render(renderer, vertexBuffer, vertexCount);
		}
	}

	for (auto& item : ItemsPool) 
	{
		if (item && item->bIsAlive)
		{
			item->Render(renderer, vertexBuffer, vertexCount);
		}
	}

	if (Player && Player->bIsAlive) 
	{
		Player->Render(renderer, vertexBuffer, vertexCount);
	}
}

void UObjectManager::CheckBoundaries()
{
	// 화면 밖 적 제거
	for (auto& enemy : EnemiesPool)
	{
		if (enemy && UGameManager::Instance().IsOutOfWorld(enemy.get()))
		{
			enemy->bIsAlive = false;
		}
	}

	// 화면 밖 투사체 제거
	for (auto& projectile : ProjectilesPool)
	{
		if (projectile && UGameManager::Instance().IsOutOfWorld(projectile.get()))
		{
			if (!projectile->GetShouldBounce())
			{
				projectile->bIsAlive = false;
			}
		}
	}
}