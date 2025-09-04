#include "pch.h"
#include "UMesh.h"

UMesh::UMesh(ID3D11Device* device): Device(device) {}

void UMesh::Create(FVertexTexture* vertices, unsigned int byteWidth, unsigned int numVertices)
{
    NumVertices = numVertices;

    D3D11_BUFFER_DESC vertexbufferdesc = {};
    vertexbufferdesc.ByteWidth = byteWidth;
    vertexbufferdesc.Usage = D3D11_USAGE_IMMUTABLE; // will never be updated 
    vertexbufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA vertexbufferSRD = { vertices };

    Device->CreateBuffer(&vertexbufferdesc, &vertexbufferSRD, &VertexBuffer);
}

void UMesh::Release()
{
    VertexBuffer->Release();
}
