#include "Common.hlsli"

// Constant buffer for grass material properties
cbuffer cbGrassMaterial : register(b0)
{
    float4 g_GrassColor;           // Base color tint
    float4 g_TranslucencyParams;   // x = strength, y = power, z = distortion, w = scale
    float4 g_WindParams;           // x = tint strength, y = shadow strength, z,w = unused
}

// Textures
Texture2D g_GrassTexture : register(t0);
Texture2D g_NoiseTexture : register(t1);
Texture2D g_ShadowMap : register(t2);

// Input pixel structure
struct PS_INPUT
{
    float4 Position     : SV_POSITION;
    float3 WorldPos     : POSITION;
    float3 Normal       : NORMAL;
    float2 TexCoord     : TEXCOORD0;
    float4 Color        : COLOR0;
    float  WindFactor   : TEXCOORD1;
};

// Calculate translucency effect
float3 CalculateTranslucency(float3 normal, float3 lightDir, float3 viewDir, float3 color)
{
    float3 translucencyColor = g_GrassColor.rgb * g_TranslucencyParams.w;
    
    // Wrap lighting
    float wrap = 0.5;
    float NdotL = (dot(normal, lightDir) + wrap) / (1.0 + wrap);
    
    // Translucency effect
    float translucency = pow(max(0, dot(-normal, lightDir)), g_TranslucencyParams.y) * g_TranslucencyParams.x;
    
    // Distortion based on view angle
    float distortion = pow(1.0 - abs(dot(normal, viewDir)), g_TranslucencyParams.z);
    
    return color * translucencyColor * (translucency * distortion);
}

// Calculate shadow
float CalculateShadow(float3 worldPos)
{
    // Transform world position to shadow map space
    float4 shadowPos = mul(float4(worldPos, 1.0f), g_ShadowTransform);
    shadowPos.xyz /= shadowPos.w;
    
    // Transform to texture space
    float2 shadowTexCoord = 0.5f * shadowPos.xy + 0.5f;
    shadowTexCoord.y = 1.0f - shadowTexCoord.y;
    
    // PCF sampling
    float shadow = 0.0f;
    float2 texelSize = 1.0f / float2(2048.0f, 2048.0f); // Shadow map resolution
    
    [unroll]
    for(int x = -1; x <= 1; ++x)
    {
        [unroll]
        for(int y = -1; y <= 1; ++y)
        {
            float2 offset = float2(x, y) * texelSize;
            shadow += g_ShadowMap.SampleCmpLevelZero(g_samShadow, 
                shadowTexCoord + offset, shadowPos.z - 0.005f);
        }
    }
    
    return shadow / 9.0f;
}

float4 main(PS_INPUT input) : SV_Target
{
    // Sample grass texture
    float4 texColor = g_GrassTexture.Sample(g_samAnisotropic, input.TexCoord);
    
    // Apply instance color
    float4 color = texColor * input.Color * g_GrassColor;
    
    // Calculate lighting vectors
    float3 normal = normalize(input.Normal);
    float3 lightDir = normalize(-g_LightDirection.xyz);
    float3 viewDir = normalize(g_CameraPosition.xyz - input.WorldPos);
    
    // Calculate basic lighting
    float NdotL = max(dot(normal, lightDir), 0.0f);
    float3 diffuse = g_LightColor.rgb * NdotL;
    
    // Calculate ambient
    float3 ambient = g_AmbientColor.rgb;
    
    // Calculate translucency
    float3 translucency = CalculateTranslucency(normal, lightDir, viewDir, color.rgb);
    
    // Calculate shadow
    float shadow = CalculateShadow(input.WorldPos);
    shadow = lerp(1.0f, shadow, g_WindParams.y); // Reduce shadow strength based on parameter
    
    // Apply wind tinting
    float3 windTint = lerp(float3(1, 1, 1), float3(1.1f, 1.05f, 0.9f), input.WindFactor * g_WindParams.x);
    
    // Combine all lighting components
    float3 finalColor = (ambient + (diffuse * shadow)) * color.rgb * windTint + translucency;
    
    // Apply fog
    float fogDistance = length(g_CameraPosition.xyz - input.WorldPos);
    float fogFactor = saturate((g_FogEnd - fogDistance) / (g_FogEnd - g_FogStart));
    finalColor = lerp(g_FogColor.rgb, finalColor, fogFactor);
    
    return float4(finalColor, color.a);
}
