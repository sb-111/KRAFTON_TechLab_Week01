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
    if (up)
        this->Location.y += this->Speed * deltaTime;
    if (down)
        this->Location.y -= this->Speed * deltaTime;
    if (left)
        this->Location.x -= this->Speed * deltaTime;
    if (right)
        this->Location.x += this->Speed * deltaTime;


    float targetZRotation = Rotation.z;

    if (up && !left && !right) targetZRotation = 0.0f;
    else if (down && !left && !right) targetZRotation = 180.0f;
    else if (left && !up && !down) targetZRotation = 90.0f;
    else if (right && !up && !down) targetZRotation = 270.0f;
    else if (up && left) targetZRotation = 45.0f;
    else if (up && right) targetZRotation = 315.0f;
    else if (down && left) targetZRotation = 135.0f;
    else if (down && right) targetZRotation = 225.0f;

    float currentAngle = Rotation.z;
    float deltaAngle = targetZRotation - currentAngle;
    if (deltaAngle > 180.0f) 
    {
        deltaAngle -= 360.0f;
    }
    else if (deltaAngle < -180.0f) 
    {
        deltaAngle += 360.0f;
    }
    float alpha = 0.2f;
    float lerpedZ = currentAngle + deltaAngle * alpha;

    Rotation = { 0.0f, 0.0f, lerpedZ };
}
