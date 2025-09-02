#pragma once

class UPrimitive
{
public:
    // 물리 업데이트 함수
    virtual void Update(float deltaTime) = 0;

    // 충돌 감지 함수
    virtual bool CheckCollision(UPrimitive* other) = 0;

    // 가상 소멸자 추가 (메모리 누수 방지)
    virtual ~UPrimitive() {}
};