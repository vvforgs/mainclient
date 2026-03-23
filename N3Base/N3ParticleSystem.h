#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <vector>
#include <random>

using namespace DirectX;
using Microsoft::WRL::ComPtr;

struct Particle
{
    XMFLOAT3 Position;
    XMFLOAT3 Velocity;
    XMFLOAT4 Color;
    float Size;
    float Rotation;
    float Life;
    float Age;
};

struct EmitterParams
{
    XMFLOAT3 Position;
    XMFLOAT3 Direction;
    float ParticleLifeMin;
    float ParticleLifeMax;
    float SpeedMin;
    float SpeedMax;
    float SizeMin;
    float SizeMax;
    float SpreadAngle;
    XMFLOAT4 ColorStart;
    XMFLOAT4 ColorEnd;
    bool WorldSpace;
    bool Loop;
    float SpawnRate;
};

struct PhysicsParams
{
    XMFLOAT3 Gravity;
    XMFLOAT3 Wind;
    float Drag;
    float RotationSpeed;
    bool CollideWithTerrain;
    bool AffectedByWind;
};

struct RenderParams
{
    std::string TexturePath;
    bool AdditiveBlending;
    bool SoftParticles;
    float SoftParticleDepth;
    bool StretchByVelocity;
    float StretchScale;
    bool UseNormalBuffer;
    bool CastShadows;
};

struct ParticleVertex
{
    XMFLOAT3 Position;
    XMFLOAT2 TexCoord;
    XMFLOAT4 Color;
    XMFLOAT2 Size;
    float Rotation;
};

struct ParticleStats
{
    int ActiveParticles;
    int TotalParticles;
    int ParticlesEmitted;
    int ParticlesKilled;
    float SimulationTime;
    float RenderTime;
    float EmissionRate;
};

class CN3ParticleSystem : public CN3Base
{
public:
    CN3ParticleSystem();
    virtual ~CN3ParticleSystem();
    
    void Release();
    bool Create(const EmitterParams& emitter, const PhysicsParams& physics, const RenderParams& render);
    void Update(float deltaTime);
    void Render();
    
    void Play();
    void Stop();
    void Reset();
    bool IsPlaying() const { return m_IsPlaying; }
    
    void SetEmitterParams(const EmitterParams& params);
    void SetPhysicsParams(const PhysicsParams& params);
    void SetRenderParams(const RenderParams& params);
    
    const EmitterParams& GetEmitterParams() const { return m_EmitterParams; }
    const PhysicsParams& GetPhysicsParams() const { return m_PhysicsParams; }
    const RenderParams& GetRenderParams() const { return m_RenderParams; }
    
    void EmitParticle();
    void KillParticle(int index);
    void SetParticleCount(int count);
    int GetParticleCount() const { return (int)m_Particles.size(); }
    int GetAliveCount() const { return m_AliveCount; }
    
    const ParticleStats& GetStats() const { return m_Stats; }
    
protected:
    bool CreateBuffers();
    bool CreateTexture();
    void UpdateBuffers();
    void SortParticles();
    void SimulatePhysics(float deltaTime);
    void HandleCollisions();
    
    XMFLOAT3 GenerateRandomVelocity();
    float GenerateRandomFloat(float min, float max);
    
protected:
    EmitterParams m_EmitterParams;
    PhysicsParams m_PhysicsParams;
    RenderParams m_RenderParams;
    
    std::vector<Particle> m_Particles;
    int m_AliveCount;
    float m_EmissionAccumulator;
    bool m_IsPlaying;
    
    ComPtr<ID3D11Buffer> m_VertexBuffer;
    ComPtr<ID3D11Buffer> m_IndexBuffer;
    ComPtr<ID3D11ShaderResourceView> m_TextureSRV;
    ComPtr<ID3D11Buffer> m_ConstantBuffer;
    ComPtr<ID3D11Buffer> m_ParticleBuffer;
    ComPtr<ID3D11UnorderedAccessView> m_ParticleUAV;
    ComPtr<ID3D11ShaderResourceView> m_ParticleSRV;
    
    std::mt19937 m_RNG;
    std::uniform_real_distribution<float> m_UniformDist;
    
    ParticleStats m_Stats;
};
