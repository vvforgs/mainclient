#include "Common.hlsli"

// Constant Buffer for displacement
cbuffer cbDisplacement : register(b0)
{
    float4 g_DisplacementScales;
    float4 g_DisplacementOffsets;
}

// Displacement map texture
Texture2D g_DisplacementMap : register(t0);
SamplerState g_samHeightmap : register(s0);

// Input structures
struct DS_INPUT
{
    float3 Position     : POSITION;
    float3 Normal       : NORMAL;
    float2 TexCoord     : TEXCOORD0;
    float2 TexCoord1    : TEXCOORD1;
    float4 Color        : COLOR;
};

// Output structure
struct DS_OUTPUT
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

// Patch constant data
struct HS_CONSTANT_DATA_OUTPUT
{
    float EdgeTessFactor[4]    : SV_TessFactor;
    float InsideTessFactor[2]  : SV_InsideTessFactor;
};

// Helper function to calculate displaced position
float3 CalculateDisplacedPosition(float2 texCoord, float3 position, float3 normal)
{
    // Sample displacement map
    float height = g_DisplacementMap.SampleLevel(g_samHeightmap, texCoord, 0).r;
    
    // Apply displacement scales and offsets
    height = height * g_DisplacementScales.x + g_DisplacementOffsets.x;
    
    // Displace position along normal
    return position + normal * height;
}

// Helper function to calculate normal from heightmap
float3 CalculateDisplacedNormal(float2 texCoord, float2 texelSize)
{
    // Sample heights at neighboring points
    float h0 = g_DisplacementMap.SampleLevel(g_samHeightmap, texCoord, 0).r;
    float h1 = g_DisplacementMap.SampleLevel(g_samHeightmap, texCoord + float2(texelSize.x, 0), 0).r;
    float h2 = g_DisplacementMap.SampleLevel(g_samHeightmap, texCoord + float2(0, texelSize.y), 0).r;
    
    // Calculate tangent vectors
    float3 tangent = normalize(float3(texelSize.x, h1 - h0, 0));
    float3 bitangent = normalize(float3(0, h2 - h0, texelSize.y));
    
    // Calculate normal using cross product
    return normalize(cross(tangent, bitangent));
}

[domain("quad")]
DS_OUTPUT main(
    HS_CONSTANT_DATA_OUTPUT input,
    float2 domain : SV_DomainLocation,
    const OutputPatch<DS_INPUT, 4> patch)
{
    DS_OUTPUT Output;
    
    // Bilinear interpolation of patch attributes
    float3 position = lerp(
        lerp(patch[0].Position, patch[1].Position, domain.x),
        lerp(patch[3].Position, patch[2].Position, domain.x),
        domain.y);
        
    float3 normal = lerp(
        lerp(patch[0].Normal, patch[1].Normal, domain.x),
        lerp(patch[3].Normal, patch[2].Normal, domain.x),
        domain.y);
        
    float2 texCoord = lerp(
        lerp(patch[0].TexCoord, patch[1].TexCoord, domain.x),
        lerp(patch[3].TexCoord, patch[2].TexCoord, domain.x),
        domain.y);
        
    float2 texCoord1 = lerp(
        lerp(patch[0].TexCoord1, patch[1].TexCoord1, domain.x),
        lerp(patch[3].TexCoord1, patch[2].TexCoord1, domain.x),
        domain.y);
        
    float4 color = lerp(
        lerp(patch[0].Color, patch[1].Color, domain.x),
        lerp(patch[3].Color, patch[2].Color, domain.x),
        domain.y);
    
    // Calculate displaced position
    float3 displacedPosition = CalculateDisplacedPosition(texCoord, position, normal);
    
    // Calculate new normal based on displacement
    float2 texelSize = float2(1.0f / 1024.0f, 1.0f / 1024.0f); // Assuming 1024x1024 heightmap
    float3 displacedNormal = CalculateDisplacedNormal(texCoord, texelSize);
    
    // Transform to world space
    float4 worldPosition = mul(float4(displacedPosition, 1.0f), g_World);
    Output.WorldPos = worldPosition.xyz;
    Output.Position = mul(worldPosition, g_ViewProj);
    
    // Transform normal to world space
    Output.Normal = normalize(mul(displacedNormal, (float3x3)g_World));
    
    // Pass through texture coordinates and color
    Output.TexCoord = texCoord;
    Output.TexCoord1 = texCoord1;
    Output.Color = color;
    
    // Calculate shadow coordinates
    Output.ShadowCoord = mul(worldPosition, g_ShadowTransform);
    
    // Calculate fog factor
    float fogDistance = length(g_CameraPosition.xyz - worldPosition.xyz);
    Output.FogFactor = saturate((g_FogEnd - fogDistance) / (g_FogEnd - g_FogStart));
    
    return Output;
}
