#pragma once
#include <vector>
#include <algorithm>
#include <random>
#include "pch.h"
#include "UItem.h"

class URenderer;
class UGameObject;
class UPlayer;
class UEnemy;
class UItem;
class UProjectile;

enum class EGameState
{
    MAIN,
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

    // 초기화 및 정리
    void Initialize(ID3D11Buffer* sphereBuffer, UINT sphereVertCount, URenderer* renderer);
    void Cleanup();

    // 게임 제어
    void StartGame();
    void GameOver();

    // 업데이트
    void Update();
    void UpdateGameplay();
    void UpdateMain();
    void UpdateGameOver();

    // 렌더링
    void BeginRender(URenderer* renderer);
    void Render(URenderer* renderer);
    void RenderGameObjects(URenderer* renderer);
    void EndRender(URenderer* renderer);

    // 입력 처리
    void ProcessKeyboardInput();
    void HandleMainInput();
    void HandleGameplayInput();
    void HandleGameOverInput();

    // 오브젝트 생성
    void SpawnEnemy();
    void SpawnItem();
    void SpawnProjectile(EItemType type, UGameObject* owner);

    // 오브젝트 관리
    void RemoveDeadObjects();
    void ClearAllObjects();
    void CheckBoundaries();
    bool IsOutOfWorld(UGameObject* obj) const;

    // 충돌 처리
    void CheckCollisions();
    void HandlePlayerEnemyCollision(UPlayer* player, UEnemy* enemy);
    void HandlePlayerItemCollision(UPlayer* player, UItem* item);
    void HandleProjectileEnemyCollision(UProjectile* projectile, UEnemy* enemy);

    // 게임 로직
    void AddScore(int points);
    void NextLevel();
    void UpdateDifficulty();
    void CheckLevelCompletion();

    // Getter 함수들
    EGameState GetState() const { return CurrentState; }
    int GetScore() const { return Score; }
    int GetLevel() const { return Level; }
    UPlayer* GetPlayer() { return Player; }

    // 적 패턴 생성
    void CreateEnemyWave(int waveType);
    void SpawnEnemyFormation(int formationType);

    // 아이템 드롭 확률
    bool ShouldDropItem(UEnemy* enemy);
    int SelectItemType();
    std::string ItemTypeToString(EItemType itemType);

    // 디버그 정보
    int GetTotalObjectCount() const;
    void GetObjectCounts(int& enemies, int& items, int& projectiles, int& effects) const;

private:
    UGameManager();

	EGameState CurrentState = EGameState::PLAYING;
    EGameState PreviousState = EGameState::PLAYING;

	// 게임 오브젝트 관리
	UPlayer* Player;
    class UBackGround* bg;
	std::vector<UEnemy*> Enemies;
	std::vector<UItem*> Items;
	std::vector<UProjectile*> Projectiles;

    // 게임 데이터
    int Score = 0;
    int Level = 1;
    float GameTime = 0.0f;
    float LevelTimer = 0.0f;

    // 스폰 타이머
    float EnemySpawnTimer;
    float ItemSpawnTimer;
    float NextEnemySpawn;
    float NextItemSpawn;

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

    // 렌더링 리소스
    ID3D11Buffer* SphereVertexBuffer;
    UINT SphereVertexCount;
    URenderer* Renderer;

    const float WORLD_LEFT = -1.0f;
    const float WORLD_RIGHT = 1.0f;
    const float WORLD_TOP = 1.0f;
    const float WORLD_BOTTOM = -1.0f;
};

