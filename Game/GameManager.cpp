#include "GameManager.h"
#include "InputManager.h"
#include "TimeManager.h"
#include "GameObject.h"
#include "UPlayer.h"
#include "Renderer.h"
//#include "Enemy.h"
//#include "Item.h"
//#include "Projectile.h"
#include <ctime>
#include <cmath>

UGameManager::UGameManager()
    : CurrentState(EGameState::MAIN)
    , PreviousState(EGameState::MAIN)
    , Player(nullptr)
    , Score(0)
    , Level(1)
    , BaseEnemySpawnRate(2000.0f)
    , CurrentEnemySpawnRate(2000.0f)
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


void UGameManager::Initialize(ID3D11Buffer* sphereBuffer, UINT sphereVertCount)
{
    SphereVertexBuffer = sphereBuffer;
    SphereVertexCount = sphereVertCount;

    // 랜덤 시드 설정
    RandomGen.seed(static_cast<unsigned int>(time(nullptr)));

    // 타이머 설정
    SetupTimers();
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

    // 게임 변수 초기화
    Score = 0;
    Level = 1;
    EnemiesSpawnedThisLevel = 0;

    // 난이도 초기화
    CurrentEnemySpawnRate = BaseEnemySpawnRate;
    EnemySpeedMultiplier = 1.0f;

    //// 타이머 시작
    //TIME->StartTimer("EnemySpawn");
    //TIME->StartTimer("ItemSpawn");
    //TIME->StartTimer("LevelCheck");

    CurrentState = EGameState::PLAYING;
}

void UGameManager::GameOver()
{
    CurrentState = EGameState::GAME_OVER;

    // 타이머들 정지
    //TIME->StopTimer("EnemySpawn");
    //TIME->StopTimer("ItemSpawn");
    //TIME->StopTimer("LevelCheck");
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

    float deltaTime = UTimeManager::Instance().GetDeltaTime();

    // 플레이어 업데이트
    if (Player)
    {
        Player->Update(deltaTime);
    }

    // 적 업데이트
    //for (auto enemy : Enemies)
    //{
    //    if (enemy && enemy->bIsAlive)
    //    {
    //        enemy->Update(deltaTime);
    //    }
    //}

    // 아이템 업데이트
    //for (auto item : Items)
    //{
    //    if (item && item->bIsAlive)
    //    {
    //        item->Update(deltaTime);
    //    }
    //}

    // 투사체 업데이트
    //for (auto projectile : Projectiles)
    //{
    //    if (projectile && projectile->bIsAlive)
    //    {
    //        projectile->Update(deltaTime);
    //    }
    //}

    // 효과 업데이트
    //for (auto effect : Effects)
    //{
    //    if (effect && effect->bIsAlive)
    //    {
    //        effect->Update(deltaTime);
    //    }
    //}

    // 충돌 체크
    CheckCollisions();

    // 경계 체크
    CheckBoundaries();

    // 죽은 오브젝트 제거
    RemoveDeadObjects();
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
        //RenderEffects(renderer);
    }
}

void UGameManager::RenderGameObjects(URenderer* renderer)
{
    // 플레이어 렌더링
    if (Player && Player->bIsAlive)
    {
        Player->Render(renderer, SphereVertexBuffer, SphereVertexCount);
    }

    // 적 렌더링
    //for (auto enemy : Enemies)
    //{
    //    if (enemy && enemy->bIsAlive)
    //    {
    //        enemy->Render(renderer, SphereVertexBuffer, SphereVertexCount);
    //    }
    //}

    //// 아이템 렌더링
    //for (auto item : Items)
    //{
    //    if (item && item->bIsAlive)
    //    {
    //        item->Render(renderer, SphereVertexBuffer, SphereVertexCount);
    //    }
    //}

    //// 투사체 렌더링
    //for (auto projectile : Projectiles)
    //{
    //    if (projectile && projectile->bIsAlive)
    //    {
    //        projectile->Render(renderer, SphereVertexBuffer, SphereVertexCount);
    //    }
    //}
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

	float deltaTime = UTimeManager::Instance().GetDeltaTime();

    Player->HandleInput(left, right, up, down, deltaTime);
}


void UGameManager::HandleGameOverInput()
{
    if (UInputManager::Instance().IsKeyJustPressed(VK_SPACE))
    {
        CurrentState = EGameState::MAIN;
    }
}

void UGameManager::SpawnEnemy()
{
    // 레벨에 따른 적 타입 선택
    //int enemyTypeMax = std::min(4, 1 + Level / 3);
    //int enemyType = RandomInt(RandomGen) % enemyTypeMax;
    //
    //Enemy* newEnemy = new Enemy(static_cast<Enemy::EnemyType>(enemyType));
    //
    //// 스피드 배율 적용
    //newEnemy->Velocity.y *= EnemySpeedMultiplier;
    //
    //// 위치 설정
    //newEnemy->SetRandomStartPosition();
    //
    //Enemies.push_back(newEnemy);
    //EnemiesSpawnedThisLevel++;
}

void UGameManager::SpawnItem()
{
    //int itemType = SelectItemType();
    //Item* newItem = new Item(static_cast<Item::ItemType>(itemType));
    //
    //// 랜덤 위치 설정
    //float x = WORLD_LEFT + (WORLD_RIGHT - WORLD_LEFT) * RandomFloat(RandomGen);
    //float y = WORLD_TOP;
    //newItem->Location = FVector(x, y, 0.0f);
    //
    //Items.push_back(newItem);
}

void UGameManager::SpawnProjectile(int type, FVector position, FVector direction, GameObject* owner)
{
    /*Projectile* newProjectile = new Projectile(
        static_cast<Projectile::ProjectileType>(type),
        position,
        direction,
        owner
    );

    Projectiles.push_back(newProjectile);*/
}

//void UGameManager::SpawnEffect(int type, FVector position)
//{
//}

void UGameManager::CheckCollisions()
{
}

void UGameManager::RemoveDeadObjects()
{
}

void UGameManager::ClearAllObjects()
{
    if (Player)
    {
        delete Player;
        Player = nullptr;
    }

    /*for (auto enemy : Enemies) delete enemy;
    for (auto item : Items) delete item;
    for (auto projectile : Projectiles) delete projectile;
    for (auto effect : Effects) delete effect;

    Enemies.clear();
    Items.clear();
    Projectiles.clear();
    Effects.clear();*/
}

void UGameManager::CheckBoundaries()
{
}

void UGameManager::AddScore(int points)
{
}

void UGameManager::NextLevel()
{
}

void UGameManager::UpdateDifficulty()
{
}

void UGameManager::CheckLevelCompletion()
{
}

void UGameManager::CreateEnemyWave(int waveType)
{
}

void UGameManager::SpawnEnemyFormation(int formationType)
{
}

int UGameManager::SelectItemType()
{
    return 0;
}

int UGameManager::GetTotalObjectCount() const
{
    return 0;
}

void UGameManager::GetObjectCounts(int& enemies, int& items, int& projectiles, int& effects) const
{
}

void UGameManager::SetupTimers()
{
}