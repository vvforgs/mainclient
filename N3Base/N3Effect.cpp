#include "StdAfxBase.h"
#include "N3Effect.h"

CN3Effect::CN3Effect()
{
    m_dwType |= OBJ_EFFECT;
    Init();
}

CN3Effect::~CN3Effect()
{
    Release();
}

void CN3Effect::Init()
{
    m_fLifeTime = 1.0f;
    m_fElapsedTime = 0.0f;
    m_bLoop = false;

    XMStoreFloat4x4(&m_EffectData.World, XMMatrixIdentity());
    XMStoreFloat4x4(&m_EffectData.View, XMMatrixIdentity());
    XMStoreFloat4x4(&m_EffectData.Projection, XMMatrixIdentity());
    m_EffectData.Color = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
    m_EffectData.Parameters = XMFLOAT4(0.0f, 1.0f, 1.0f, 0.0f);

    CreateBuffers();
}

void CN3Effect::Release()
{
    m_pVertexBuffer.Reset();
    m_pConstantBuffer.Reset();
    m_pInputLayout.Reset();
    m_Particles.clear();
    CN3BaseFileAccess::Release();
}

bool CN3Effect::CreateBuffers()
{
    if (!s_pd3dDevice)
        return false;

    D3D11_BUFFER_DESC bd = {};
    bd.Usage = D3D11_USAGE_DEFAULT;
    bd.ByteWidth = sizeof(EffectConstants);
    bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

    D3D11_SUBRESOURCE_DATA initData = {};
    initData.pSysMem = &m_EffectData;

    HRESULT hr = s_pd3dDevice->CreateBuffer(&bd, &initData, m_pConstantBuffer.GetAddressOf());
    if (FAILED(hr))
        return false;

    D3D11_INPUT_ELEMENT_DESC layout[] =
    {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "SIZE", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 20, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 36, D3D11_INPUT_PER_VERTEX_DATA, 0 }
    };

    const void* pVSBytecode = nullptr;
    size_t BytecodeLength = 0;
    s_ShaderMgr.GetShaderBytecode("ParticleVS", &pVSBytecode, &BytecodeLength);

    hr = s_pd3dDevice->CreateInputLayout(layout, ARRAYSIZE(layout), pVSBytecode, BytecodeLength, m_pInputLayout.GetAddressOf());
    if (FAILED(hr))
        return false;

    return true;
}

void CN3Effect::UpdateConstantBuffer()
{
    if (!s_pd3dDeviceContext || !m_pConstantBuffer)
        return;

    s_pd3dDeviceContext->UpdateSubresource(m_pConstantBuffer.Get(), 0, NULL, &m_EffectData, 0, 0);
}

void CN3Effect::SetParameters(float time, float intensity, float speed)
{
    m_EffectData.Parameters.x = time;
    m_EffectData.Parameters.y = intensity;
    m_EffectData.Parameters.z = speed;
    UpdateConstantBuffer();
}

void CN3Effect::SetColor(const XMFLOAT4& color)
{
    m_EffectData.Color = color;
    UpdateConstantBuffer();
}

void CN3Effect::UpdateParticles(float fDelta)
{
    for (auto& particle : m_Particles)
    {
    }

    if (!m_Particles.empty() && m_pVertexBuffer)
    {
        D3D11_MAPPED_SUBRESOURCE mappedResource;
        if (SUCCEEDED(s_pd3dDeviceContext->Map(m_pVertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource)))
        {
            memcpy(mappedResource.pData, m_Particles.data(), sizeof(ParticleVertex) * m_Particles.size());
            s_pd3dDeviceContext->Unmap(m_pVertexBuffer.Get(), 0);
        }
    }
}

void CN3Effect::Tick(float fDelta)
{
    if (!IsAlive())
        return;

    m_fElapsedTime += fDelta;
    if (m_fElapsedTime >= m_fLifeTime && !m_bLoop)
        return;

    m_EffectData.Parameters.x = m_fElapsedTime;
    UpdateConstantBuffer();

    UpdateParticles(fDelta);
}

void CN3Effect::Render()
{
    if (!s_pd3dDeviceContext || !IsAlive() || m_Particles.empty())
        return;

    s_pd3dDeviceContext->IASetInputLayout(m_pInputLayout.Get());
    UINT stride = sizeof(ParticleVertex);
    UINT offset = 0;
    s_pd3dDeviceContext->IASetVertexBuffers(0, 1, m_pVertexBuffer.GetAddressOf(), &stride, &offset);
    s_pd3dDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_POINTLIST);

    s_pd3dDeviceContext->VSSetConstantBuffers(0, 1, m_pConstantBuffer.GetAddressOf());
    s_pd3dDeviceContext->PSSetConstantBuffers(0, 1, m_pConstantBuffer.GetAddressOf());

    s_pd3dDeviceContext->Draw(static_cast<UINT>(m_Particles.size()), 0);
}

bool CN3Effect::Load(HANDLE hFile)
{
    if (!s_pd3dDevice)
        return false;

    DWORD dwRWC = 0;

    ReadFile(hFile, &m_fLifeTime, sizeof(float), &dwRWC, NULL);
    ReadFile(hFile, &m_bLoop, sizeof(bool), &dwRWC, NULL);
    ReadFile(hFile, &m_EffectData.Color, sizeof(XMFLOAT4), &dwRWC, NULL);
    ReadFile(hFile, &m_EffectData.Parameters, sizeof(XMFLOAT4), &dwRWC, NULL);

    int nParticleCount = 0;
    ReadFile(hFile, &nParticleCount, sizeof(int), &dwRWC, NULL);
    if (nParticleCount > 0)
    {
        m_Particles.resize(nParticleCount);
        ReadFile(hFile, m_Particles.data(), sizeof(ParticleVertex) * nParticleCount, &dwRWC, NULL);

        D3D11_BUFFER_DESC bd = {};
        bd.Usage = D3D11_USAGE_DYNAMIC;
        bd.ByteWidth = sizeof(ParticleVertex) * nParticleCount;
        bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

        D3D11_SUBRESOURCE_DATA initData = {};
        initData.pSysMem = m_Particles.data();

        HRESULT hr = s_pd3dDevice->CreateBuffer(&bd, &initData, m_pVertexBuffer.GetAddressOf());
        if (FAILED(hr))
            return false;
    }

    return CreateBuffers();
}

bool CN3Effect::Save(HANDLE hFile)
{
    DWORD dwRWC = 0;

    WriteFile(hFile, &m_fLifeTime, sizeof(float), &dwRWC, NULL);
    WriteFile(hFile, &m_bLoop, sizeof(bool), &dwRWC, NULL);
    WriteFile(hFile, &m_EffectData.Color, sizeof(XMFLOAT4), &dwRWC, NULL);
    WriteFile(hFile, &m_EffectData.Parameters, sizeof(XMFLOAT4), &dwRWC, NULL);

    int nParticleCount = static_cast<int>(m_Particles.size());
    WriteFile(hFile, &nParticleCount, sizeof(int), &dwRWC, NULL);
    if (nParticleCount > 0)
    {
        WriteFile(hFile, m_Particles.data(), sizeof(ParticleVertex) * nParticleCount, &dwRWC, NULL);
    }

    return true;
}
