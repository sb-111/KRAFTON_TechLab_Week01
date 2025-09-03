#include "UPlayer.h"
#include "UItem.h"
#include "UProjectile.h"
#include "TimeManager.h"
#include "InputManager.h"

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
    Location.y += Velocity.y * deltaTime;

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
    // 이동 중일 때만 회전을 업데이트합니다.
    if (Velocity.x != 0.0f || Velocity.y != 0.0f)
    {
        // atan2를 사용하여 velocity 벡터로부터 목표 각도를 계산합니다.
        // atan2(y, x)는 (x, y) 벡터의 각도를 라디안으로 반환합니다.
        float targetZRotationRad = atan2f(-Velocity.x, Velocity.y);
        float targetZRotationDeg = DirectX::XMConvertToDegrees(targetZRotationRad);

        // 회전 보간 로직을 추가
        float currentAngle = Rotation.z;
        float deltaAngle = targetZRotationDeg - currentAngle;

        // 각도 차이를 -180 ~ 180도로 정규화하여 최단 경로를 찾습니다.
        if (deltaAngle > 180.0f)
        {
            deltaAngle -= 360.0f;
        }
        else if (deltaAngle < -180.0f)
        {
            deltaAngle += 360.0f;
        }

        // 보간된 각도로 Rotation을 업데이트합니다.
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
