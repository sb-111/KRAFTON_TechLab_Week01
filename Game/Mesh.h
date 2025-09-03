#pragma once
struct FVertexTexture;
class ID3D11Buffer;

class UMesh
{
public:
	UMesh(class ID3D11Device* device);
	void Create(FVertexTexture* vertices, unsigned int byteWidth, unsigned int numVertices);
	void Release();

	ID3D11Buffer* GetBuffer() { return VertexBuffer; }
	unsigned int GetNumVertices() { return NumVertices; }
private:
	ID3D11Device* Device;
	ID3D11Buffer* VertexBuffer;
	unsigned int NumVertices;

};

