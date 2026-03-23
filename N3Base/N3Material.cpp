#include "N3Material.h"
#include "N3DebugSystem.h"

CN3Material::CN3Material()
{
    ZeroMemory(&m_Data, sizeof(m_Data));
    m_Data.Ambient = XMFLOAT4(0.2f, 0.2f, 0.2f, 1.0f);
    m_Data.Diffuse = XMFLOAT4(0.8f, 0.8f, 0.8f, 1.0f);
    m_Data.Specular = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
    m_Data.Emissive = XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f);
    
    m_Data.SpecularPower = 16.0f;
    m_Data.Roughness = 0.5f;
    m_Data.Metallic = 0.0f;
    
    m_pMaterialBuffer = nullptr;
}

CN3Material::~CN3Material()
{
    Release();
}

void CN3Material::Release()
{
    ZeroMemory(&m_Data, sizeof(m_Data));
    m_Data.Ambient = XMFLOAT4(0.2f, 0.2f, 0.2f, 1.0f);
    m_Data.Diffuse = XMFLOAT4(0.8f, 0.8f, 0.8f, 1.0f);
    m_Data.Specular = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
    m_Data.Emissive = XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f);
    
    m_Data.SpecularPower = 16.0f;
    m_Data.Roughness = 0.5f;
    m_Data.Metallic = 0.0f;
    
    if (m_pMaterialBuffer)
    {
        m_pMaterialBuffer->Release();
        m_pMaterialBuffer = nullptr;
    }
}

bool CN3Material::CreateMaterialBuffer()
{
    if (!s_lpD3DDev) return false;
    
    D3D11_BUFFER_DESC bufferDesc = {};
    bufferDesc.Usage = D3D11_USAGE_DEFAULT;
    bufferDesc.ByteWidth = sizeof(MaterialData);
    bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    
    D3D11_SUBRESOURCE_DATA initData = {};
    initData.pSysMem = &m_Data;
    
    HRESULT hr = s_lpD3DDev->CreateBuffer(&bufferDesc, &initData, &m_pMaterialBuffer);
    return SUCCEEDED(hr);
}

void CN3Material::UpdateMaterialBuffer()
{
    if (!m_pMaterialBuffer || !s_lpD3DDevContext) return;
    
    D3D11_MAPPED_SUBRESOURCE mapped;
    HRESULT hr = s_lpD3DDevContext->Map(m_pMaterialBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    if (SUCCEEDED(hr))
    {
        memcpy(mapped.pData, &m_Data, sizeof(MaterialData));
        s_lpD3DDevContext->Unmap(m_pMaterialBuffer, 0);
    }
}

void CN3Material::Apply()
{
    if (!m_pMaterialBuffer) CreateMaterialBuffer();
    UpdateMaterialBuffer();
    s_lpD3DDevContext->PSSetConstantBuffers(2, 1, &m_pMaterialBuffer);
}

void CN3Material::SetAmbient(const XMFLOAT4& color)
{
    m_Data.Ambient = color;
    UpdateMaterialBuffer();
}

void CN3Material::SetDiffuse(const XMFLOAT4& color)
{
    m_Data.Diffuse = color;
    UpdateMaterialBuffer();
}

void CN3Material::SetSpecular(const XMFLOAT4& color)
{
    m_Data.Specular = color;
    UpdateMaterialBuffer();
}

void CN3Material::SetEmissive(const XMFLOAT4& color)
{
    m_Data.Emissive = color;
    UpdateMaterialBuffer();
}

void CN3Material::SetSpecularPower(float power)
{
    m_Data.SpecularPower = power;
    UpdateMaterialBuffer();
}

void CN3Material::SetRoughness(float roughness)
{
    m_Data.Roughness = roughness;
    UpdateMaterialBuffer();
}

void CN3Material::SetMetallic(float metallic)
{
    m_Data.Metallic = metallic;
    UpdateMaterialBuffer();
}
