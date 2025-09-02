#include "GameManager.h"

UGameManager* UGameManager::Instance = nullptr;

UGameManager* UGameManager::GetInstance()
{
	if (Instance == nullptr)
	{
		Instance = new UGameManager();
	}
	return Instance;
}

void UGameManager::Initialize()
{
}
