// PBR pixel shader
Texture2D BaseColorMap : register(t0);
Texture2D MetallicRoughnessMap : register(t1);
Texture2D NormalMap : register(t2);
Texture2D OcclusionMap : register(t3);
Texture2D EmissiveMap : register(t4);
TextureCube EnvironmentMap : register(t5);
TextureCube IrradianceMap : register(t6);
TextureCube PrefilterMap : register(t7);
Texture2D BRDFLutMap : register(t8);

SamplerState LinearSampler : register(s0);

// Material parameters
cbuffer MaterialParams : register(b0)
{
    float4 BaseColor;
    float Metallic;
    float Roughness;
    float AmbientOcclusion;
    float EmissiveIntensity;
    float3 EmissiveColor;
    float Padding;
}

// Light parameters
cbuffer LightParams : register(b1)
{
    float3 LightDirection;
    float LightIntensity;
    float3 LightColor;
    float Padding2;
}

// Camera parameters
cbuffer CameraParams : register(b2)
{
    float3 CameraPosition;
    float Padding3;
}

static const float PI = 3.14159265359;

// Input from vertex shader
struct PS_INPUT
{
    float4 Position : SV_Position;
    float3 WorldPos : POSITION;
    float3 Normal : NORMAL;
    float2 TexCoord : TEXCOORD0;
    float3 Tangent : TANGENT;
    float3 Bitangent : BITANGENT;
};

// Normal distribution function (GGX/Trowbridge-Reitz)
float D_GGX(float NoH, float roughness)
{
    float a = roughness * roughness;
    float a2 = a * a;
    float NoH2 = NoH * NoH;
    float denom = NoH2 * (a2 - 1.0) + 1.0;
    return a2 / (PI * denom * denom);
}

// Geometric shadowing function (Smith)
float G_Smith(float NoV, float NoL, float roughness)
{
    float a = roughness * roughness;
    float k = (a + 1.0) * (a + 1.0) / 8.0;
    float G1V = NoV / (NoV * (1.0 - k) + k);
    float G1L = NoL / (NoL * (1.0 - k) + k);
    return G1V * G1L;
}

// Fresnel equation (Schlick)
float3 F_Schlick(float cosTheta, float3 F0)
{
    return F0 + (1.0 - F0) * pow(1.0 - cosTheta, 5.0);
}

// Fresnel equation for IBL
float3 F_SchlickRoughness(float cosTheta, float3 F0, float roughness)
{
    return F0 + (max(float3(1.0 - roughness, 1.0 - roughness, 1.0 - roughness), F0) - F0) * pow(1.0 - cosTheta, 5.0);
}

float4 main(PS_INPUT input) : SV_Target
{
    // Sample textures
    float4 baseColor = BaseColorMap.Sample(LinearSampler, input.TexCoord) * BaseColor;
    float2 metallicRoughness = MetallicRoughnessMap.Sample(LinearSampler, input.TexCoord).bg;
    float metallic = metallicRoughness.x * Metallic;
    float roughness = metallicRoughness.y * Roughness;
    float ao = OcclusionMap.Sample(LinearSampler, input.TexCoord).r * AmbientOcclusion;
    
    // Calculate normal
    float3 N;
    if (length(input.Tangent) > 0.0f)
    {
        float3 normalMap = NormalMap.Sample(LinearSampler, input.TexCoord).xyz * 2.0 - 1.0;
        float3x3 TBN = float3x3(normalize(input.Tangent), normalize(input.Bitangent), normalize(input.Normal));
        N = normalize(mul(normalMap, TBN));
    }
    else
    {
        N = normalize(input.Normal);
    }
    
    float3 V = normalize(CameraPosition - input.WorldPos);
    float3 L = normalize(-LightDirection);
    float3 H = normalize(V + L);
    float3 R = reflect(-V, N);
    
    float NoV = saturate(dot(N, V));
    float NoL = saturate(dot(N, L));
    float NoH = saturate(dot(N, H));
    float HoV = saturate(dot(H, V));
    
    // Calculate F0 (surface reflection at zero incidence)
    float3 F0 = float3(0.04, 0.04, 0.04);
    F0 = lerp(F0, baseColor.rgb, metallic);
    
    // Cook-Torrance BRDF
    float D = D_GGX(NoH, roughness);
    float G = G_Smith(NoV, NoL, roughness);
    float3 F = F_Schlick(HoV, F0);
    
    float3 numerator = D * G * F;
    float denominator = 4.0 * NoV * NoL + 0.001;
    float3 specular = numerator / denominator;
    
    // Energy conservation
    float3 kS = F;
    float3 kD = (1.0 - kS) * (1.0 - metallic);
    
    // Direct lighting
    float3 directLighting = (kD * baseColor.rgb / PI + specular) * LightColor * LightIntensity * NoL;
    
    // Image-based lighting
    float3 irradiance = IrradianceMap.Sample(LinearSampler, N).rgb;
    float3 diffuseIBL = irradiance * baseColor.rgb;
    
    // Sample prefiltered environment map
    const float MAX_REFLECTION_LOD = 4.0;
    float3 prefilteredColor = PrefilterMap.SampleLevel(LinearSampler, R, roughness * MAX_REFLECTION_LOD).rgb;
    float2 brdf = BRDFLutMap.Sample(LinearSampler, float2(NoV, roughness)).rg;
    float3 specularIBL = prefilteredColor * (F0 * brdf.x + brdf.y);
    
    // Combine IBL
    float3 indirectLighting = (kD * diffuseIBL + specularIBL) * ao;
    
    // Emissive
    float3 emissive = EmissiveMap.Sample(LinearSampler, input.TexCoord).rgb * EmissiveColor * EmissiveIntensity;
    
    // Final color
    float3 finalColor = directLighting + indirectLighting + emissive;
    
    // Tone mapping (ACES)
    float3 x = finalColor * 0.6;
    float a = 2.51;
    float b = 0.03;
    float c = 2.43;
    float d = 0.59;
    float e = 0.14;
    finalColor = (x * (a * x + b)) / (x * (c * x + d) + e);
    
    // Gamma correction
    finalColor = pow(finalColor, 1.0 / 2.2);
    
    return float4(finalColor, baseColor.a);
}
