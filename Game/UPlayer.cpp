#include "UPlayer.h"
#include "TimeManager.h"
#include "InputManager.h"

void UPlayer::OnCollision(UGameObject* other)
{
}

void UPlayer::Update(float deltaTime)
{
	auto input = UInputManager::Instance();

	bool left = input.IsKeyPressed(VK_LEFT) || input.IsKeyPressed('A');
	bool right = input.IsKeyPressed(VK_RIGHT) || input.IsKeyPressed('D');
	bool up = input.IsKeyPressed(VK_UP) || input.IsKeyPressed('W');
	bool down = input.IsKeyPressed(VK_DOWN) || input.IsKeyPressed('S');

	HandleInput(left, right, up, down, deltaTime);
	CalculateWorldMatrix();
}

void UPlayer::HandleInput(bool left, bool right, bool up, bool down, float deltaTime)
{
	if (left)
	{
		this->Location.x -= this->Speed * deltaTime;
	}
	if (right)
	{
		this->Location.x += this->Speed * deltaTime;
	}
	if (up)
	{
		this->Location.y += this->Speed * deltaTime;
	}
	if (down)
	{
		this->Location.y -= this->Speed * deltaTime;
	}
}
