#include "UGameManager.h"
#include "UInputManager.h"
#include "UTimeManager.h"
#include "UObjectManager.h"
#include "USoundManager.h"
#include "URenderer.h"
#include "UGameObject.h"
#include "UPlayer.h"
#include "UEnemy.h"
#include "UProjectile.h"
#include "UFlowerShieldProjectile.h"
#include "UBeeMisileProjectile.h"
#include "UBabyBugProjectile.h"
#include "UBeanBugProjectile.h"
#include "UBackGround.h"
#include <ctime>
#include <cmath>

UGameManager::UGameManager()
    : CurrentState(EGameState::MAIN)
    , PreviousState(EGameState::MAIN)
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
    , RandomGen(std::random_device{}())
    , RandomFloat(0.0f, 1.0f)
    , RandomInt(0, 100)
    , VertexBuffer(nullptr)
    , VertexCount(0)
{
}


void UGameManager::Initialize(ID3D11Buffer* vertexBuffer, UINT vertexCount, URenderer* renderer)
{
    VertexBuffer = vertexBuffer;
    VertexCount = vertexCount;
    Renderer = renderer;

    // 랜덤 시드 설정
    RandomGen.seed(static_cast<unsigned int>(time(nullptr)));

    // 배경 생성
    UObjectManager::Instance().CreateBackGround(Renderer);
}

void UGameManager::StartGame()
{
	UObjectManager::Instance().Cleanup();
	UObjectManager::Instance().Initialize(500, 500, 500);

    // 플레이어 생성
	UObjectManager::Instance().SpawnPlayer();
    UObjectManager::Instance().GetBackGround()->Texture = Renderer->Textures["Map"];

    // 게임 변수 초기화
    Score = 0;
    Level = 1;

    // 난이도 초기화
    CurrentEnemySpawnRate = BaseEnemySpawnRate;
    EnemySpeedMultiplier = 1.0f;

    CurrentState = EGameState::PLAYING;

    // 배경음 재생
    USoundManager::Instance().PlayBgm("bgm_main");
}

void UGameManager::GameOver()
{
    CurrentState = EGameState::GAME_OVER;
    USoundManager::Instance().StopBgm();
}

void UGameManager::Update()
{
    // 입력 업데이트
    UTimeManager::Instance().Update();
    UInputManager::Instance().Update();
    if (CurrentState == EGameState::PLAYING)
        UObjectManager::Instance().Update();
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
	UPlayer* player = UObjectManager::Instance().GetPlayer();
    if (!player || !player->bIsAlive)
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
    const int enemiesCount = 10;
    if (EnemySpawnTimer >= NextEnemySpawn)
    {
        for (int i = 0; i < enemiesCount; ++i)
        {
			SpawnEnemy();
        }
        EnemySpawnTimer = 0.0f;
        NextEnemySpawn = CurrentEnemySpawnRate * (0.8f + RandomFloat(RandomGen) * 0.4f);
    }

    // 아이템 스폰
    if (ItemSpawnTimer >= NextItemSpawn)
    {
        SpawnItem();
        ItemSpawnTimer = 0.0f;
        NextItemSpawn = 2.0f + RandomFloat(RandomGen) * 4.0f;
    }

    // 충돌 체크
    CheckCollisions();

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
    if (CurrentState == EGameState::MAIN)
    {
        UObjectManager::Instance().RenderBackground(renderer, VertexBuffer, VertexCount);
    }
    else
    {
        RenderGameObjects(renderer);
    }
}

void UGameManager::RenderGameObjects(URenderer* renderer)
{
	UObjectManager::Instance().RenderAllObjects(renderer, VertexBuffer, VertexCount);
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
	UPlayer* Player = UObjectManager::Instance().GetPlayer();
    if (!Player) return;

    UInputManager input = UInputManager::Instance();

    // 이동
    bool left = input.IsKeyPressed(VK_LEFT) || input.IsKeyPressed('A');
    bool right = input.IsKeyPressed(VK_RIGHT) || input.IsKeyPressed('D');
    bool up = input.IsKeyPressed(VK_UP) || input.IsKeyPressed('W');
    bool down = input.IsKeyPressed(VK_DOWN) || input.IsKeyPressed('S');

	float deltaTime = static_cast<float>(UTimeManager::Instance().GetDeltaTime());

    Player->HandleInput(left, right, up, down, deltaTime);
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
    // 랜덤 위치 설정
    float x = WORLD_LEFT + (WORLD_RIGHT - WORLD_LEFT) * RandomFloat(RandomGen);
    float y = WORLD_TOP + 0.025f;  // 화면 위쪽에서 스폰

    FVector enemyPosition = { x, y, 0.0f };

    UEnemy* newEnemy = UObjectManager::Instance().SpawnEnemy(enemyPosition, EnemySpeedMultiplier);
    if (newEnemy)
    {
        newEnemy->Texture = Renderer->Textures["Enemy"];
    }
}

void UGameManager::SpawnItem()
{
    float x = WORLD_LEFT + (WORLD_RIGHT - WORLD_LEFT) * RandomFloat(RandomGen); // -1 ~ 1
    float y = WORLD_TOP - 0.5f;

    float margin = 0.05f;
    if (x < 0) {
        x += margin;
    }
    else {
        x -= margin;
    }

    FVector itemPosition = { x, y, 0.0f };

    int uItemType = SelectItemType();
    EItemType itemType = static_cast<EItemType>(uItemType);

    UItem* newItem = UObjectManager::Instance().SpawnItem(itemType, itemPosition);
    if (newItem)
    {
        std::string itemTypeString = ItemTypeToString(itemType);
        newItem->Texture = Renderer->Textures[itemTypeString];
    }
}

void UGameManager::SpawnProjectile(EItemType type, UGameObject* owner)
{
	if (type == EItemType::BabyBug)
	{
		SpawnBabyBugProjectiles(owner);
		return;
	}

    // 아이템 타입을 투사체 타입으로 변환
    EProjectileType projectileType;
    switch (type)
    {
    case EItemType::FlowerShield:
        projectileType = EProjectileType::FlowerShieldProjectile;
        USoundManager::Instance().PlaySfx("FlowerShield_projectile");
        break;
    case EItemType::BeeMisile:
        projectileType = EProjectileType::BeeMisileProjectile;
        USoundManager::Instance().PlaySfx("beemissile_projectile");
        break;
    case EItemType::BeanBug:
        projectileType = EProjectileType::BeanBugProjectile;
        break;
    default:
        return; // 잘못된 타입
    }

    UProjectile* newProjectile = UObjectManager::Instance().SpawnProjectile(projectileType, owner);
    if (newProjectile)
    {
        // 투사체별로 텍스처 설정
        std::string textureKey = ProjectileTypeToString(projectileType);
        newProjectile->Texture = Renderer->Textures[textureKey];
    }
}

void UGameManager::CheckCollisions()
{
	UPlayer* player = UObjectManager::Instance().GetPlayer();
	const auto& enemies = UObjectManager::Instance().GetActiveEnemies();
	const auto& items = UObjectManager::Instance().GetActiveItems();
	const auto& projectiles = UObjectManager::Instance().GetActiveProjectiles();
	if (!player || !player->bIsAlive) return;

    // 플레이어 - 적
	for (const auto& enemy : enemies)
	{
		if (enemy->bIsAlive && player->CheckCollision(enemy.get()))
		{
			HandlePlayerEnemyCollision(player, enemy.get());
		}
	}

    // 플레이어 - 아이템
    for (const auto& item : items)
    {
		if (item->bIsAlive && player->CheckCollision(item.get()))
		{
			HandlePlayerItemCollision(player, item.get());
		}
    }

    // 투사체 - 적
    for (const auto& projectile : projectiles)
    {
        if (projectile && projectile->bIsAlive)
        {
            for (const auto& enemy : enemies)
            {
                if (enemy && enemy->bIsAlive)
                {
                    if (projectile->CheckCollision(enemy.get()))
                    {
                        HandleProjectileEnemyCollision(projectile.get(), enemy.get());
                    }
                }
            }
        }
    }
}

void UGameManager::HandleProjectileEnemyCollision(UProjectile* projectile, UEnemy* enemy)
{
    if (!projectile || !enemy) return;
    AddScore(10 * Level);
    projectile->OnCollision(enemy);
    enemy->OnCollision(projectile);
    USoundManager::Instance().PlaySfx("enemy_dead");
}

void UGameManager::HandlePlayerEnemyCollision(UPlayer* player, UEnemy* enemy)
{
	if (!player || !enemy) return;
	player->OnCollision(enemy);
	enemy->OnCollision(player);

	// 게임 오버
    if (!player->GetInvulnerable())
    {
		GameOver();
    }
}

void UGameManager::HandlePlayerItemCollision(UPlayer* player, UItem* item)
{
	if (!player || !item) return;
    SpawnProjectile(item->GetItemType(), player);
	player->OnCollision(item);
	item->OnCollision(player);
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

    // 난이도 증가
    UpdateDifficulty();
}

void UGameManager::UpdateDifficulty()
{
    // 레벨에 따른 난이도 조정
    CurrentEnemySpawnRate = BaseEnemySpawnRate * std::pow(0.9f, Level - 1);
    EnemySpeedMultiplier = static_cast<float>(Level);

    // 최소/최대값 제한
    CurrentEnemySpawnRate = max(0.5f, CurrentEnemySpawnRate);
    EnemySpeedMultiplier = min(7.0f, EnemySpeedMultiplier);
}

void UGameManager::CheckLevelCompletion()
{
    // 일정 시간이 지나면 다음 레벨
    if (LevelTimer > 15.0f)
    {
        NextLevel();
    }
}

int UGameManager::SelectItemType()
{
	int itemTypeCount = 4; // FlowerShield, BeeMisile, BabyBug, BeanBug
    return RandomInt(RandomGen) % itemTypeCount;
}

std::string UGameManager::ItemTypeToString(EItemType itemType) const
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

std::string UGameManager::ProjectileTypeToString(EProjectileType type) const
{
    switch (type)
    {
    case EProjectileType::FlowerShieldProjectile: 
        return "FlowerShieldProjectile";
    case EProjectileType::BeeMisileProjectile: 
        return "BeeMisileProjectile";
    case EProjectileType::BabyBugProjectile: 
        return "BabyBugProjectile";
    case EProjectileType::BeanBugProjectile: 
        return "BeanBugProjectile";
    default: return "Unknown";
    }
}

void UGameManager::DrawUI()
{
    if (CurrentState == EGameState::GAME_OVER)
    {
        //ImGui::OpenPopup("MyPopup");
    }
}

void UGameManager::SpawnBabyBugProjectiles(UGameObject* owner)
{
    constexpr int NumProjectiles = 20;
    constexpr float AngleStep = 15.0f; // degrees (360/12 = 30도씩 균등 분배)
    constexpr float Speed = 0.5f;
    constexpr float PI = 3.14159265359f;

    for (int i = 0; i < NumProjectiles; ++i)
    {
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
            0.0f  // z는 0으로 유지
        };

        UProjectile* newProjectile = UObjectManager::Instance().SpawnProjectile(EProjectileType::BabyBugProjectile, owner);
		newProjectile->Location = owner->Location;
		newProjectile->Velocity = velocity;
		newProjectile->Scale = { 0.03f, 0.03f, 0.03f };
		static_cast<UBabyBugProjectile*>(newProjectile)->SetOwner(owner);
		static_cast<UBabyBugProjectile*>(newProjectile)->SetDepartTime(0.1f * i);
        static_cast<UBabyBugProjectile*>(newProjectile)->SetCurrentTime(0.0f);

        float targetZRotationRad = atan2f(-newProjectile->Velocity.x, newProjectile->Velocity.y);
        float targetZRotationDeg = DirectX::XMConvertToDegrees(targetZRotationRad);

        float currentAngle = newProjectile->Rotation.z;
        float deltaAngle = targetZRotationDeg - currentAngle;

        if (deltaAngle > 180.0f)
        {
            deltaAngle -= 360.0f;
        }
        else if (deltaAngle < -180.0f)
        {
            deltaAngle += 360.0f;
        }

        newProjectile->Rotation.z += deltaAngle;

        if (newProjectile)
        {
            std::string textureKey = ProjectileTypeToString(EProjectileType::BabyBugProjectile);
            newProjectile->Texture = Renderer->Textures[textureKey];
        }
    }
}
