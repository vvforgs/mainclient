// Post-processing parameters
cbuffer PostProcessBuffer : register(b0)
{
    float4 Params; // x: brightness, y: contrast, z: saturation, w: vignette strength
    float2 BlurDirection; // For gaussian blur
    float2 ScreenSize;
}

// Input textures
Texture2D SceneTexture : register(t0);
Texture2D BloomTexture : register(t1);
SamplerState LinearSampler : register(s0);

struct PS_INPUT
{
    float4 Position : SV_POSITION;
    float2 TexCoord : TEXCOORD0;
};

// Helper functions
float3 AdjustBrightness(float3 color, float brightness)
{
    return color * brightness;
}

float3 AdjustContrast(float3 color, float contrast)
{
    return (color - 0.5f) * contrast + 0.5f;
}

float3 AdjustSaturation(float3 color, float saturation)
{
    float grey = dot(color, float3(0.2126f, 0.7152f, 0.0722f));
    return lerp(grey.xxx, color, saturation);
}

float CalculateVignette(float2 texCoord, float strength)
{
    float2 distance = abs(texCoord - 0.5f) * 2.0f;
    float vignette = 1.0f - dot(distance, distance);
    return saturate(pow(vignette, strength));
}

// Gaussian blur weights
static const float Weights[5] = { 0.227027f, 0.1945946f, 0.1216216f, 0.054054f, 0.016216f };

float4 main(PS_INPUT input) : SV_Target
{
    float3 color = SceneTexture.Sample(LinearSampler, input.TexCoord).rgb;
    
    // Apply color adjustments
    color = AdjustBrightness(color, Params.x);
    color = AdjustContrast(color, Params.y);
    color = AdjustSaturation(color, Params.z);
    
    // Apply vignette
    float vignette = CalculateVignette(input.TexCoord, Params.w);
    color *= vignette;
    
    // Apply bloom if available
    if (BlurDirection.x > 0.0f || BlurDirection.y > 0.0f)
    {
        float3 bloom = float3(0, 0, 0);
        float2 texelSize = 1.0f / ScreenSize;
        float2 direction = BlurDirection * texelSize;
        
        // Center sample
        bloom = BloomTexture.Sample(LinearSampler, input.TexCoord).rgb * Weights[0];
        
        // Sample pairs
        for (int i = 1; i < 5; i++)
        {
            float2 offset = direction * i;
            bloom += BloomTexture.Sample(LinearSampler, input.TexCoord + offset).rgb * Weights[i];
            bloom += BloomTexture.Sample(LinearSampler, input.TexCoord - offset).rgb * Weights[i];
        }
        
        color += bloom;
    }
    
    return float4(color, 1.0f);
}
