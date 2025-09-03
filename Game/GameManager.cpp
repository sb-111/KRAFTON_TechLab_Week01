#include "GameManager.h"
#include "InputManager.h"
#include "TimeManager.h"
#include "Renderer.h"
#include "GameObject.h"
#include "UPlayer.h"
#include "UEnemy.h"
#include "UItem.h"
#include "UProjectile.h"
#include "UFlowerShieldProjectile.h"
#include "UBeeMisileProjectile.h"
#include "UBabyBugProjectile.h"
#include "UBeanBugProjectile.h"
#include <ctime>
#include <cmath>
#include "BackGround.h"

UGameManager::UGameManager()
    : CurrentState(EGameState::MAIN)
    , PreviousState(EGameState::MAIN)
    , Player(nullptr)
    , Score(0)
    , Level(1)
    , GameTime(0.0f)
    , LevelTimer(0.0f)
    , EnemySpawnTimer(0.0f)
    , ItemSpawnTimer(0.0f)
    , NextEnemySpawn(2.0f)
    , NextItemSpawn(2.0f)
    , BaseEnemySpawnRate(2.0f)
    , CurrentEnemySpawnRate(2.0f)
    , EnemySpeedMultiplier(1.0f)
    , MaxEnemiesPerLevel(20)
    , EnemiesSpawnedThisLevel(0)
    , RandomGen(std::random_device{}())
    , RandomFloat(0.0f, 1.0f)
    , RandomInt(0, 100)
    , SphereVertexBuffer(nullptr)
    , SphereVertexCount(0)
{
}


void UGameManager::Initialize(ID3D11Buffer* sphereBuffer, UINT sphereVertCount, URenderer* renderer)
{
    SphereVertexBuffer = sphereBuffer;
    SphereVertexCount = sphereVertCount;
    Renderer = renderer;

    // 랜덤 시드 설정
    RandomGen.seed(static_cast<unsigned int>(time(nullptr)));
}

void UGameManager::Cleanup()
{
    ClearAllObjects();
}

void UGameManager::StartGame()
{
    ClearAllObjects();

    // 플레이어 생성
    FVector playerPosition = { 0.0f,0.0f,0.0f };
    FVector playerRotation = { 0.0f, 0.0f, 0.0f };
    FVector playerScale = { 0.05f, 0.05f, 0.05f };

    Player = new UPlayer(playerPosition, playerRotation, playerScale);
    Player->Texture = Renderer->Textures["Player"];

    bg = new UBackGround();
    bg->Location = { 0,0,0 };
    bg->Rotation = { 0,0,0 };
    bg->Scale = { 1,1,1 };
    bg->Texture = Renderer->Textures["Map"];

    // 게임 변수 초기화
    Score = 0;
    Level = 1;
    EnemiesSpawnedThisLevel = 0;

    // 난이도 초기화
    CurrentEnemySpawnRate = BaseEnemySpawnRate;
    EnemySpeedMultiplier = 1.0f;

    CurrentState = EGameState::PLAYING;
}

void UGameManager::GameOver()
{
    CurrentState = EGameState::GAME_OVER;
}

void UGameManager::Update()
{
    // 입력 업데이트
    UTimeManager::Instance().Update();
    UInputManager::Instance().Update();
    ProcessKeyboardInput();

    // 상태별 업데이트
    switch (CurrentState)
    {
    case EGameState::MAIN:
        UpdateMain();
        break;
    case EGameState::PLAYING:
        UpdateGameplay();
        break;
    case EGameState::GAME_OVER:
        UpdateGameOver();
        break;
    }
}

void UGameManager::UpdateGameplay()
{
    if (!Player || !Player->bIsAlive)
    {
        GameOver();
        return;
    }

    float deltaTime = static_cast<float>(UTimeManager::Instance().GetDeltaTime());

    GameTime += deltaTime;
    LevelTimer += deltaTime;

    // 스폰 타이머 업데이트
    EnemySpawnTimer += deltaTime;
    ItemSpawnTimer += deltaTime;

    // 적 스폰
    if (EnemySpawnTimer >= NextEnemySpawn && EnemiesSpawnedThisLevel < MaxEnemiesPerLevel)
    {
        SpawnEnemy();
        EnemySpawnTimer = 0.0f;
        NextEnemySpawn = CurrentEnemySpawnRate * (0.8f + RandomFloat(RandomGen) * 0.4f);
    }

    // 아이템 스폰
    if (ItemSpawnTimer >= NextItemSpawn)
    {
        SpawnItem();
        ItemSpawnTimer = 0.0f;
        NextItemSpawn = 8.0f + RandomFloat(RandomGen) * 4.0f;
    }

    // 플레이어 업데이트
    if (bg)
    {
        bg->Update(deltaTime);
    } 
    if (Player)
    {
        Player->Update(deltaTime);
    }

    // 적 업데이트
    for (auto enemy : Enemies)
    {
        if (enemy && enemy->bIsAlive)
        {
            enemy->Update(deltaTime);
            enemy->CalculateWorldMatrix();
        }
    }

    // 아이템 업데이트
    for (auto item : Items)
    {
        if (item && item->bIsAlive)
        {
            item->Update(deltaTime);
			item->CalculateWorldMatrix();
        }
    }

    // 투사체 업데이트
    for (auto projectile : Projectiles)
    {
        if (projectile && projectile->bIsAlive)
        {
            projectile->Update(deltaTime);
            projectile->CalculateWorldMatrix();
        }
    }

    // 충돌 체크
    CheckCollisions();

    // 경계 체크
    CheckBoundaries();

    // 죽은 오브젝트 제거
    RemoveDeadObjects();

    // 레벨 완료 체크
    CheckLevelCompletion();
}

void UGameManager::UpdateMain()
{
}

void UGameManager::UpdateGameOver()
{
}

void UGameManager::BeginRender(URenderer* renderer)
{
    // 준비 작업
    renderer->Prepare();
    renderer->PrepareShader();
}

void UGameManager::Render(URenderer* renderer)
{
    if (CurrentState == EGameState::PLAYING)
    {
        RenderGameObjects(renderer);
    }
}

void UGameManager::RenderGameObjects(URenderer* renderer)
{
    // 백그라운드 렌더링
    if (bg)
    {
        bg->Render(renderer, SphereVertexBuffer, SphereVertexCount);
    }

    // 투사체 렌더링
    for (auto projectile : Projectiles)
    {
        if (projectile && projectile->bIsAlive)
        {
            projectile->Render(renderer, SphereVertexBuffer, SphereVertexCount);
        }
    }

    // 플레이어 렌더링
    if (Player && Player->bIsAlive)
    {
        Player->Render(renderer, SphereVertexBuffer, SphereVertexCount);
    }

    // 적 렌더링
    for (auto enemy : Enemies)
    {
        if (enemy && enemy->bIsAlive)
        {
            enemy->Render(renderer, SphereVertexBuffer, SphereVertexCount);
        }
    }

    // 아이템 렌더링
    for (auto item : Items)
    {
        if (item && item->bIsAlive)
        {
            item->Render(renderer, SphereVertexBuffer, SphereVertexCount);
        }
    }
}

void UGameManager::EndRender(URenderer* renderer)
{
    renderer->SwapBuffer();
}

void UGameManager::ProcessKeyboardInput()
{
    switch (CurrentState)
    {
    case EGameState::MAIN:
        HandleMainInput();
        break;
    case EGameState::PLAYING:
        HandleGameplayInput();
        break;
    case EGameState::GAME_OVER:
        HandleGameOverInput();
        break;
    }
}

void UGameManager::HandleMainInput()
{
    if (UInputManager::Instance().IsKeyPressed(VK_SPACE))
    {
        StartGame();
    }
}

void UGameManager::HandleGameplayInput()
{
    if (!Player) return;

    UInputManager input = UInputManager::Instance();

    // 이동
    bool left = input.IsKeyPressed(VK_LEFT) || input.IsKeyPressed('A');
    bool right = input.IsKeyPressed(VK_RIGHT) || input.IsKeyPressed('D');
    bool up = input.IsKeyPressed(VK_UP) || input.IsKeyPressed('W');
    bool down = input.IsKeyPressed(VK_DOWN) || input.IsKeyPressed('S');

	float deltaTime = static_cast<float>(UTimeManager::Instance().GetDeltaTime());

    Player->HandleInput(left, right, up, down, deltaTime);

    // 발사
    //if (input.IsKeyPressed(VK_SPACE))
    //{
    //    Player->FireBabyBug();
    //}
}


void UGameManager::HandleGameOverInput()
{
    if (UInputManager::Instance().IsKeyPressed(VK_SPACE))
    {
        CurrentState = EGameState::MAIN;
    }
}

void UGameManager::SpawnEnemy()
{
    FVector enemyPosition = { 0.0f,0.0f,0.0f };
    FVector enemyVelocity = { 0.01f, 0.01f, 0.01f };
    FVector enemyScale = { 0.05f, 0.05f, 0.05f };

    UEnemy* newEnemy = new UEnemy(enemyPosition, enemyVelocity);
    newEnemy->Texture = Renderer->Textures["Enemy"];


    // 스피드 배율 적용
    newEnemy->Velocity.y *= EnemySpeedMultiplier;
	newEnemy->Scale = enemyScale;

    // 위치 설정
    //newEnemy->SetRandomStartPosition();

    Enemies.push_back(newEnemy);
    EnemiesSpawnedThisLevel++;
}

void UGameManager::SpawnItem()
{
    // 랜덤 위치 설정
    float x = WORLD_LEFT + (WORLD_RIGHT - WORLD_LEFT) * RandomFloat(RandomGen);
    float y = WORLD_TOP - 0.5f;

	FVector itemPosition = { x, y, 0.0f };
    FVector itemRotation = { 0.0f, 0.0f, 0.0f };
    FVector itemVelocity = { 0.5f, -0.5f, 0.0f };   // 얘도 랜덤
    FVector itemScale = { 0.04f, 0.04f, 0.04f };

    int uItemType = SelectItemType();
    EItemType itemType = static_cast<EItemType>(uItemType);
	UItem* newItem = new UItem(itemType, itemPosition, itemRotation, itemVelocity, itemScale);
    std::string itemTypeString = ItemTypeToString(itemType);
    newItem->Texture = Renderer->Textures[itemTypeString];

    Items.push_back(newItem);
}

constexpr double PI = 3.14159265358979323846;

void UGameManager::SpawnProjectile(EItemType type, UGameObject* owner)
{
    /*UProjectile* newProjectile;

    newProjectile = new UBabyBugProjectile(
        EProjectileType::BabyBugProjectile,
		owner->Location, { 0.0f,0.0f,0.0f }, { 0.1f, 0.1f, 0.1f }, owner->Velocity
    );*/

    constexpr int NumProjectiles = 50;
    constexpr float AngleStep = 15.0f; // degrees
    constexpr float DelayStepSeconds = 0.1f;
    constexpr float Speed = 0.5f;

    float tmp = 0.1f;
    for (int i = 0; i < NumProjectiles; ++i) {
        float angleDegrees = i * AngleStep;
        float angleRadians = angleDegrees * (PI / 180.0f);

        FVector direction = {
            std::cos(angleRadians),
            std::sin(angleRadians),
            0.0f
        };

        FVector velocity = {
            direction.x * Speed,
            direction.y * Speed,
            direction.z * Speed
        };

        UProjectile* newProjectile = new UBabyBugProjectile(
            EProjectileType::BabyBugProjectile,
            owner,
            owner->Location,
            { 0.0f,0.0f,0.0f }, { 0.02f, 0.02f, 0.02f },
            velocity,
            tmp * i
        );
        Projectiles.push_back(newProjectile);


    }
    float ww = 0.0f;

    /*switch (type)
    {
    case EItemType::FlowerShield:
        newProjectile = new UFlowerShieldProjectile(
            EProjectileType::FlowerShieldProjectile,
            position, { 0.0f,0.0f,0.0f }, { 0.01f, 0.01f,0.01f }, velocity
        );
        break;
    case EItemType::BeeMisile:
        newProjectile = new UBeeMisileProjectile(
            EProjectileType::BeeMisileProjectile,
            position, { 0.0f,0.0f,0.0f }, { 0.01f, 0.01f,0.01f }, velocity
        );
        break;
    case EItemType::BabyBug:
        newProjectile = new UBabyBugProjectile(
            EProjectileType::BabyBugProjectile,
            position, { 0.0f,0.0f,0.0f }, { 0.01f, 0.01f,0.01f }, velocity
        );
        break;
    case EItemType::BeanBug:
        newProjectile = new UBeanBugProjectile(
            EProjectileType::BeanBugProjectile,
            position, { 0.0f,0.0f,0.0f }, { 0.01f, 0.01f,0.01f }, velocity
        );
        break;
    default:
        break;
    }*/

    /*Projectiles.push_back(newProjectile);*/
}

void UGameManager::CheckCollisions()
{
	if (!Player || !Player->bIsAlive) return;

    // 플레이어 - 적
	for (UEnemy* enemy : Enemies)
	{
		if (enemy && enemy->bIsAlive && Player->CheckCollision(enemy))
		{
			HandlePlayerEnemyCollision(Player, enemy);
		}
	}

    // 플레이어 - 아이템
    for (UItem* item : Items)
    {
		if (item && item->bIsAlive && Player->CheckCollision(item))
		{
			HandlePlayerItemCollision(Player, item);
		}
    }

    // 투사체 - 적
    /*for (auto projectile : Projectiles)
    {
        if (projectile && projectile->bIsAlive)
        {
            for (auto enemy : Enemies)
            {
                if (enemy && enemy->bIsAlive)
                {
                    if (projectile->CheckCollision(enemy))
                    {
                        HandleProjectileEnemyCollision(projectile, enemy);
                    }
                }
            }
        }
    }*/
}

void UGameManager::HandlePlayerEnemyCollision(UPlayer* player, UEnemy* enemy)
{
	if (!player || !enemy) return;
	player->OnCollision(enemy);
	enemy->OnCollision(player);

	// 게임 오버
    //GameOver();
}

void UGameManager::HandlePlayerItemCollision(UPlayer* player, UItem* item)
{
	if (!player || !item) return;
    SpawnProjectile(item->GetItemType(), player);
	player->OnCollision(item);
	item->OnCollision(player);
}

void UGameManager::RemoveDeadObjects()
{
	// 적 제거
	Enemies.erase(std::remove_if(Enemies.begin(), Enemies.end(),
		[](UEnemy* enemy) {
			if (!enemy->bIsAlive)
			{
				delete enemy;
				return true;
			}
			return false;
		}), Enemies.end());

	// 아이템 제거
	Items.erase(std::remove_if(Items.begin(), Items.end(),
		[](UItem* item) {
			if (!item->bIsAlive)
			{
				delete item;
				return true;
			}
			return false;
		}), Items.end());

	// 투사체 제거
	Projectiles.erase(std::remove_if(Projectiles.begin(), Projectiles.end(),
		[](UProjectile* projectile) {
			if (!projectile->bIsAlive)
			{
				delete projectile;
				return true;
			}
			return false;
		}), Projectiles.end());
}

void UGameManager::ClearAllObjects()
{
    if (Player)
    {
        delete Player;
        Player = nullptr;
    }

    for (auto enemy : Enemies) delete enemy;
    for (auto item : Items) delete item;
    for (auto projectile : Projectiles) delete projectile;

    Enemies.clear();
    Items.clear();
    Projectiles.clear();
}

void UGameManager::CheckBoundaries()
{
    // TODO: 플레이어 경계 제한 (Player로 옮겨야함)
    if (Player)
    {
        float r = Player->Scale.y;
        Player->Location.x = max(WORLD_LEFT + r, min(WORLD_RIGHT - r, Player->Location.x));
        Player->Location.y = max(WORLD_BOTTOM + r, min(WORLD_TOP - r, Player->Location.y));
    }

    // 화면 밖 적 제거
    for (auto enemy : Enemies)
    {
        if (enemy && IsOutOfWorld(enemy))
        {
            enemy->bIsAlive = false;
        }
    }

    // 화면 밖 투사체 제거
    for (auto projectile : Projectiles)
    {
        if (projectile && IsOutOfWorld(projectile))
        {
            if (!projectile->GetShouldBounce())
            {
                projectile->bIsAlive = false;
            }
        }
    }

}

bool UGameManager::IsOutOfWorld(UGameObject* obj) const
{
    if (!obj) return true;

    FVector position = obj->Location;
    float radius = obj->Scale.y / 2.0f;

    return (position.x - radius > WORLD_RIGHT ||   // 오른쪽으로 완전히 나감
        position.x + radius < WORLD_LEFT ||    // 왼쪽으로 완전히 나감
        position.y - radius > WORLD_TOP ||     // 위로 완전히 나감  
        position.y + radius < WORLD_BOTTOM);   // 아래로 완전히 나감
}

void UGameManager::AddScore(int points)
{
    Score += points;
}

void UGameManager::NextLevel()
{
    Level++;
    LevelTimer = 0.0f;
    EnemiesSpawnedThisLevel = 0;

    // 난이도 증가
    UpdateDifficulty();
}

void UGameManager::UpdateDifficulty()
{
    // 레벨에 따른 난이도 조정
    CurrentEnemySpawnRate = BaseEnemySpawnRate * std::pow(0.9f, Level - 1);
    EnemySpeedMultiplier = 1.0f + (Level - 1) * 0.15f;
    MaxEnemiesPerLevel = 20 + Level * 5;

    // 최소/최대값 제한
    CurrentEnemySpawnRate = max(0.5f, CurrentEnemySpawnRate);
    EnemySpeedMultiplier = min(3.0f, EnemySpeedMultiplier);
}

void UGameManager::CheckLevelCompletion()
{
    // 일정 시간이 지나고 모든 적을 처치했으면 다음 레벨
    if (LevelTimer > 30.0f && Enemies.empty() &&
        EnemiesSpawnedThisLevel >= MaxEnemiesPerLevel)
    {
        NextLevel();
    }
}

bool UGameManager::ShouldDropItem(UEnemy* enemy)
{
    // 적 타입과 레벨에 따른 드롭 확률
    float dropChance = 0.1f + Level * 0.02f;
    return RandomFloat(RandomGen) < dropChance;
}


int UGameManager::SelectItemType()
{
	int itemTypeCount = 4; // FlowerShield, BeeMisile, BabyBug, BeanBug
    return RandomInt(RandomGen) % itemTypeCount;
}

std::string UGameManager::ItemTypeToString(EItemType itemType)
{
    switch (itemType)
    {
    case EItemType::FlowerShield:
        return "FlowerShield";
    case EItemType::BeeMisile:
        return "BeeMisile";
    case EItemType::BabyBug:
        return "BabyBug";
    case EItemType::BeanBug:
        return "BeanBug";
    default:
        return "Unknown";
    }
}

int UGameManager::GetTotalObjectCount() const
{
    return 1 + Enemies.size() + Items.size()/* + Projectiles.size()*/;
}

void UGameManager::GetObjectCounts(int& enemies, int& items, int& projectiles, int& effects) const
{
    enemies = Enemies.size();
    items = Items.size();
    /*projectiles = Projectiles.size();
    effects = Effects.size();*/
}
