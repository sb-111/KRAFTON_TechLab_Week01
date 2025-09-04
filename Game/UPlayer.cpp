#include "UPlayer.h"
#include "UItem.h"
#include "UProjectile.h"
#include "UTimeManager.h"
#include "UInputManager.h"
#include "UResourceManager.h"

void UPlayer::BeginPlay()
{
    Texture = UResourceManager::Instance().GetTextures(L"Player");
    Mesh = UResourceManager::Instance().GetMesh(L"Cube");
    Shader = UResourceManager::Instance().GetShader(L"Default");
}

void UPlayer::OnCollision(UGameObject* other)
{
    // other가 아이템이면서 플라워 쉴드면 무적 처리
    
    if (typeid(*other) == typeid(UItem) &&
        dynamic_cast<UItem*>(other)->GetItemType() == EItemType::FlowerShield)
    {
        this->SetInvulnerable(true);
    }
}

void UPlayer::Update(float deltaTime)
{
	auto input = UInputManager::Instance();

	bool left = input.IsKeyPressed(VK_LEFT) || input.IsKeyPressed('A');
	bool right = input.IsKeyPressed(VK_RIGHT) || input.IsKeyPressed('D');
	bool up = input.IsKeyPressed(VK_UP) || input.IsKeyPressed('W');
	bool down = input.IsKeyPressed(VK_DOWN) || input.IsKeyPressed('S');

	HandleInput(left, right, up, down, deltaTime);

    Location.x += Velocity.x * deltaTime;
    if (this->Location.x > 1.0f - this->Scale.x)
    {
        this->Location.x = 1.0f - this->Scale.x;
    }
    else if (this->Location.x < -1.0f + this->Scale.x)
    {
        this->Location.x = -1.0f + this->Scale.x;
    }
    Location.y += Velocity.y * deltaTime;
    if (this->Location.y > 1.0f - this->Scale.y)
    {
        this->Location.y = 1.0f - this->Scale.y;
    }
    else if (this->Location.y < -1.0f + this->Scale.y)
    {
        this->Location.y = -1.0f + this->Scale.y;
    }
    UpdateRotationFromVelocity();

	CalculateWorldMatrix();
}

void UPlayer::HandleInput(bool left, bool right, bool up, bool down, float deltaTime)
{
    Velocity = { 0.0f, 0.0f, 0.0f };

    if (up)
        Velocity.y += Speed;
    if (down)
        Velocity.y -= Speed;
    if (left)
        Velocity.x -= Speed;
    if (right)
        Velocity.x += Speed;
}

void UPlayer::UpdateRotationFromVelocity()
{
    // 이동 중일 때만 회전을 업데이트
    if (Velocity.x != 0.0f || Velocity.y != 0.0f)
    {
        // atan2를 사용하여 목표 각도 계산
        float targetZRotationRad = atan2f(-Velocity.x, Velocity.y);
        float targetZRotationDeg = DirectX::XMConvertToDegrees(targetZRotationRad);

        float currentAngle = Rotation.z;
        float deltaAngle = targetZRotationDeg - currentAngle;

        if (deltaAngle > 180.0f)
        {
            deltaAngle -= 360.0f;
        }
        else if (deltaAngle < -180.0f)
        {
            deltaAngle += 360.0f;
        }

        // 보간된 각도로 업데이트
        float alpha = 0.2f;
        Rotation.z += deltaAngle * alpha;
    }
}

void UPlayer::SetInvulnerable(bool invulnerable)
{
    this->bIsinvulnerable = invulnerable;
}

bool UPlayer::GetInvulnerable()
{
    return this->bIsinvulnerable;
}
