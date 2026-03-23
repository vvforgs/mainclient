#include "Common.hlsli"

// Constant Buffer for per-frame data
cbuffer cbPerFrame : register(b0)
{
    matrix g_ViewProj;
    float4 g_CameraPosition;
    float4 g_LightDirection;
    float4 g_LightColor;
    float4 g_AmbientColor;
    float  g_Time;
    float3 g_WindDirection;
}

// Constant Buffer for per-instance data
cbuffer cbPerInstance : register(b1)
{
    matrix g_World;
    float4 g_TerrainScale;
    float4 g_TextureScale;
    float4 g_HeightScale;
}

// Input vertex structure
struct VS_INPUT
{
    float3 Position     : POSITION;
    float3 Normal       : NORMAL;
    float2 TexCoord     : TEXCOORD0;
    float2 TexCoord1    : TEXCOORD1;    // For lightmap
    float4 Color        : COLOR;
    
    // Instance data
    matrix WorldInstance : WORLD;
    float4 ColorInstance : COLOR1;
    float2 TexScaleInstance : TEXCOORD2;
    float2 TexOffsetInstance : TEXCOORD3;
};

// Output vertex structure
struct VS_OUTPUT
{
    float4 Position     : SV_POSITION;
    float3 WorldPos     : POSITION;
    float3 Normal       : NORMAL;
    float2 TexCoord     : TEXCOORD0;
    float2 TexCoord1    : TEXCOORD1;
    float4 Color        : COLOR0;
    float4 ShadowCoord  : TEXCOORD2;
    float  FogFactor    : FOG;
};

// Vertex shader main function
VS_OUTPUT main(VS_INPUT input)
{
    VS_OUTPUT output = (VS_OUTPUT)0;
    
    // Calculate instance transformation
    matrix worldMatrix = mul(g_World, input.WorldInstance);
    
    // Transform position
    float4 worldPosition = mul(float4(input.Position, 1.0f), worldMatrix);
    output.WorldPos = worldPosition.xyz;
    output.Position = mul(worldPosition, g_ViewProj);
    
    // Transform normal
    output.Normal = normalize(mul(input.Normal, (float3x3)worldMatrix));
    
    // Pass texture coordinates
    output.TexCoord = input.TexCoord * input.TexScaleInstance + input.TexOffsetInstance;
    output.TexCoord1 = input.TexCoord1;
    
    // Calculate color
    output.Color = input.Color * input.ColorInstance;
    
    // Calculate shadow coordinates
    output.ShadowCoord = mul(worldPosition, g_ShadowTransform);
    
    // Calculate fog factor
    float fogDistance = length(g_CameraPosition.xyz - worldPosition.xyz);
    output.FogFactor = saturate((g_FogEnd - fogDistance) / (g_FogEnd - g_FogStart));
    
    return output;
}
