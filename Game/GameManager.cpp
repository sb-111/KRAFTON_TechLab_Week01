#include "GameManager.h"
#include "InputManager.h"
#include "GameObject.h"
//#include "LadyBug.h"
//#include "Enemy.h"
//#include "Item.h"
//#include "Projectile.h"
#include <ctime>
#include <cmath>

UGameManager::UGameManager()
    : CurrentState(EGameState::MAIN)
    , PreviousState(EGameState::MAIN)
    //, Player(nullptr)
    , Score(0)
    //, HighScore(0)
    , Level(1)
    , BaseEnemySpawnRate(2000.0f)  // 밀리초 단위
    , CurrentEnemySpawnRate(2000.0f)
    , EnemySpeedMultiplier(1.0f)
    , MaxEnemiesPerLevel(20)
    , EnemiesSpawnedThisLevel(0)
    , RandomGen(std::random_device{}())
    , RandomFloat(0.0f, 1.0f)
    , RandomInt(0, 100)
    //, SphereVertexBuffer(nullptr)
    //, SphereVertexCount(0)
{
}


void UGameManager::Initialize()
{
    // 하이스코어 로드 (파일이나 레지스트리에서)
    //HighScore = 0; // TODO: 파일에서 로드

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
    //Player = new LadyBug();
    //Player->Location = FVector(0.0f, -0.5f, 0.0f);

    //// 게임 변수 초기화
    //Score = 0;
    //Level = 1;
    //EnemiesSpawnedThisLevel = 0;

    //// 난이도 초기화
    //CurrentEnemySpawnRate = BaseEnemySpawnRate;
    //EnemySpeedMultiplier = 1.0f;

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

    //// 하이스코어 업데이트
    //if (Score > HighScore)
    //{
    //    HighScore = Score;
    //    // TODO: 파일에 저장
    //}
}

void UGameManager::Update()
{
    // 입력 업데이트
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
    //if (!Player || Player->Lives <= 0)
    //{
    //    GameOver();
    //    return;
    //}

    //float deltaTime = DELTA_TIME;

    // 플레이어 업데이트
    //if (Player)
    //{
    //    Player->Update(deltaTime);
    //}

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
    //CheckCollisions();

    // 경계 체크
    //CheckBoundaries();

    // 죽은 오브젝트 제거
    RemoveDeadObjects();
}

void UGameManager::UpdateMain()
{
}

void UGameManager::UpdateGameOver()
{
}

void UGameManager::Render(URenderer* renderer)
{
}

void UGameManager::RenderGameObjects(URenderer* renderer)
{
}

void UGameManager::RenderEffects(URenderer* renderer)
{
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
    if (UInputManager::Instance().IsKeyJustPressed(VK_SPACE))
    {
        StartGame();
    }
}

void UGameManager::HandleGameplayInput()
{
    //if (!Player) return;

    //InputManager* input = InputManager::GetInstance();

    //// 이동
    //bool left = input->IsKeyPressed(VK_LEFT) || input->IsKeyPressed('A');
    //bool right = input->IsKeyPressed(VK_RIGHT) || input->IsKeyPressed('D');
    //bool up = input->IsKeyPressed(VK_UP) || input->IsKeyPressed('W');
    //bool down = input->IsKeyPressed(VK_DOWN) || input->IsKeyPressed('S');

    //Player->HandleInput(left, right, up, down);
}


void UGameManager::HandleGameOverInput()
{
    //if (InputManager::GetInstance()->IsKeyJustPressed(VK_SPACE))
    //{
    //    CurrentState = GameState::MENU;
    //}
}

void UGameManager::SpawnEnemy()
{
}

void UGameManager::SpawnItem()
{
}

//void UGameManager::SpawnProjectile(int type, FVector position, FVector direction, GameObject* owner)
//{
//}

void UGameManager::SpawnEffect(int type, FVector position)
{
}

void UGameManager::RemoveDeadObjects()
{
}

void UGameManager::ClearAllObjects()
{
    /*if (Player)
    {
        delete Player;
        Player = nullptr;
    }

    for (auto enemy : Enemies) delete enemy;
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

void UGameManager::HandleSlowMotion(float duration, float scale)
{
}

