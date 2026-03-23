#include "Common.hlsli"

// Constant buffer for grass parameters
cbuffer cbGrassParams : register(b0)
{
    float4 g_WindDirection;    // xyz = direction, w = strength
    float4 g_TimeParams;       // x = time, y = deltaTime, z = windTime, w = unused
    float4 g_LODParams;        // x = min distance, y = max distance, z = min scale, w = max scale
}

// Grass instance data
struct GrassInstance
{
    float4 Position;    // xyz = position, w = random rotation
    float4 Color;       // rgb = color, a = alpha
    float4 Scale;       // xyz = scale, w = bend factor
    float4 Animation;   // x = phase, y = frequency, z = amplitude, w = unused
};

// Input vertex structure
struct VS_INPUT
{
    float3 Position : POSITION;
    float3 Normal   : NORMAL;
    float2 TexCoord : TEXCOORD0;
    uint   InstID   : SV_InstanceID;
};

// Output vertex structure
struct VS_OUTPUT
{
    float4 Position     : SV_POSITION;
    float3 WorldPos     : POSITION;
    float3 Normal       : NORMAL;
    float2 TexCoord     : TEXCOORD0;
    float4 Color        : COLOR0;
    float  WindFactor   : TEXCOORD1;
};

// Calculate wind effect
float3 CalculateWind(float3 position, float4 animation)
{
    float windTime = g_TimeParams.z;
    float phase = animation.x;
    float frequency = animation.y;
    float amplitude = animation.z;
    
    // Primary wind movement
    float windStrength = g_WindDirection.w * amplitude;
    float windEffect = sin(windTime * frequency + phase) * windStrength;
    
    // Secondary movement (adds variation)
    float secondary = cos(windTime * frequency * 0.5f + phase * 2.0f) * windStrength * 0.3f;
    
    return g_WindDirection.xyz * (windEffect + secondary);
}

// Calculate LOD scale based on distance
float CalculateLODScale(float3 position)
{
    float distance = length(position - g_CameraPosition.xyz);
    float t = saturate((distance - g_LODParams.x) / (g_LODParams.y - g_LODParams.x));
    return lerp(g_LODParams.w, g_LODParams.z, t);
}

VS_OUTPUT main(VS_INPUT input)
{
    VS_OUTPUT output = (VS_OUTPUT)0;
    
    // Get instance data
    GrassInstance instance = g_InstanceBuffer[input.InstID];
    
    // Skip inactive instances
    if (instance.Scale.w < 0.0f)
    {
        output.Position = float4(0, 0, 0, 0);
        return output;
    }
    
    // Calculate world position
    float3 position = input.Position;
    
    // Apply scaling
    position *= instance.Scale.xyz * CalculateLODScale(instance.Position.xyz);
    
    // Apply rotation around Y axis
    float cosR = cos(instance.Position.w);
    float sinR = sin(instance.Position.w);
    float3 rotated;
    rotated.x = position.x * cosR - position.z * sinR;
    rotated.y = position.y;
    rotated.z = position.x * sinR + position.z * cosR;
    position = rotated;
    
    // Apply wind effect
    float3 windOffset = CalculateWind(instance.Position.xyz, instance.Animation);
    position += windOffset * position.y; // Apply more wind effect to upper parts
    
    // Transform to world space
    float3 worldPos = position + instance.Position.xyz;
    output.WorldPos = worldPos;
    output.Position = mul(float4(worldPos, 1.0f), g_ViewProj);
    
    // Transform normal
    float3 normal = input.Normal;
    normal = float3(normal.x * cosR - normal.z * sinR,
                   normal.y,
                   normal.x * sinR + normal.z * cosR);
    output.Normal = normalize(normal);
    
    // Pass texture coordinates
    output.TexCoord = input.TexCoord;
    
    // Pass color and wind factor
    output.Color = instance.Color;
    output.WindFactor = length(windOffset);
    
    return output;
}
