#include "CommonShader.hlsl"

// Post-process settings
cbuffer PostProcessBuffer : register(b3)
{
    float4 BloomThreshold;
    float4 BloomColor;
    float4 TonemapParams; // x: exposure, y: gamma, z: saturation, w: unused
    float2 BlurDirection;
    float2 pad2;
}

// Samplers
SamplerState LinearSampler : register(s0);
SamplerState PointSampler : register(s1);

// Textures
Texture2D ColorTexture : register(t0);
Texture2D BloomTexture : register(t1);
Texture2D DepthTexture : register(t2);

// Post-process vertex shader
struct PS_INPUT
{
    float4 Position : SV_POSITION;
    float2 TexCoord : TEXCOORD0;
};

PS_INPUT VS_PostProcess(uint VertexID : SV_VertexID)
{
    PS_INPUT output;
    output.TexCoord = float2((VertexID << 1) & 2, VertexID & 2);
    output.Position = float4(output.TexCoord * float2(2.0f, -2.0f) + float2(-1.0f, 1.0f), 0.0f, 1.0f);
    return output;
}

// Utility functions
float3 ACESFilm(float3 x)
{
    float a = 2.51f;
    float b = 0.03f;
    float c = 2.43f;
    float d = 0.59f;
    float e = 0.14f;
    return saturate((x*(a*x+b))/(x*(c*x+d)+e));
}

float3 ApplyGamma(float3 color, float gamma)
{
    return pow(color, 1.0f / gamma);
}

float3 AdjustSaturation(float3 color, float saturation)
{
    float grey = dot(color, float3(0.2126f, 0.7152f, 0.0722f));
    return lerp(float3(grey, grey, grey), color, saturation);
}

// Bloom threshold
float4 PS_BloomThreshold(PS_INPUT input) : SV_Target
{
    float3 color = ColorTexture.Sample(LinearSampler, input.TexCoord).rgb;
    float brightness = dot(color, float3(0.2126f, 0.7152f, 0.0722f));
    float contribution = max(0, brightness - BloomThreshold.x);
    return float4(color * contribution, 1.0f);
}

// Gaussian blur
float4 PS_GaussianBlur(PS_INPUT input) : SV_Target
{
    float2 texelSize = 1.0f / ScreenSize;
    float2 direction = BlurDirection * texelSize;
    
    float3 color = float3(0, 0, 0);
    float weights[5] = {0.227027f, 0.1945946f, 0.1216216f, 0.054054f, 0.016216f};
    
    color += ColorTexture.Sample(LinearSampler, input.TexCoord).rgb * weights[0];
    
    for(int i = 1; i < 5; ++i)
    {
        color += ColorTexture.Sample(LinearSampler, input.TexCoord + direction * i).rgb * weights[i];
        color += ColorTexture.Sample(LinearSampler, input.TexCoord - direction * i).rgb * weights[i];
    }
    
    return float4(color, 1.0f);
}

// Final composite
float4 PS_FinalComposite(PS_INPUT input) : SV_Target
{
    // Sample scene color and bloom
    float3 sceneColor = ColorTexture.Sample(LinearSampler, input.TexCoord).rgb;
    float3 bloomColor = BloomTexture.Sample(LinearSampler, input.TexCoord).rgb;
    
    // Apply bloom
    float3 color = sceneColor + bloomColor * BloomColor.rgb;
    
    // Tonemap
    color *= TonemapParams.x; // exposure
    color = ACESFilm(color);
    
    // Apply gamma correction
    color = ApplyGamma(color, TonemapParams.y);
    
    // Adjust saturation
    color = AdjustSaturation(color, TonemapParams.z);
    
    return float4(color, 1.0f);
}
