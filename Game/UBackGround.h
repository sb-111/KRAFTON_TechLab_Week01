#pragma once
#include "UGameObject.h"

class UBackGround : public UGameObject
{
public:
	float UVOffset = 0.f;

	virtual void BeginPlay() override;
	virtual void Update(float deltaTime) override;
	virtual void Render(URenderer* renderer, ID3D11Buffer* vertexBuffer, UINT numVertices) override;
	virtual void OnCollision(UGameObject* other) {}
};

