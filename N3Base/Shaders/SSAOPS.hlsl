#include "Common.hlsli"

// Constant buffer for SSAO parameters
cbuffer cbSSAOParams : register(b0)
{
    float4 g_SSAOParams;        // x = radius, y = bias, z = power, w = sample count
    float4 g_NoiseScale;        // xy = noise scale, zw = unused
    matrix g_InvProjection;     // Inverse projection matrix
}

// Textures
Texture2D g_DepthTexture : register(t0);
Texture2D g_NormalTexture : register(t1);
Texture2D g_NoiseTexture : register(t2);

// Helper functions
float3 GetPositionFromDepth(float2 uv)
{
    float depth = g_DepthTexture.Sample(g_samLinear, uv).r;
    float4 clipPos = float4(uv * 2.0f - 1.0f, depth, 1.0f);
    float4 viewPos = mul(clipPos, g_InvProjection);
    return viewPos.xyz / viewPos.w;
}

float3 GetRandomVec(float2 uv)
{
    float3 noise = g_NoiseTexture.Sample(g_samLinear, uv * g_NoiseScale.xy).rgb;
    return normalize(noise * 2.0f - 1.0f);
}

float4 main(VS_OUTPUT input) : SV_Target
{
    float3 position = GetPositionFromDepth(input.TexCoord);
    float3 normal = g_NormalTexture.Sample(g_samLinear, input.TexCoord).xyz * 2.0f - 1.0f;
    float3 randomVec = GetRandomVec(input.TexCoord);
    
    // Create TBN matrix
    float3 tangent = normalize(randomVec - normal * dot(randomVec, normal));
    float3 bitangent = cross(normal, tangent);
    float3x3 TBN = float3x3(tangent, bitangent, normal);
    
    // Generate sample kernel
    float occlusion = 0.0f;
    float radius = g_SSAOParams.x;
    float bias = g_SSAOParams.y;
    int sampleCount = (int)g_SSAOParams.w;
    
    [unroll]
    for(int i = 0; i < sampleCount; i++)
    {
        // Generate sample offset
        float3 offset = float3(
            sin(float(i) * 6.28f / sampleCount),
            cos(float(i) * 6.28f / sampleCount),
            0.0f
        );
        offset.z = offset.x * offset.x - offset.y * offset.y;
        offset = normalize(offset);
        
        // Randomize sample length
        float scale = float(i) / sampleCount;
        scale = lerp(0.1f, 1.0f, scale * scale);
        offset *= scale * radius;
        
        // Transform offset to view space
        offset = mul(offset, TBN);
        float3 samplePos = position + offset;
        
        // Project sample position
        float4 offset_clip = mul(float4(samplePos, 1.0f), g_Projection);
        offset_clip.xy /= offset_clip.w;
        float2 sampleUV = offset_clip.xy * 0.5f + 0.5f;
        
        // Get sample depth
        float sampleDepth = GetPositionFromDepth(sampleUV).z;
        
        // Range check and accumulate
        float rangeCheck = smoothstep(0.0f, 1.0f, radius / abs(position.z - sampleDepth));
        occlusion += (sampleDepth >= samplePos.z + bias ? 1.0f : 0.0f) * rangeCheck;
    }
    
    occlusion = 1.0f - (occlusion / sampleCount);
    occlusion = pow(occlusion, g_SSAOParams.z);
    
    return float4(occlusion.xxx, 1.0f);
}
