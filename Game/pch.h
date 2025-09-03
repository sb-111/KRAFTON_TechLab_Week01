#pragma once

#include <windows.h>

// D3D 사용에 필요한 라이브러리들을 링크합니다.
#pragma comment(lib, "user32")
#pragma comment(lib, "d3d11")
#pragma comment(lib, "d3dcompiler")

// D3D 사용에 필요한 헤더파일들을 포함합니다.
#include <d3d11.h>
#include <d3dcompiler.h>

#ifdef _DEBUG
#pragma comment(lib, "DirectXTex/DirectXTex_debug.lib")
#else
#pragma comment(lib, "DirectXTex/DirectXTex.lib")
#endif
#include <DirectXTex/DirectXTex.h>

// ImGui
#include "ImGui/imgui.h"
#include "ImGui/imgui_internal.h"
#include "ImGui/imgui_impl_dx11.h"
#include "imGui/imgui_impl_win32.h"

#include <map>
#include <string>
#include <cmath>


// 1. Define the triangle vertices
struct FVertexSimple
{
    float x, y, z;    // Position
    float r, g, b, a; // Color
};

struct FVertexTexture
{
    float x, y, z;    // Position
    float u, v;
};

// Structure for a 3D vector
struct FVector
{
    float x, y, z;
    FVector(float _x = 0, float _y = 0, float _z = 0) : x(_x), y(_y), z(_z) {}

    FVector operator*(float scalar) const
    {
        return FVector(x * scalar, y * scalar, z * scalar);
    }

    FVector operator+(const FVector& other) const
    {
        return FVector(x + other.x, y + other.y, z + other.z);
    }

    static FVector Lerp(const FVector& start, const FVector& end, float alpha)
    {
        return start * (1.0f - alpha) + end * alpha;
    }
};

// 화면 경계
const float LEFT_BORDER = -1.0f;
const float RIGHT_BORDER = 1.0f;
const float TOP_BORDER = 1.0f;
const float BOTTOM_BORDER = -1.0f;

// 정적 헬퍼 함수
static inline FVector NormalizeSafe(const FVector& v, float eps = 1e-6f)
{
    const float len2 = v.x * v.x + v.y * v.y + v.z * v.z;
    if (len2 < eps) return FVector{ 0,0,0 };
    const float inv = 1.0f / std::sqrt(len2);
    return FVector{ v.x * inv, v.y * inv, v.z * inv };
}
