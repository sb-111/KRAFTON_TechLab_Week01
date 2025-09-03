#include "ResourceManager.h"

void UResourceManager::Initialize(ID3D11Device* device)
{
	Device = device;
}

ID3D11ShaderResourceView* UResourceManager::GetTextures(const std::wstring& Name)
{
	if (Textures.find(Name) == Textures.end())
	{
		LoadTextures(Name);
	}
	return Textures[Name];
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

void UResourceManager::CreateDefaultResources()
{

}

void UResourceManager::CreateDefaultTextures()
{
	//...
}
