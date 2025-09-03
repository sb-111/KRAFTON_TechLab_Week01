#pragma once
#include "Primitive.h"
#include "Renderer.h"

class UMesh;
class UShader;
// Abstract
class UGameObject
{
public:
	FVector Location;
	FVector Rotation;
	FVector Scale;

	DirectX::XMMATRIX WorldMatrix;

	FVector Velocity;
	float bIsAlive;
	UGameObject() {}
	UGameObject(FVector location, FVector rotation, FVector velocity, FVector scale = { 1.0f, 1.0f, 1.0f })
		: Location(location), Rotation(rotation), Scale(scale), Velocity(velocity), bIsAlive(true) {
	}

	ID3D11ShaderResourceView* Texture = nullptr;
	UMesh* Mesh = nullptr;
	UShader* Shader = nullptr;

	virtual ~UGameObject() {}
	virtual void BeginPlay() {};
	virtual bool CheckCollision(UGameObject* other);
	virtual void OnCollision(UGameObject* other) = 0;
	virtual void Update(float deltaTime) = 0;
	virtual void Render(URenderer* renderer, ID3D11Buffer* vertexBuffer, UINT numVertices);

	void CalculateWorldMatrix();
};