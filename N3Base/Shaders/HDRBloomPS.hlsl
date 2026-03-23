#include "Common.hlsli"

// Constant buffer for bloom parameters
cbuffer cbBloomParams : register(b0)
{
    float4 g_BloomThreshold;    // x = threshold, y = intensity, z = saturation, w = unused
    float4 g_BloomTint;         // rgb = bloom color tint, a = unused
}

// Textures
Texture2D g_SceneTexture : register(t0);
Texture2D g_BloomTexture : register(t1);

// Helper functions
float3 AdjustSaturation(float3 color, float saturation)
{
    float grey = dot(color, float3(0.2126, 0.7152, 0.0722));
    return lerp(grey.xxx, color, saturation);
}

float3 ToneMap(float3 color)
{
    // ACES tone mapping curve fit
    float a = 2.51f;
    float b = 0.03f;
    float c = 2.43f;
    float d = 0.59f;
    float e = 0.14f;
    return saturate((color * (a * color + b)) / (color * (c * color + d) + e));
}

float4 main(VS_OUTPUT input) : SV_Target
{
    // Sample scene and bloom textures
    float3 sceneColor = g_SceneTexture.Sample(g_samLinear, input.TexCoord).rgb;
    float3 bloomColor = g_BloomTexture.Sample(g_samLinear, input.TexCoord).rgb;
    
    // Apply bloom threshold and tint
    bloomColor = saturate(bloomColor - g_BloomThreshold.x);
    bloomColor *= g_BloomTint.rgb * g_BloomThreshold.y;
    
    // Adjust bloom saturation
    bloomColor = AdjustSaturation(bloomColor, g_BloomThreshold.z);
    
    // Combine scene and bloom
    float3 finalColor = sceneColor + bloomColor;
    
    // Apply tone mapping
    finalColor = ToneMap(finalColor);
    
    // Apply gamma correction
    finalColor = pow(finalColor, 1.0f / 2.2f);
    
    return float4(finalColor, 1.0f);
}
