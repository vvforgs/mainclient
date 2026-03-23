#pragma once

#include "N3BaseFileAccess.h"
#include <d3d11.h>
#include <wrl/client.h>
#include <DirectXMath.h>
#include <vector>

using Microsoft::WRL::ComPtr;
using namespace DirectX;

struct EffectConstants
{
    XMFLOAT4X4 World;
    XMFLOAT4X4 View;
    XMFLOAT4X4 Projection;
    XMFLOAT4 Color;
    XMFLOAT4 Parameters;
};

struct ParticleVertex
{
    XMFLOAT3 Position;
    XMFLOAT2 Size;
    XMFLOAT4 Color;
    XMFLOAT2 TexCoord;
};

class CN3Effect : public CN3BaseFileAccess
{
protected:
    ComPtr<ID3D11Buffer> m_pVertexBuffer;
    ComPtr<ID3D11Buffer> m_pConstantBuffer;
    ComPtr<ID3D11InputLayout> m_pInputLayout;

    std::vector<ParticleVertex> m_Particles;
    EffectConstants m_EffectData;
    float m_fLifeTime;
    float m_fElapsedTime;
    bool m_bLoop;
    
    bool CreateBuffers();
    void UpdateConstantBuffer();
    void UpdateParticles(float fDelta);

public:
    void Init();
    void SetParameters(float time, float intensity, float speed);
    void SetColor(const XMFLOAT4& color);
    void SetLoop(bool bLoop) { m_bLoop = bLoop; }
    void SetLifeTime(float fTime) { m_fLifeTime = fTime; }

    bool Load(HANDLE hFile);
    bool Save(HANDLE hFile);
    void Release();
    void Tick(float fDelta);
    void Render();

    bool IsAlive() const { return m_fElapsedTime < m_fLifeTime || m_bLoop; }
    float GetLifeTime() const { return m_fLifeTime; }
    float GetElapsedTime() const { return m_fElapsedTime; }

    CN3Effect();
    virtual ~CN3Effect();
};
