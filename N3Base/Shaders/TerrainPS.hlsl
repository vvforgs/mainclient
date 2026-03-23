#include "Common.hlsli"

// Constant Buffer for material properties
cbuffer cbMaterial : register(b0)
{
    float4 g_MaterialAmbient;
    float4 g_MaterialDiffuse;
    float4 g_MaterialSpecular;
    float  g_MaterialShininess;
}

// Textures and samplers
Texture2D g_BaseTexture        : register(t0);
Texture2D g_DetailTexture      : register(t1);
Texture2D g_NormalTexture      : register(t2);
Texture2D g_ShadowMap          : register(t3);
Texture2D g_LightMap           : register(t4);

SamplerState g_samLinear       : register(s0);
SamplerState g_samAnisotropic  : register(s1);
SamplerComparisonState g_samShadow : register(s2);

// Input pixel structure
struct PS_INPUT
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

// Helper functions
float3 CalculateNormal(PS_INPUT input)
{
    // Sample normal map
    float3 normalMap = g_NormalTexture.Sample(g_samAnisotropic, input.TexCoord).rgb * 2.0f - 1.0f;
    
    // Calculate TBN matrix
    float3 normal = normalize(input.Normal);
    float3 tangent = normalize(cross(normal, float3(0, 0, 1)));
    float3 binormal = normalize(cross(normal, tangent));
    float3x3 TBN = float3x3(tangent, binormal, normal);
    
    // Transform normal from tangent space to world space
    return normalize(mul(normalMap, TBN));
}

float CalculateShadow(float4 shadowCoord)
{
    // Perspective divide
    shadowCoord.xyz /= shadowCoord.w;
    
    // Transform to texture space
    float2 shadowTexCoord = 0.5f * shadowCoord.xy + 0.5f;
    shadowTexCoord.y = 1.0f - shadowTexCoord.y;
    
    // Get depth from shadow map
    float shadowDepth = shadowCoord.z;
    
    // PCF sampling
    float shadow = 0.0f;
    float2 texelSize = 1.0f / float2(1024.0f, 1024.0f); // Shadow map resolution
    
    [unroll]
    for(int x = -1; x <= 1; ++x)
    {
        [unroll]
        for(int y = -1; y <= 1; ++y)
        {
            float2 offset = float2(x, y) * texelSize;
            shadow += g_ShadowMap.SampleCmpLevelZero(g_samShadow, 
                shadowTexCoord + offset, shadowDepth - 0.005f);
        }
    }
    
    return shadow / 9.0f;
}

// Pixel shader main function
float4 main(PS_INPUT input) : SV_Target
{
    // Sample textures
    float4 baseColor = g_BaseTexture.Sample(g_samAnisotropic, input.TexCoord);
    float4 detailColor = g_DetailTexture.Sample(g_samAnisotropic, input.TexCoord * 8.0f);
    float4 lightMapColor = g_LightMap.Sample(g_samLinear, input.TexCoord1);
    
    // Calculate normal
    float3 normal = CalculateNormal(input);
    
    // Calculate lighting
    float3 lightDir = normalize(-g_LightDirection.xyz);
    float3 viewDir = normalize(g_CameraPosition.xyz - input.WorldPos);
    float3 halfDir = normalize(lightDir + viewDir);
    
    // Calculate components
    float3 ambient = g_MaterialAmbient.rgb * g_AmbientColor.rgb;
    
    float NdotL = max(dot(normal, lightDir), 0.0f);
    float3 diffuse = g_MaterialDiffuse.rgb * g_LightColor.rgb * NdotL;
    
    float NdotH = max(dot(normal, halfDir), 0.0f);
    float3 specular = g_MaterialSpecular.rgb * g_LightColor.rgb * 
                     pow(NdotH, g_MaterialShininess);
    
    // Calculate shadow
    float shadow = CalculateShadow(input.ShadowCoord);
    
    // Combine all components
    float3 finalColor = baseColor.rgb * detailColor.rgb * input.Color.rgb *
                       (ambient + (diffuse + specular) * shadow) * lightMapColor.rgb;
    
    // Apply fog
    finalColor = lerp(g_FogColor.rgb, finalColor, input.FogFactor);
    
    return float4(finalColor, baseColor.a * input.Color.a);
}
