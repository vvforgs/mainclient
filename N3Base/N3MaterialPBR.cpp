#include "StdAfxBase.h"
#include "N3MaterialPBR.h"
#include "N3Texture.h"

CN3MaterialPBR::CN3MaterialPBR()
{
    m_Parameters.BaseColor = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
    m_Parameters.Metallic = 0.0f;
    m_Parameters.Roughness = 0.5f;
    m_Parameters.AmbientOcclusion = 1.0f;
    m_Parameters.EmissiveColor = XMFLOAT3(0.0f, 0.0f, 0.0f);
    m_Parameters.EmissiveIntensity = 0.0f;
    m_Parameters.Padding = 0.0f;
    
    m_IrradianceSize = 32;
    m_PrefilterSize = 128;
    m_BRDFLutSize = 512;
    
    m_HasMetallicRoughnessMap = false;
    m_HasNormalMap = false;
    m_HasOcclusionMap = false;
    m_HasEmissiveMap = false;
    m_HasIBL = false;
}

CN3MaterialPBR::~CN3MaterialPBR()
{
    Release();
}

void CN3MaterialPBR::Release()
{
    m_ConstantBuffer.Reset();
    m_Textures.BaseColorMap.Reset();
    m_Textures.MetallicRoughnessMap.Reset();
    m_Textures.NormalMap.Reset();
    m_Textures.OcclusionMap.Reset();
    m_Textures.EmissiveMap.Reset();
    m_Textures.EnvironmentMap.Reset();
    m_IrradianceMap.Reset();
    m_PrefilterMap.Reset();
    m_BRDFLut.Reset();
    
    m_HasMetallicRoughnessMap = false;
    m_HasNormalMap = false;
    m_HasOcclusionMap = false;
    m_HasEmissiveMap = false;
    m_HasIBL = false;
}

bool CN3MaterialPBR::CreateConstantBuffer()
{
    D3D11_BUFFER_DESC desc = {};
    desc.ByteWidth = sizeof(PBRParameters);
    desc.Usage = D3D11_USAGE_DYNAMIC;
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    
    D3D11_SUBRESOURCE_DATA initData = {};
    initData.pSysMem = &m_Parameters;
    
    HRESULT hr = CN3Base::s_lpD3DDev->CreateBuffer(&desc, &initData, m_ConstantBuffer.GetAddressOf());
    return SUCCEEDED(hr);
}

bool CN3MaterialPBR::SetBaseColorMap(const std::string& filename)
{
    auto texture = std::make_unique<CN3Texture>();
    if (!texture->LoadFromFile(filename))
        return false;
        
    m_Textures.BaseColorMap = texture->Get();
    return true;
}

bool CN3MaterialPBR::SetMetallicRoughnessMap(const std::string& filename)
{
    auto texture = std::make_unique<CN3Texture>();
    if (!texture->LoadFromFile(filename))
        return false;
        
    m_Textures.MetallicRoughnessMap = texture->Get();
    m_HasMetallicRoughnessMap = true;
    return true;
}

bool CN3MaterialPBR::SetNormalMap(const std::string& filename)
{
    auto texture = std::make_unique<CN3Texture>();
    if (!texture->LoadFromFile(filename))
        return false;
        
    m_Textures.NormalMap = texture->Get();
    m_HasNormalMap = true;
    return true;
}

bool CN3MaterialPBR::SetOcclusionMap(const std::string& filename)
{
    auto texture = std::make_unique<CN3Texture>();
    if (!texture->LoadFromFile(filename))
        return false;
        
    m_Textures.OcclusionMap = texture->Get();
    m_HasOcclusionMap = true;
    return true;
}

bool CN3MaterialPBR::SetEmissiveMap(const std::string& filename)
{
    auto texture = std::make_unique<CN3Texture>();
    if (!texture->LoadFromFile(filename))
        return false;
        
    m_Textures.EmissiveMap = texture->Get();
    m_HasEmissiveMap = true;
    return true;
}

bool CN3MaterialPBR::SetEnvironmentMap(const std::string& filename)
{
    auto texture = std::make_unique<CN3Texture>();
    if (!texture->LoadFromFile(filename))
        return false;
        
    m_Textures.EnvironmentMap = texture->Get();
    return true;
}

bool CN3MaterialPBR::SetupIBL(const std::string& envMap)
{
    if (!SetEnvironmentMap(envMap))
        return false;
        
    if (!GenerateIBLMaps())
        return false;
        
    m_HasIBL = true;
    return true;
}

void CN3MaterialPBR::UpdateIBL()
{
    if (m_HasIBL)
    {
        ComputeIrradianceMap();
        ComputePrefilterMap();
        ComputeBRDFLut();
    }
}

void CN3MaterialPBR::Apply()
{
    if (m_ConstantBuffer)
    {
        D3D11_MAPPED_SUBRESOURCE mapped;
        HRESULT hr = CN3Base::s_lpD3DDevContext->Map(m_ConstantBuffer.Get(), 0,
                    D3D11_MAP_WRITE_DISCARD, 0, &mapped);
        if (SUCCEEDED(hr))
        {
            memcpy(mapped.pData, &m_Parameters, sizeof(PBRParameters));
            CN3Base::s_lpD3DDevContext->Unmap(m_ConstantBuffer.Get(), 0);
        }
        
        CN3Base::s_lpD3DDevContext->PSSetConstantBuffers(0, 1, m_ConstantBuffer.GetAddressOf());
    }
    
    ID3D11ShaderResourceView* srvs[8] = {
        m_Textures.BaseColorMap.Get(),
        m_Textures.MetallicRoughnessMap.Get(),
        m_Textures.NormalMap.Get(),
        m_Textures.OcclusionMap.Get(),
        m_Textures.EmissiveMap.Get(),
        m_Textures.EnvironmentMap.Get(),
        m_IrradianceMap.Get(),
        m_BRDFLut.Get()
    };
    CN3Base::s_lpD3DDevContext->PSSetShaderResources(0, 8, srvs);
}

void CN3MaterialPBR::SetPresetMetal()
{
    m_Parameters.BaseColor = XMFLOAT4(0.95f, 0.95f, 0.95f, 1.0f);
    m_Parameters.Metallic = 1.0f;
    m_Parameters.Roughness = 0.2f;
    m_Parameters.AmbientOcclusion = 1.0f;
}

void CN3MaterialPBR::SetPresetPlastic()
{
    m_Parameters.BaseColor = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
    m_Parameters.Metallic = 0.0f;
    m_Parameters.Roughness = 0.5f;
    m_Parameters.AmbientOcclusion = 1.0f;
}

void CN3MaterialPBR::SetPresetWood()
{
    m_Parameters.BaseColor = XMFLOAT4(0.6f, 0.3f, 0.1f, 1.0f);
    m_Parameters.Metallic = 0.0f;
    m_Parameters.Roughness = 0.9f;
    m_Parameters.AmbientOcclusion = 1.0f;
}

void CN3MaterialPBR::SetPresetFabric()
{
    m_Parameters.BaseColor = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
    m_Parameters.Metallic = 0.0f;
    m_Parameters.Roughness = 1.0f;
    m_Parameters.AmbientOcclusion = 1.0f;
}

void CN3MaterialPBR::SetPresetGlass()
{
    m_Parameters.BaseColor = XMFLOAT4(1.0f, 1.0f, 1.0f, 0.5f);
    m_Parameters.Metallic = 0.0f;
    m_Parameters.Roughness = 0.1f;
    m_Parameters.AmbientOcclusion = 1.0f;
}

bool CN3MaterialPBR::GenerateIBLMaps()
{
    if (!ComputeIrradianceMap())
        return false;
        
    if (!ComputePrefilterMap())
        return false;
        
    if (!ComputeBRDFLut())
        return false;
        
    return true;
}

bool CN3MaterialPBR::ComputeIrradianceMap()
{
    return true;
}

bool CN3MaterialPBR::ComputePrefilterMap()
{
    return true;
}

bool CN3MaterialPBR::ComputeBRDFLut()
{
    return true;
}
