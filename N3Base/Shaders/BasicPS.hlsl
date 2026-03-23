// Material properties
cbuffer MaterialBuffer : register(b0)
{
    float4 MaterialAmbient;
    float4 MaterialDiffuse;
    float4 MaterialSpecular;
    float4 MaterialEmissive;
    float SpecularPower;
    float Alpha;
    float2 padding;
};

// Light properties
cbuffer LightBuffer : register(b1)
{
    float4 LightDirection;
    float4 LightDiffuse;
    float4 LightAmbient;
    float4 LightSpecular;
    float4 EyePosition;
};

// Texture sampler
Texture2D DiffuseTexture : register(t0);
SamplerState SamplerLinear : register(s0);

// Input from vertex shader
struct PS_INPUT
{
    float4 Position     : SV_POSITION;
    float3 WorldPos     : POSITION;
    float3 Normal       : NORMAL;
    float2 TexCoord     : TEXCOORD0;
    float4 Color        : COLOR0;
};

float4 main(PS_INPUT input) : SV_Target
{
    // Normalize vectors
    float3 normal = normalize(input.Normal);
    float3 lightDir = normalize(-LightDirection.xyz);
    float3 viewDir = normalize(EyePosition.xyz - input.WorldPos);
    float3 halfDir = normalize(lightDir + viewDir);
    
    // Sample texture
    float4 texColor = DiffuseTexture.Sample(SamplerLinear, input.TexCoord);
    
    // Calculate lighting components
    float4 ambient = MaterialAmbient * LightAmbient;
    
    float diffuseFactor = saturate(dot(normal, lightDir));
    float4 diffuse = MaterialDiffuse * LightDiffuse * diffuseFactor;
    
    float specularFactor = pow(saturate(dot(normal, halfDir)), SpecularPower);
    float4 specular = MaterialSpecular * LightSpecular * specularFactor;
    
    // Combine all components
    float4 finalColor = (ambient + diffuse + specular + MaterialEmissive) * texColor * input.Color;
    finalColor.a *= Alpha;
    
    return finalColor;
}
