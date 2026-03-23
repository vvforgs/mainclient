#ifndef __COMPUTE_SHADERS_HLSL__
#define __COMPUTE_SHADERS_HLSL__

// Constant buffer for compute shaders
cbuffer ComputeConstants : register(b0)
{
    uint4 ThreadGroups;         // x: groups in x, y: groups in y, z: groups in z, w: total threads
    uint4 ThreadsPerGroup;      // x: threads in x, y: threads in y, z: threads in z, w: total threads per group
    float4 Parameters;          // Generic parameters
    float4 Time;               // x: total time, y: delta time, z: frame count, w: unused
}

// Particle system compute shader
#define THREAD_GROUP_SIZE_PARTICLE 256

struct Particle
{
    float3 Position;
    float3 Velocity;
    float3 Acceleration;
    float Life;
    float Size;
    uint Type;
    float Padding[2];
};

RWStructuredBuffer<Particle> ParticleBuffer : register(u0);
RWStructuredBuffer<uint> AliveParticles : register(u1);
StructuredBuffer<float4> RandomValues : register(t0);

[numthreads(THREAD_GROUP_SIZE_PARTICLE, 1, 1)]
void CS_UpdateParticles(uint3 DTid : SV_DispatchThreadID)
{
    uint index = DTid.x;
    if (index >= ThreadGroups.w)
        return;
        
    Particle particle = ParticleBuffer[index];
    
    // Update particle life
    particle.Life -= Time.y;
    
    if (particle.Life <= 0.0f)
    {
        // Respawn particle
        float4 random = RandomValues[index % 1024];
        
        particle.Position = float3(random.xyz * 2.0f - 1.0f) * Parameters.x;
        particle.Velocity = normalize(random.xyz) * Parameters.y;
        particle.Acceleration = float3(0.0f, -9.81f, 0.0f);
        particle.Life = random.w * Parameters.z;
        particle.Size = Parameters.w;
    }
    else
    {
        // Update particle physics
        particle.Velocity += particle.Acceleration * Time.y;
        particle.Position += particle.Velocity * Time.y;
    }
    
    ParticleBuffer[index] = particle;
    
    // Count alive particles
    if (particle.Life > 0.0f)
    {
        InterlockedAdd(AliveParticles[0], 1);
    }
}

// SSAO compute shader
#define THREAD_GROUP_SIZE_SSAO 16

Texture2D<float4> NormalDepthTexture : register(t0);
RWTexture2D<float> SSAOTexture : register(u0);
StructuredBuffer<float4> SampleKernel : register(t1);
Texture2D<float4> NoiseTexture : register(t2);

[numthreads(THREAD_GROUP_SIZE_SSAO, THREAD_GROUP_SIZE_SSAO, 1)]
void CS_SSAO(uint3 DTid : SV_DispatchThreadID)
{
    float2 texCoord = (DTid.xy + 0.5f) * Parameters.xy;
    float4 normalDepth = NormalDepthTexture[DTid.xy];
    
    float3 normal = normalDepth.xyz * 2.0f - 1.0f;
    float depth = normalDepth.w;
    
    // Calculate view position
    float2 screenPos = texCoord * 2.0f - 1.0f;
    float4 viewPos = mul(float4(screenPos, depth, 1.0f), Parameters);
    
    // Calculate occlusion
    float occlusion = 0.0f;
    float3 randomVec = NoiseTexture[DTid.xy % 16].xyz;
    
    float3 tangent = normalize(randomVec - normal * dot(randomVec, normal));
    float3 bitangent = cross(normal, tangent);
    float3x3 TBN = float3x3(tangent, bitangent, normal);
    
    for (int i = 0; i < 64; i++)
    {
        float3 samplePos = mul(SampleKernel[i].xyz, TBN);
        samplePos = viewPos.xyz + samplePos * Parameters.z;
        
        float4 offset = mul(float4(samplePos, 1.0f), Parameters);
        offset.xyz /= offset.w;
        offset.xy = offset.xy * 0.5f + 0.5f;
        
        float sampleDepth = NormalDepthTexture[offset.xy * ThreadGroups.xy].w;
        
        float rangeCheck = smoothstep(0.0f, 1.0f,
                                    Parameters.z / abs(viewPos.z - sampleDepth));
        occlusion += (sampleDepth <= samplePos.z ? 1.0f : 0.0f) * rangeCheck;
    }
    
    occlusion = 1.0f - (occlusion / 64.0f);
    SSAOTexture[DTid.xy] = pow(occlusion, Parameters.w);
}

// Bloom compute shader
#define THREAD_GROUP_SIZE_BLOOM 8

Texture2D<float4> SourceTexture : register(t0);
RWTexture2D<float4> BloomTexture : register(u0);

float3 Prefilter(float3 color)
{
    float brightness = max(color.r, max(color.g, color.b));
    float soft = brightness - Parameters.x;
    soft = clamp(soft, 0.0f, Parameters.y);
    soft = soft * soft * Parameters.z;
    float contribution = max(soft, brightness - Parameters.w);
    contribution /= max(brightness, 0.00001f);
    return color * contribution;
}

[numthreads(THREAD_GROUP_SIZE_BLOOM, THREAD_GROUP_SIZE_BLOOM, 1)]
void CS_BloomPrefilter(uint3 DTid : SV_DispatchThreadID)
{
    float2 texCoord = (DTid.xy + 0.5f) * Parameters.xy;
    float3 color = SourceTexture[DTid.xy].rgb;
    
    color = Prefilter(color);
    BloomTexture[DTid.xy] = float4(color, 1.0f);
}

// Motion blur compute shader
#define THREAD_GROUP_SIZE_MOTION_BLUR 16

Texture2D<float4> ColorTexture : register(t0);
Texture2D<float2> VelocityTexture : register(t1);
RWTexture2D<float4> OutputTexture : register(u0);

[numthreads(THREAD_GROUP_SIZE_MOTION_BLUR, THREAD_GROUP_SIZE_MOTION_BLUR, 1)]
void CS_MotionBlur(uint3 DTid : SV_DispatchThreadID)
{
    float2 texCoord = (DTid.xy + 0.5f) * Parameters.xy;
    float2 velocity = VelocityTexture[DTid.xy].xy * Parameters.z;
    
    float speed = length(velocity);
    int samples = clamp(int(speed * Parameters.w), 1, 32);
    
    float3 color = 0.0f;
    float weight = 0.0f;
    
    for (int i = 0; i < samples; i++)
    {
        float t = (i + 0.5f) / samples;
        float2 offset = velocity * (t - 0.5f);
        float3 sample = ColorTexture[DTid.xy + offset].rgb;
        
        float w = 1.0f;
        color += sample * w;
        weight += w;
    }
    
    color /= weight;
    OutputTexture[DTid.xy] = float4(color, 1.0f);
}

#endif // __COMPUTE_SHADERS_HLSL__
