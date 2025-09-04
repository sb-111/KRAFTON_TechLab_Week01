#include "UResourceManager.h"
#include "UMesh.h"
#include "UShader.h"

UResourceManager::~UResourceManager()
{
	for (auto texture : Textures)
	{
		if (texture.second)
		{
			texture.second->Release();
		}
	}
	Textures.clear();

	for (auto mesh : Meshs)
	{
		if (mesh.second)
		{
			mesh.second->Release();
		}
	}
	Meshs.clear();

	for (auto shader : Shaders)
	{
		if (shader.second)
		{
			shader.second->Release();
		}
	}
	Shaders.clear();
}

void UResourceManager::Initialize(ID3D11Device* device)
{
	Device = device;

	CreateDefaultTextures();
	CreateDefaultMesh();
	CreateDefaultShader();
}

ID3D11ShaderResourceView* UResourceManager::GetTextures(const std::wstring& Name)
{
	if (Textures.find(Name) == Textures.end())
	{
		LoadTextures(Name);
	}

	if (Textures.find(Name) != Textures.end())
	{
		return Textures[Name];
	}
}

void UResourceManager::LoadTextures(const std::wstring& Name)
{
    DirectX::TexMetadata md;
    DirectX::ScratchImage img;

	const std::wstring FileName = Name + L".png";
    HRESULT hr = DirectX::LoadFromWICFile(FileName.c_str(), DirectX::WIC_FLAGS_NONE, &md, img);
	if(SUCCEEDED(hr))
	{
		hr = DirectX::CreateShaderResourceView(Device, img.GetImages(), img.GetImageCount(), md, &Textures[Name]);
	}
}

UMesh* UResourceManager::GetMesh(const std::wstring& Name)
{
	return Meshs[Name];
}

UShader* UResourceManager::GetShader(const std::wstring& Name)
{
	return Shaders[Name];
}

void UResourceManager::CreateDefaultTextures()
{
	GetTextures(L"Player");
	GetTextures(L"Enemy");
	GetTextures(L"Map");
}

void UResourceManager::CreateDefaultMesh()
{
	UMesh* mesh = new UMesh(Device);

	FVertexTexture cube_vertices[] =
	{
		// Front face (Z+)
		{ -1.0f, -1.0f,  1.0f, 0.0f, 1.0f }, // Bottom-left
		{ -1.0f,  1.0f,  1.0f, 0.0f, 0.0f }, // Top-left
		{  1.0f, -1.0f,  1.0f, 1.0f, 1.0f }, // Bottom-right
		{ -1.0f,  1.0f,  1.0f, 0.0f, 0.0f }, // Top-left
		{  1.0f,  1.0f,  1.0f, 1.0f, 0.0f }, // Top-right
		{  1.0f, -1.0f,  1.0f, 1.0f, 1.0f }, // Bottom-right

		// Back face (Z-)
		{ -1.0f, -1.0f, -1.0f, 0.0f, 0.0f },
		{  1.0f, -1.0f, -1.0f, 0.0f, 0.0f },
		{ -1.0f,  1.0f, -1.0f, 0.0f, 0.0f },
		{ -1.0f,  1.0f, -1.0f, 0.0f, 0.0f },
		{  1.0f, -1.0f, -1.0f, 0.0f, 0.0f },
		{  1.0f,  1.0f, -1.0f, 0.0f, 0.0f },

		// Left face (X-)
		{ -1.0f, -1.0f, -1.0f, 0.0f, 0.0f },
		{ -1.0f,  1.0f, -1.0f, 0.0f, 0.0f },
		{ -1.0f, -1.0f,  1.0f, 0.0f, 0.0f },
		{ -1.0f,  1.0f, -1.0f, 0.0f, 0.0f },
		{ -1.0f,  1.0f,  1.0f, 0.0f, 0.0f },
		{ -1.0f, -1.0f,  1.0f, 0.0f, 0.0f },

		// Right face (X+)
		{  1.0f, -1.0f, -1.0f, 0.0f, 0.0f },
		{  1.0f, -1.0f,  1.0f, 0.0f, 0.0f },
		{  1.0f,  1.0f, -1.0f, 0.0f, 0.0f },
		{  1.0f,  1.0f, -1.0f, 0.0f, 0.0f },
		{  1.0f, -1.0f,  1.0f, 0.0f, 0.0f },
		{  1.0f,  1.0f,  1.0f, 0.0f, 0.0f },

		// Top face (Y+)
		{ -1.0f,  1.0f, -1.0f, 0.0f, 0.0f },
		{ -1.0f,  1.0f,  1.0f, 0.0f, 0.0f },
		{  1.0f,  1.0f, -1.0f, 0.0f, 0.0f },
		{ -1.0f,  1.0f,  1.0f, 0.0f, 0.0f },
		{  1.0f,  1.0f,  1.0f, 0.0f, 0.0f },
		{  1.0f,  1.0f, -1.0f, 0.0f, 0.0f },

		// Bottom face (Y-)
		{ -1.0f, -1.0f, -1.0f, 0.0f, 0.0f },
		{ -1.0f, -1.0f,  1.0f, 0.0f, 0.0f },
		{  1.0f, -1.0f, -1.0f, 0.0f, 0.0f },
		{ -1.0f, -1.0f,  1.0f, 0.0f, 0.0f },
		{  1.0f, -1.0f,  1.0f, 0.0f, 0.0f },
		{  1.0f, -1.0f, -1.0f, 0.0f, 0.0f },
	};

	UINT numVertices = sizeof(cube_vertices) / sizeof(FVertexTexture);
	mesh->Create(cube_vertices, sizeof(cube_vertices), numVertices);

	Meshs.insert({L"Cube", mesh});
}

void UResourceManager::CreateDefaultShader()
{
	UShader* shader = new UShader(Device);

	std::vector<D3D11_INPUT_ELEMENT_DESC> layout = 
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

	shader->Create(L"ShaderW1.hlsl", layout, sizeof(FVertexTexture));
	
	Shaders.insert({ L"Default", shader });
}
