#include "CommonShader.hlsl"

// Compute shader for particle system and other GPU computations
struct Particle
{
    float3 Position;
    float3 Velocity;
    float Life;
    float Size;
    float4 Color;
};

// Buffers
RWStructuredBuffer<Particle> ParticleBuffer : register(u0);
RWTexture2D<float4> OutputTexture : register(u1);

// Constants for particle system
cbuffer ParticleConstants : register(b4)
{
    float3 EmitterPosition;
    float DeltaTime;
    float3 Gravity;
    float ParticleLifeSpan;
    float2 ParticleSizeRange;
    float2 ParticleSpeedRange;
}

// Random number generation
float rand(float2 co)
{
    return frac(sin(dot(co.xy ,float2(12.9898,78.233))) * 43758.5453);
}

float3 randVec(float3 seed)
{
    return float3(
        rand(seed.xy),
        rand(seed.yz),
        rand(seed.zx)
    ) * 2.0 - 1.0;
}

[numthreads(256, 1, 1)]
void CS_ParticleUpdate(uint3 DTid : SV_DispatchThreadID)
{
    uint index = DTid.x;
    Particle particle = ParticleBuffer[index];
    
    // Update particle life
    particle.Life -= DeltaTime;
    
    if (particle.Life <= 0)
    {
        // Reset particle
        particle.Position = EmitterPosition;
        particle.Velocity = randVec(float3(index, Time, index * Time)) * 
                          lerp(ParticleSpeedRange.x, ParticleSpeedRange.y, rand(float2(index, Time)));
        particle.Life = ParticleLifeSpan;
        particle.Size = lerp(ParticleSizeRange.x, ParticleSizeRange.y, rand(float2(index * 2, Time)));
        particle.Color = float4(1, 1, 1, 1);
    }
    else
    {
        // Update position and velocity
        particle.Velocity += Gravity * DeltaTime;
        particle.Position += particle.Velocity * DeltaTime;
        
        // Update color (fade out)
        float lifeRatio = particle.Life / ParticleLifeSpan;
        particle.Color.a = lifeRatio;
    }
    
    ParticleBuffer[index] = particle;
}

// Compute shader for SSAO
[numthreads(8, 8, 1)]
void CS_SSAO(uint3 DTid : SV_DispatchThreadID)
{
    float2 texCoord = (DTid.xy + 0.5f) / ScreenSize;
    float depth = DepthTexture.SampleLevel(PointSampler, texCoord, 0).r;
    
    // Convert to view space position
    float4 positionVS = mul(float4(texCoord * 2.0f - 1.0f, depth, 1.0f), InverseProjectionMatrix);
    positionVS.xyz /= positionVS.w;
    
    float3 normalVS = normalize(cross(ddx(positionVS.xyz), ddy(positionVS.xyz)));
    
    float occlusion = 0.0f;
    float radius = 0.5f;
    float bias = 0.025f;
    
    for(int i = 0; i < 16; i++)
    {
        float3 randomVec = randVec(float3(i, DTid.x, DTid.y));
        float3 samplePos = positionVS.xyz + normalize(randomVec) * radius;
        
        float4 offset = float4(samplePos, 1.0f);
        offset = mul(ProjectionMatrix, offset);
        offset.xyz /= offset.w;
        offset.xyz = offset.xyz * 0.5f + 0.5f;
        
        float sampleDepth = DepthTexture.SampleLevel(PointSampler, offset.xy, 0).r;
        
        float rangeCheck = smoothstep(0.0f, 1.0f, radius / abs(positionVS.z - sampleDepth));
        occlusion += (sampleDepth >= samplePos.z + bias ? 1.0f : 0.0f) * rangeCheck;
    }
    
    occlusion = 1.0f - (occlusion / 16.0f);
    OutputTexture[DTid.xy] = float4(occlusion.xxx, 1.0f);
}

// Compute shader for bloom downsampling
[numthreads(8, 8, 1)]
void CS_BloomDownsample(uint3 DTid : SV_DispatchThreadID)
{
    float2 texCoord = (DTid.xy + 0.5f) / ScreenSize;
    float2 texelSize = 1.0f / ScreenSize;
    
    float3 color = 0.0f;
    float weights[13] = {
        0.002216, 0.008764, 0.026995, 0.064759,
        0.120985, 0.176033, 0.199471,
        0.176033, 0.120985, 0.064759,
        0.026995, 0.008764, 0.002216
    };
    
    // Horizontal blur
    for(int i = -6; i <= 6; i++)
    {
        float2 offset = float2(texelSize.x * i, 0.0f);
        color += ColorTexture.SampleLevel(LinearSampler, texCoord + offset, 0).rgb * weights[i + 6];
    }
    
    OutputTexture[DTid.xy] = float4(color, 1.0f);
}
