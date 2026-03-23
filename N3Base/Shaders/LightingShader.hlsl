#include "CommonShader.hlsl"

// Light types
#define LIGHT_TYPE_DIRECTIONAL 0
#define LIGHT_TYPE_POINT 1
#define LIGHT_TYPE_SPOT 2

struct Light
{
    float3 Position;
    float Range;
    float3 Direction;
    float SpotAngle;
    float4 Color;
    float4 Properties; // x: intensity, y: type, z: shadowEnabled, w: unused
};

cbuffer LightBuffer : register(b2)
{
    Light Lights[8];
    int NumLights;
    float3 AmbientColor;
}

// PBR lighting calculations
float DistributionGGX(float3 N, float3 H, float roughness)
{
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;

    float nom = a2;
    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = PI * denom * denom;

    return nom / max(denom, EPSILON);
}

float GeometrySchlickGGX(float NdotV, float roughness)
{
    float r = (roughness + 1.0);
    float k = (r * r) / 8.0;

    float nom = NdotV;
    float denom = NdotV * (1.0 - k) + k;

    return nom / max(denom, EPSILON);
}

float GeometrySmith(float3 N, float3 V, float3 L, float roughness)
{
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    float ggx2 = GeometrySchlickGGX(NdotV, roughness);
    float ggx1 = GeometrySchlickGGX(NdotL, roughness);

    return ggx1 * ggx2;
}

float3 fresnelSchlick(float cosTheta, float3 F0)
{
    return F0 + (1.0 - F0) * pow(max(1.0 - cosTheta, 0.0), 5.0);
}

float3 CalculatePBRLighting(VS_OUTPUT input, float3 albedo, float metallic, float roughness, float ao)
{
    float3 N = normalize(input.Normal);
    float3 V = normalize(CameraPosition - input.WorldPos);
    float3 F0 = lerp(float3(0.04, 0.04, 0.04), albedo, metallic);
    float3 Lo = float3(0.0, 0.0, 0.0);

    for(int i = 0; i < NumLights; i++)
    {
        float3 L;
        float attenuation = 1.0;
        
        if(Lights[i].Properties.y == LIGHT_TYPE_DIRECTIONAL)
        {
            L = -normalize(Lights[i].Direction);
        }
        else
        {
            L = normalize(Lights[i].Position - input.WorldPos);
            float distance = length(Lights[i].Position - input.WorldPos);
            attenuation = 1.0 / (distance * distance);
            
            if(Lights[i].Properties.y == LIGHT_TYPE_SPOT)
            {
                float spotFactor = dot(L, normalize(-Lights[i].Direction));
                if(spotFactor < cos(Lights[i].SpotAngle))
                    attenuation = 0.0;
                else
                    attenuation *= pow(spotFactor, 4.0);
            }
        }

        float3 H = normalize(V + L);
        float3 radiance = Lights[i].Color.rgb * Lights[i].Properties.x * attenuation;

        // Cook-Torrance BRDF
        float NDF = DistributionGGX(N, H, roughness);
        float G = GeometrySmith(N, V, L, roughness);
        float3 F = fresnelSchlick(max(dot(H, V), 0.0), F0);

        float3 numerator = NDF * G * F;
        float denominator = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0);
        float3 specular = numerator / max(denominator, EPSILON);

        float3 kS = F;
        float3 kD = float3(1.0, 1.0, 1.0) - kS;
        kD *= 1.0 - metallic;

        float NdotL = max(dot(N, L), 0.0);
        Lo += (kD * albedo / PI + specular) * radiance * NdotL;
    }

    float3 ambient = AmbientColor * albedo * ao;
    return ambient + Lo;
}
