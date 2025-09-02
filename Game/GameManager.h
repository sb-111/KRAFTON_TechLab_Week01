#pragma once
#include <vector>
#include <algorithm>
#include <random>
#include "pch.h"

class URenderer;

enum class EGameState
{
    PLAYING,
    GAME_OVER
};

class UGameManager
{
public:
    static UGameManager& Instance() {
        static UGameManager inst;
        return inst;
    }

    void Initialize();
    void Update(float DeltaTime);
    void Render(URenderer* Renderer);
    void Cleanup();

    // 게임 제어
    void StartGame();
    void PauseGame();
    void ResumeGame();
    void GameOver();

    // 오브젝트 관리
    void SpawnEnemy();
    void SpawnItem();
    //void SpawnProjectile(Projectile::ProjectileType type, FVector pos, FVector dir, GameObject* owner);
    void RemoveDeadObjects();

    // 충돌 처리
    void CheckCollisions();

    // 점수 및 레벨
    void AddScore(int Points);
    void NextLevel();
    int GetScore() const { return Score; }
    int GetLevel() const { return Level; }

    // 입력 처리
    void ProcessInput(MSG* Msg);

private:
    UGameManager();

	EGameState CurrentState = EGameState::PLAYING;
    EGameState PreviousState = EGameState::PLAYING;

	// 게임 오브젝트 관리
	//LadyBug* Player;
	//std::vector<Enemy*> Enemies;
	//std::vector<Item*> Items;
	//std::vector<Projectile*> Projectiles;

    // 게임 데이터
    int Score = 0;
    int HighScore = 0;
    int Level = 1;
    float GameTime = 0.0f;
    float LevelTimer = 0.0f;

    // 스폰 타이머
    float EnemySpawnTimer = 0.0f;
    float ItemSpawnTimer = 0.0f;
    float NextEnemySpawn = 2.0f;
    float NextItemSpawn = 10.0f;

    // 난이도 설정
    float BaseEnemySpawnRate = 2.0f;
    float CurrentEnemySpawnRate = 2.0f;
    float EnemySpeedMultiplier = 1.0f;
    int MaxEnemiesPerLevel = 20;
    int EnemiesSpawnedThisLevel = 0;

    // 랜덤 생성기
    std::mt19937 RandomGen;
    std::uniform_real_distribution<float> RandomFloat;
    std::uniform_int_distribution<int> RandomInt;
};

