#ifndef __COMMON_SHADER_H__
#define __COMMON_SHADER_H__

// Constants
static const float PI = 3.14159265359f;
static const float EPSILON = 1e-6f;

// Common buffer structures
cbuffer PerFrame : register(b0)
{
    float4x4 ViewMatrix;
    float4x4 ProjectionMatrix;
    float3 CameraPosition;
    float Time;
    float2 ScreenSize;
    float2 pad1;
}

cbuffer PerObject : register(b1)
{
    float4x4 WorldMatrix;
    float4 MaterialColor;
    float4 MaterialProperties; // x: metallic, y: roughness, z: ao, w: emissive
}

// Common vertex input structures
struct VS_INPUT
{
    float3 Position : POSITION;
    float3 Normal : NORMAL;
    float2 TexCoord : TEXCOORD0;
    float3 Tangent : TANGENT;
    float4 Color : COLOR0;
};

struct VS_OUTPUT
{
    float4 Position : SV_POSITION;
    float3 WorldPos : POSITION;
    float3 Normal : NORMAL;
    float2 TexCoord : TEXCOORD0;
    float3 Tangent : TANGENT;
    float4 Color : COLOR0;
};

// Common functions
float3 TransformPosition(float3 pos, float4x4 mat)
{
    return mul(float4(pos, 1.0f), mat).xyz;
}

float3 TransformNormal(float3 normal, float4x4 mat)
{
    return normalize(mul(float4(normal, 0.0f), mat).xyz);
}

float3 CalculateTangentSpaceNormal(float3 normal, float3 tangent, float2 texCoord)
{
    float3 binormal = cross(normal, tangent);
    float3x3 TBN = float3x3(tangent, binormal, normal);
    return normalize(mul(normal, TBN));
}

#endif // __COMMON_SHADER_H__
