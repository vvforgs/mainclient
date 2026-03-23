#include "StdAfxBase.h"
#include "N3ParticleSystem.h"
#include "N3Texture.h"

CN3ParticleSystem::CN3ParticleSystem()
    : m_AliveCount(0)
    , m_EmissionAccumulator(0.0f)
    , m_IsPlaying(false)
    , m_RNG(std::random_device()())
    , m_UniformDist(0.0f, 1.0f)
{
    m_Stats = {};
}

CN3ParticleSystem::~CN3ParticleSystem()
{
    Release();
}

void CN3ParticleSystem::Release()
{
    m_Particles.clear();
    m_AliveCount = 0;
    m_IsPlaying = false;
    
    m_VertexBuffer = nullptr;
    m_IndexBuffer = nullptr;
    m_TextureSRV = nullptr;
    m_ConstantBuffer = nullptr;
    m_ParticleBuffer = nullptr;
    m_ParticleUAV = nullptr;
    m_ParticleSRV = nullptr;
    
    CN3Base::Release();
}

bool CN3ParticleSystem::Create(const EmitterParams& emitter, const PhysicsParams& physics, const RenderParams& render)
{
    m_EmitterParams = emitter;
    m_PhysicsParams = physics;
    m_RenderParams = render;
    
    SetParticleCount(1000);
    
    if (!CreateBuffers())
        return false;
        
    if (!CreateTexture())
        return false;
        
    return true;
}

void CN3ParticleSystem::Update(float deltaTime)
{
    if (!m_IsPlaying)
        return;
        
    float startTime = CN3Base::TimeGet();
    
    m_EmissionAccumulator += deltaTime * m_EmitterParams.SpawnRate;
    while (m_EmissionAccumulator >= 1.0f)
    {
        EmitParticle();
        m_EmissionAccumulator -= 1.0f;
    }
    
    SimulatePhysics(deltaTime);
    
    if (m_PhysicsParams.CollideWithTerrain)
    {
        HandleCollisions();
    }
    
    SortParticles();
    UpdateBuffers();
    
    m_Stats.SimulationTime = CN3Base::TimeGet() - startTime;
    m_Stats.ActiveParticles = m_AliveCount;
    m_Stats.EmissionRate = m_EmitterParams.SpawnRate;
}

void CN3ParticleSystem::Render()
{
    if (m_AliveCount == 0)
        return;
        
    float startTime = CN3Base::TimeGet();
    
    if (m_RenderParams.AdditiveBlending)
    {
        D3D11_BLEND_DESC blendDesc = {};
        blendDesc.RenderTarget[0].BlendEnable = TRUE;
        blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
        blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;
        blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
        blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
        blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ONE;
        blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
        blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
        
        ComPtr<ID3D11BlendState> blendState;
        CN3Base::s_lpD3DDev->CreateBlendState(&blendDesc, blendState.GetAddressOf());
        CN3Base::s_lpD3DDevContext->OMSetBlendState(blendState.Get(), nullptr, 0xffffffff);
    }
    
    UINT stride = sizeof(ParticleVertex);
    UINT offset = 0;
    CN3Base::s_lpD3DDevContext->IASetVertexBuffers(0, 1, m_VertexBuffer.GetAddressOf(), &stride, &offset);
    CN3Base::s_lpD3DDevContext->IASetIndexBuffer(m_IndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);
    
    CN3Base::s_lpD3DDevContext->PSSetShaderResources(0, 1, m_TextureSRV.GetAddressOf());
    
    CN3Base::s_lpD3DDevContext->DrawIndexed(m_AliveCount * 6, 0, 0);
    
    m_Stats.RenderTime = CN3Base::TimeGet() - startTime;
}

void CN3ParticleSystem::Play()
{
    m_IsPlaying = true;
}

void CN3ParticleSystem::Stop()
{
    m_IsPlaying = false;
}

void CN3ParticleSystem::Reset()
{
    m_AliveCount = 0;
    m_EmissionAccumulator = 0.0f;
    m_Particles.clear();
    m_Stats = {};
}

void CN3ParticleSystem::SetEmitterParams(const EmitterParams& params)
{
    m_EmitterParams = params;
}

void CN3ParticleSystem::SetPhysicsParams(const PhysicsParams& params)
{
    m_PhysicsParams = params;
}

void CN3ParticleSystem::SetRenderParams(const RenderParams& params)
{
    m_RenderParams = params;
    CreateTexture();
}

void CN3ParticleSystem::EmitParticle()
{
    if (m_AliveCount >= (int)m_Particles.size())
        return;
        
    Particle& p = m_Particles[m_AliveCount++];
    
    p.Position = m_EmitterParams.Position;
    p.Velocity = GenerateRandomVelocity();
    p.Color = m_EmitterParams.ColorStart;
    p.Size = GenerateRandomFloat(m_EmitterParams.SizeMin, m_EmitterParams.SizeMax);
    p.Rotation = GenerateRandomFloat(0.0f, XM_2PI);
    p.Life = GenerateRandomFloat(m_EmitterParams.ParticleLifeMin, m_EmitterParams.ParticleLifeMax);
    p.Age = 0.0f;
    
    m_Stats.ParticlesEmitted++;
}

void CN3ParticleSystem::KillParticle(int index)
{
    if (index < 0 || index >= m_AliveCount)
        return;
        
    if (index < m_AliveCount - 1)
    {
        m_Particles[index] = m_Particles[m_AliveCount - 1];
    }
    
    m_AliveCount--;
    m_Stats.ParticlesKilled++;
}

void CN3ParticleSystem::SetParticleCount(int count)
{
    m_Particles.resize(count);
    m_AliveCount = 0;
    m_Stats.TotalParticles = count;
}

bool CN3ParticleSystem::CreateBuffers()
{
    HRESULT hr;
    
    D3D11_BUFFER_DESC vbDesc = {};
    vbDesc.Usage = D3D11_USAGE_DYNAMIC;
    vbDesc.ByteWidth = sizeof(ParticleVertex) * m_Particles.size() * 4;
    vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    vbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    
    hr = CN3Base::s_lpD3DDev->CreateBuffer(&vbDesc, nullptr, m_VertexBuffer.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    std::vector<uint16_t> indices;
    indices.reserve(m_Particles.size() * 6);
    
    for (uint16_t i = 0; i < (uint16_t)m_Particles.size(); i++)
    {
        uint16_t baseVertex = i * 4;
        indices.push_back(baseVertex + 0);
        indices.push_back(baseVertex + 1);
        indices.push_back(baseVertex + 2);
        indices.push_back(baseVertex + 2);
        indices.push_back(baseVertex + 1);
        indices.push_back(baseVertex + 3);
    }
    
    D3D11_BUFFER_DESC ibDesc = {};
    ibDesc.Usage = D3D11_USAGE_DEFAULT;
    ibDesc.ByteWidth = (UINT)(indices.size() * sizeof(uint16_t));
    ibDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    
    D3D11_SUBRESOURCE_DATA ibData = {};
    ibData.pSysMem = indices.data();
    
    hr = CN3Base::s_lpD3DDev->CreateBuffer(&ibDesc, &ibData, m_IndexBuffer.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    D3D11_BUFFER_DESC cbDesc = {};
    cbDesc.Usage = D3D11_USAGE_DYNAMIC;
    cbDesc.ByteWidth = sizeof(XMFLOAT4X4) * 2;
    cbDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    cbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    
    hr = CN3Base::s_lpD3DDev->CreateBuffer(&cbDesc, nullptr, m_ConstantBuffer.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    return true;
}

bool CN3ParticleSystem::CreateTexture()
{
    if (m_RenderParams.TexturePath.empty())
        return false;
        
    auto texture = std::make_unique<CN3Texture>();
    if (!texture->LoadFromFile(m_RenderParams.TexturePath))
        return false;
        
    m_TextureSRV = texture->GetShaderResourceView();
    return true;
}

void CN3ParticleSystem::UpdateBuffers()
{
    if (m_AliveCount == 0)
        return;
        
    D3D11_MAPPED_SUBRESOURCE mapped;
    HRESULT hr = CN3Base::s_lpD3DDevContext->Map(m_VertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    if (SUCCEEDED(hr))
    {
        ParticleVertex* vertices = (ParticleVertex*)mapped.pData;
        
        for (int i = 0; i < m_AliveCount; i++)
        {
            const Particle& p = m_Particles[i];
            
            XMVECTOR pos = XMLoadFloat3(&p.Position);
            XMVECTOR right = XMVector3Normalize(XMVector3Cross(XMVectorSet(0, 1, 0, 0), XMLoadFloat3(&p.Velocity)));
            XMVECTOR up = XMVector3Normalize(XMVector3Cross(XMLoadFloat3(&p.Velocity), right));
            
            float halfSize = p.Size * 0.5f;
            XMVECTOR corner0 = pos - right * halfSize - up * halfSize;
            XMVECTOR corner1 = pos + right * halfSize - up * halfSize;
            XMVECTOR corner2 = pos - right * halfSize + up * halfSize;
            XMVECTOR corner3 = pos + right * halfSize + up * halfSize;
            
            float t = p.Age / p.Life;
            XMVECTOR colorStart = XMLoadFloat4(&m_EmitterParams.ColorStart);
            XMVECTOR colorEnd = XMLoadFloat4(&m_EmitterParams.ColorEnd);
            XMVECTOR color = XMVectorLerp(colorStart, colorEnd, t);
            
            int baseVertex = i * 4;
            XMStoreFloat3(&vertices[baseVertex + 0].Position, corner0);
            XMStoreFloat3(&vertices[baseVertex + 1].Position, corner1);
            XMStoreFloat3(&vertices[baseVertex + 2].Position, corner2);
            XMStoreFloat3(&vertices[baseVertex + 3].Position, corner3);
            
            for (int j = 0; j < 4; j++)
            {
                vertices[baseVertex + j].Size = XMFLOAT2(p.Size, p.Size);
                XMStoreFloat4(&vertices[baseVertex + j].Color, color);
                vertices[baseVertex + j].Rotation = p.Rotation;
            }
            
            vertices[baseVertex + 0].TexCoord = XMFLOAT2(0, 1);
            vertices[baseVertex + 1].TexCoord = XMFLOAT2(1, 1);
            vertices[baseVertex + 2].TexCoord = XMFLOAT2(0, 0);
            vertices[baseVertex + 3].TexCoord = XMFLOAT2(1, 0);
        }
        
        CN3Base::s_lpD3DDevContext->Unmap(m_VertexBuffer.Get(), 0);
    }
}

void CN3ParticleSystem::SortParticles()
{
    if (m_AliveCount <= 1)
        return;
        
    std::sort(m_Particles.begin(), m_Particles.begin() + m_AliveCount, [](const Particle& a, const Particle& b)
    {
        return a.Position.z > b.Position.z;
    });
}

void CN3ParticleSystem::SimulatePhysics(float deltaTime)
{
    for (int i = 0; i < m_AliveCount; i++)
    {
        Particle& p = m_Particles[i];
        
        p.Age += deltaTime;
        if (p.Age >= p.Life)
        {
            KillParticle(i--);
            continue;
        }
        
        XMVECTOR velocity = XMLoadFloat3(&p.Velocity);
        
        velocity += XMLoadFloat3(&m_PhysicsParams.Gravity) * deltaTime;
        
        if (m_PhysicsParams.AffectedByWind)
        {
            velocity += XMLoadFloat3(&m_PhysicsParams.Wind) * deltaTime;
        }
        
        velocity *= (1.0f - m_PhysicsParams.Drag * deltaTime);
        
        XMVECTOR position = XMLoadFloat3(&p.Position);
        position += velocity * deltaTime;
        
        p.Rotation += m_PhysicsParams.RotationSpeed * deltaTime;
        
        XMStoreFloat3(&p.Position, position);
        XMStoreFloat3(&p.Velocity, velocity);
    }
}

void CN3ParticleSystem::HandleCollisions()
{
}

XMFLOAT3 CN3ParticleSystem::GenerateRandomVelocity()
{
    float theta = GenerateRandomFloat(0, XM_2PI);
    float phi = GenerateRandomFloat(0, m_EmitterParams.SpreadAngle);
    float speed = GenerateRandomFloat(m_EmitterParams.SpeedMin, m_EmitterParams.SpeedMax);
    
    XMVECTOR direction = XMVector3Transform(XMLoadFloat3(&m_EmitterParams.Direction), XMMatrixRotationRollPitchYaw(phi * cosf(theta), phi * sinf(theta), 0));
    
    XMFLOAT3 result;
    XMStoreFloat3(&result, direction * speed);
    return result;
}

float CN3ParticleSystem::GenerateRandomFloat(float min, float max)
{
    return min + (max - min) * m_UniformDist(m_RNG);
}
