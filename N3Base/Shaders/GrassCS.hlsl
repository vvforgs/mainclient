#include "Common.hlsli"

// Grass instance data structure
struct GrassInstance
{
    float4 Position;    // xyz = position, w = random rotation
    float4 Color;       // rgb = color, a = alpha
    float4 Scale;       // xyz = scale, w = bend factor
    float4 Animation;   // x = phase, y = frequency, z = amplitude, w = unused
};

// Grass patch data
struct GrassPatch
{
    float4 Center;      // xyz = center position, w = radius
    float4 Density;     // x = grass density, yzw = unused
};

// Constant buffer for grass generation parameters
cbuffer cbGrassParams : register(b0)
{
    float4 g_WindDirection;    // xyz = direction, w = strength
    float4 g_GrassParams;      // x = min height, y = max height, z = min width, w = max width
    float4 g_DensityParams;    // x = min density, y = max density, z = density variation, w = seed
    float4 g_TimeParams;       // x = time, y = deltaTime, z = windTime, w = unused
    uint   g_MaxInstanceCount;
    float3 g_Padding;
}

// Buffers and textures
StructuredBuffer<GrassPatch> g_PatchBuffer : register(t0);
RWStructuredBuffer<GrassInstance> g_InstanceBuffer : register(u0);
Texture2D<float4> g_TerrainHeightmap : register(t1);
Texture2D<float4> g_GrassDistribution : register(t2);

// Random number generation
float Random(float2 st)
{
    return frac(sin(dot(st.xy, float2(12.9898, 78.233))) * 43758.5453123);
}

float3 RandomInCircle(float2 st)
{
    float angle = Random(st) * 2.0f * 3.14159f;
    float radius = sqrt(Random(st + 0.1f));
    return float3(radius * cos(angle), 0.0f, radius * sin(angle));
}

// Calculate grass height based on terrain and distribution map
float CalculateGrassHeight(float2 position)
{
    float2 uv = position / g_TerrainWorldSize.xz;
    float height = g_TerrainHeightmap.SampleLevel(g_samLinear, uv, 0).r;
    float distribution = g_GrassDistribution.SampleLevel(g_samLinear, uv, 0).r;
    
    return height * distribution;
}

// Calculate grass color based on height and position
float4 CalculateGrassColor(float3 position, float height)
{
    float heightFactor = saturate((height - g_GrassParams.x) / (g_GrassParams.y - g_GrassParams.x));
    float randomFactor = Random(position.xz + g_TimeParams.x);
    
    float4 baseColor = lerp(float4(0.2f, 0.5f, 0.1f, 1.0f),    // Dark green
                           float4(0.4f, 0.8f, 0.2f, 1.0f),      // Light green
                           heightFactor);
    
    // Add some color variation
    baseColor.rgb += (randomFactor * 2.0f - 1.0f) * 0.1f;
    
    return baseColor;
}

// Calculate grass animation parameters
float4 CalculateAnimation(float3 position)
{
    float4 animation;
    
    // Random phase offset
    animation.x = Random(position.xz);
    
    // Frequency variation
    animation.y = lerp(0.8f, 1.2f, Random(position.xz + 0.1f));
    
    // Amplitude variation
    animation.z = lerp(0.5f, 1.0f, Random(position.xz + 0.2f));
    
    animation.w = 0.0f; // Unused
    
    return animation;
}

[numthreads(256, 1, 1)]
void main(uint3 DTid : SV_DispatchThreadID)
{
    uint patchIndex = DTid.x / 64;    // 64 instances per patch
    uint instanceInPatch = DTid.x % 64;
    
    if (DTid.x >= g_MaxInstanceCount)
        return;
        
    // Get patch data
    GrassPatch patch = g_PatchBuffer[patchIndex];
    
    // Calculate instance position within patch
    float3 offset = RandomInCircle(float2(DTid.x, g_TimeParams.x)) * patch.Center.w;
    float3 position = patch.Center.xyz + offset;
    
    // Calculate grass height and check distribution
    float height = CalculateGrassHeight(position.xz);
    float distribution = g_GrassDistribution.SampleLevel(g_samLinear, position.xz / g_TerrainWorldSize.xz, 0).r;
    
    // Skip if distribution is too low
    if (distribution < g_DensityParams.x)
    {
        g_InstanceBuffer[DTid.x].Scale.w = -1.0f; // Mark as inactive
        return;
    }
    
    // Generate grass instance
    GrassInstance instance;
    
    // Position and rotation
    instance.Position = float4(position, Random(position.xz + g_TimeParams.x) * 2.0f * 3.14159f);
    
    // Color
    instance.Color = CalculateGrassColor(position, height);
    
    // Scale
    float heightScale = lerp(g_GrassParams.x, g_GrassParams.y, Random(position.xz + 0.3f));
    float widthScale = lerp(g_GrassParams.z, g_GrassParams.w, Random(position.xz + 0.4f));
    instance.Scale = float4(widthScale, heightScale, widthScale, 1.0f);
    
    // Animation
    instance.Animation = CalculateAnimation(position);
    
    // Write to output buffer
    g_InstanceBuffer[DTid.x] = instance;
}
