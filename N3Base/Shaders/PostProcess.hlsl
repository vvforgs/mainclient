// Post-processing shader

// Constant buffer
cbuffer PostProcessConstants : register(b0)
{
    matrix ViewProj;
    matrix InvViewProj;
    float4 ScreenParams;      // width, height, 1/width, 1/height
    float4 BloomParams;       // threshold, intensity, scatter, padding
    float4 DOFParams;         // focal distance, focal length, focal region, max blur
    float4 MotionParams;      // intensity, velocity scale, max velocity, sample count
    float4 SSAOParams;        // radius, bias, intensity, scale
    float4 SSRParams;         // max distance, resolution, thickness, BRDF bias
    float4 ColorBalance;      // r, g, b, exposure
    float4 ColorFilter;       // r, g, b, contrast
    float4 Misc;             // time, random seed, etc.
}

// Textures
Texture2D MainTexture : register(t0);
Texture2D DepthTexture : register(t1);
Texture2D NormalTexture : register(t2);
Texture2D BloomTexture : register(t3);
Texture2D VelocityTexture : register(t4);
Texture2D SSAOTexture : register(t5);
Texture2D SSRTexture : register(t6);
Texture2D PrevFrameTexture : register(t7);
Texture3D ColorLUT : register(t8);
Texture2D NoiseTexture : register(t9);

// Samplers
SamplerState LinearSampler : register(s0);
SamplerState PointSampler : register(s1);

// Vertex shader input
struct VS_INPUT
{
    float3 Position : POSITION;
    float2 TexCoord : TEXCOORD0;
};

// Pixel shader input
struct PS_INPUT
{
    float4 Position : SV_Position;
    float2 TexCoord : TEXCOORD0;
};

// Vertex shader
PS_INPUT VS_Main(VS_INPUT input)
{
    PS_INPUT output;
    output.Position = float4(input.Position, 1.0f);
    output.TexCoord = input.TexCoord;
    return output;
}

// Utility functions
float3 LinearToSRGB(float3 color)
{
    return pow(color, 1.0f / 2.2f);
}

float3 SRGBToLinear(float3 color)
{
    return pow(color, 2.2f);
}

float3 ToneMap_ACES(float3 color)
{
    float a = 2.51f;
    float b = 0.03f;
    float c = 2.43f;
    float d = 0.59f;
    float e = 0.14f;
    return saturate((color * (a * color + b)) / (color * (c * color + d) + e));
}

float3 ColorGrade(float3 color)
{
    // Apply exposure
    color *= exp2(ColorBalance.w);
    
    // Apply color balance
    color *= ColorBalance.rgb;
    
    // Apply color filter
    color *= ColorFilter.rgb;
    
    // Apply contrast
    float3 avgLuma = float3(0.5f, 0.5f, 0.5f);
    color = lerp(avgLuma, color, ColorFilter.w);
    
    return color;
}

// Bloom
float3 ApplyBloom(float2 texCoord)
{
    float3 color = MainTexture.Sample(LinearSampler, texCoord).rgb;
    float3 bloom = BloomTexture.Sample(LinearSampler, texCoord).rgb;
    
    // Apply bloom parameters
    bloom *= BloomParams.y;  // Intensity
    
    return color + bloom;
}

// Motion blur
float3 ApplyMotionBlur(float2 texCoord)
{
    float2 velocity = VelocityTexture.Sample(PointSampler, texCoord).rg;
    velocity *= MotionParams.y;  // Scale
    
    float3 color = float3(0.0f, 0.0f, 0.0f);
    float samples = MotionParams.w;
    
    [unroll]
    for (float i = 0.0f; i < samples; i++)
    {
        float2 offset = velocity * (i / (samples - 1) - 0.5f);
        color += MainTexture.Sample(LinearSampler, texCoord + offset).rgb;
    }
    
    return color / samples;
}

// Depth of field
float3 ApplyDOF(float2 texCoord)
{
    float depth = DepthTexture.Sample(PointSampler, texCoord).r;
    float3 color = MainTexture.Sample(LinearSampler, texCoord).rgb;
    
    // Calculate CoC (Circle of Confusion)
    float coc = abs(depth - DOFParams.x) / DOFParams.y;
    coc = saturate(coc * DOFParams.w);
    
    if (coc < 0.01f)
        return color;
        
    float3 dof = float3(0.0f, 0.0f, 0.0f);
    float total = 0.0f;
    
    // Sample neighboring pixels
    for (float x = -1.0f; x <= 1.0f; x += 0.5f)
    {
        for (float y = -1.0f; y <= 1.0f; y += 0.5f)
        {
            float2 offset = float2(x, y) * coc * ScreenParams.zw;
            float3 sample = MainTexture.Sample(LinearSampler, texCoord + offset).rgb;
            
            float weight = 1.0f;
            dof += sample * weight;
            total += weight;
        }
    }
    
    return dof / total;
}

// SSAO
float3 ApplySSAO(float2 texCoord)
{
    float ssao = SSAOTexture.Sample(LinearSampler, texCoord).r;
    float3 color = MainTexture.Sample(LinearSampler, texCoord).rgb;
    
    return color * lerp(1.0f, ssao, SSAOParams.z);
}

// Screen space reflections
float3 ApplySSR(float2 texCoord)
{
    float3 reflection = SSRTexture.Sample(LinearSampler, texCoord).rgb;
    float3 color = MainTexture.Sample(LinearSampler, texCoord).rgb;
    
    float3 normal = NormalTexture.Sample(LinearSampler, texCoord).xyz * 2.0f - 1.0f;
    float fresnel = pow(1.0f - saturate(dot(normal, float3(0.0f, 0.0f, 1.0f))), 5.0f);
    
    return lerp(color, reflection, fresnel * SSRParams.w);
}

// Color grading with LUT
float3 ApplyColorLUT(float3 color)
{
    float3 lutCoord;
    lutCoord.x = color.r * 15.0f;
    lutCoord.y = color.g * 15.0f;
    lutCoord.z = color.b * 15.0f;
    
    float3 lutColor = ColorLUT.Sample(LinearSampler, lutCoord).rgb;
    return lutColor;
}

// Film grain
float3 ApplyFilmGrain(float2 texCoord)
{
    float3 color = MainTexture.Sample(LinearSampler, texCoord).rgb;
    float grain = NoiseTexture.Sample(PointSampler, texCoord * Misc.x).r;
    
    return color + (grain - 0.5f) * 0.1f;
}

// Vignette
float3 ApplyVignette(float2 texCoord)
{
    float3 color = MainTexture.Sample(LinearSampler, texCoord).rgb;
    float2 coord = (texCoord - 0.5f) * 2.0f;
    float vignette = 1.0f - dot(coord, coord);
    
    return color * smoothstep(0.0f, 0.5f, vignette);
}

// Chromatic aberration
float3 ApplyChromaticAberration(float2 texCoord)
{
    float2 coord = (texCoord - 0.5f) * 2.0f;
    float dist = length(coord);
    
    float r = MainTexture.Sample(LinearSampler, texCoord + coord * 0.01f * dist).r;
    float g = MainTexture.Sample(LinearSampler, texCoord).g;
    float b = MainTexture.Sample(LinearSampler, texCoord - coord * 0.01f * dist).b;
    
    return float3(r, g, b);
}

// Main pixel shader
float4 PS_Main(PS_INPUT input) : SV_Target
{
    float3 color = MainTexture.Sample(LinearSampler, input.TexCoord).rgb;
    
    // Apply post-processing effects
    color = ApplyBloom(input.TexCoord);
    color = ApplyMotionBlur(input.TexCoord);
    color = ApplyDOF(input.TexCoord);
    color = ApplySSAO(input.TexCoord);
    color = ApplySSR(input.TexCoord);
    color = ApplyColorLUT(color);
    color = ApplyFilmGrain(input.TexCoord);
    color = ApplyVignette(input.TexCoord);
    color = ApplyChromaticAberration(input.TexCoord);
    
    // Color grading
    color = ColorGrade(color);
    
    // Tone mapping
    color = ToneMap_ACES(color);
    
    // Convert to sRGB
    color = LinearToSRGB(color);
    
    return float4(color, 1.0f);
}
