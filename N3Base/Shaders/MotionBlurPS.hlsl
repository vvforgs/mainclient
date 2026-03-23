#include "Common.hlsli"

// Constant buffer for motion blur parameters
cbuffer cbMotionBlurParams : register(b0)
{
    float4 g_MotionBlurParams;  // x = intensity, y = samples, z = max blur, w = unused
    matrix g_PrevViewProj;      // Previous frame's view-projection matrix
}

// Textures
Texture2D g_SceneTexture : register(t0);
Texture2D g_DepthTexture : register(t1);
Texture2D g_VelocityTexture : register(t2);

float3 CalculateVelocity(float2 texCoord)
{
    // Get depth and reconstruct position
    float depth = g_DepthTexture.Sample(g_samLinear, texCoord).r;
    float4 currentPos = float4(texCoord.x * 2 - 1, -(texCoord.y * 2 - 1), depth, 1);
    
    // Transform to world space
    float4 worldPos = mul(currentPos, g_InvViewProj);
    worldPos /= worldPos.w;
    
    // Get previous frame position
    float4 prevPos = mul(worldPos, g_PrevViewProj);
    prevPos /= prevPos.w;
    
    // Calculate velocity
    float2 velocity = (currentPos.xy - prevPos.xy) * 0.5f;
    return float3(velocity, depth);
}

float4 main(VS_OUTPUT input) : SV_Target
{
    float2 texCoord = input.TexCoord;
    float3 velocity = CalculateVelocity(texCoord);
    
    // Calculate number of samples based on velocity magnitude
    float speed = length(velocity.xy);
    int numSamples = min((int)g_MotionBlurParams.y, (int)(speed * 50.0f));
    
    // Early out if motion is minimal
    if (numSamples <= 1)
        return g_SceneTexture.Sample(g_samLinear, texCoord);
    
    // Calculate blur vector
    float2 blurVector = normalize(velocity.xy) * min(speed, g_MotionBlurParams.z);
    
    // Accumulate samples
    float4 color = 0;
    float totalWeight = 0;
    
    [unroll]
    for(int i = 0; i < numSamples; i++)
    {
        float t = (float)i / (float)(numSamples - 1);
        float2 offset = blurVector * (t - 0.5f);
        float2 sampleCoord = texCoord + offset;
        
        // Sample color
        float4 sampleColor = g_SceneTexture.Sample(g_samLinear, sampleCoord);
        
        // Calculate weight based on depth difference
        float sampleDepth = g_DepthTexture.Sample(g_samLinear, sampleCoord).r;
        float depthDiff = abs(velocity.z - sampleDepth);
        float weight = exp(-depthDiff * 200.0f);
        
        // Accumulate weighted sample
        color += sampleColor * weight;
        totalWeight += weight;
    }
    
    // Normalize result
    color /= totalWeight;
    
    // Blend with original based on intensity
    float4 originalColor = g_SceneTexture.Sample(g_samLinear, texCoord);
    return lerp(originalColor, color, g_MotionBlurParams.x);
}
