#include "StdAfxBase.h"
#include "N3LightManager.h"

CN3LightManager::CN3LightManager()
{
    m_DebugFlags = 0;
    
    m_ShadowParams.Resolution = 2048;
    m_ShadowParams.NumCascades = 4;
    m_ShadowParams.SplitLambda = 0.5f;
    m_ShadowParams.CascadeBlendArea = 0.1f;
    m_ShadowParams.DepthBias = 0.001f;
    m_ShadowParams.NormalBias = 0.01f;
    m_ShadowParams.StabilizeCascades = true;
    m_ShadowParams.VisualizeCascades = false;
}

CN3LightManager::~CN3LightManager()
{
    Release();
}

void CN3LightManager::Release()
{
    m_Lights.clear();
    m_ShadowTransforms.clear();
    m_ShadowMaps.clear();
    m_CascadeSplits.clear();
    
    m_LightBuffer = nullptr;
    m_ShadowBuffer = nullptr;
    m_DebugBuffer = nullptr;
    
    CN3Base::Release();
}

bool CN3LightManager::Create()
{
    if (!CreateBuffers())
        return false;
        
    return true;
}

void CN3LightManager::Update()
{
    UpdateCascadeSplits();
    UpdateShadowMaps();
    CullLights();
    UpdateLightBuffers();
}

int CN3LightManager::AddLight(const Light& light)
{
    m_Lights.push_back(light);
    return (int)m_Lights.size() - 1;
}

void CN3LightManager::RemoveLight(int index)
{
    if (index >= 0 && index < (int)m_Lights.size())
    {
        m_Lights.erase(m_Lights.begin() + index);
    }
}

void CN3LightManager::UpdateLight(int index, const Light& light)
{
    if (index >= 0 && index < (int)m_Lights.size())
    {
        m_Lights[index] = light;
    }
}

const Light& CN3LightManager::GetLight(int index) const
{
    static Light nullLight = {};
    return (index >= 0 && index < (int)m_Lights.size()) ? m_Lights[index] : nullLight;
}

void CN3LightManager::SetupShadowMaps(const ShadowParameters& params)
{
    m_ShadowParams = params;
    
    if (!CreateShadowMaps())
        return;
        
    m_CascadeSplits.resize(m_ShadowParams.NumCascades);
    UpdateCascadeSplits();
}

void CN3LightManager::UpdateShadowMaps()
{
    if (m_ShadowMaps.empty())
        return;
        
    int shadowIndex = 0;
    for (auto& light : m_Lights)
    {
        if (!light.CastShadows)
            continue;
            
        if (light.Type == LightType::Directional)
        {
            for (int cascade = 0; cascade < m_ShadowParams.NumCascades; cascade++)
            {
                XMFLOAT4X4 lightView, lightProj;
                
                if (m_ShadowParams.StabilizeCascades)
                {
                    float worldUnitsPerTexel = cascade * 5.0f;
                    StabilizeCascadeMatrix(lightProj, worldUnitsPerTexel);
                }
                
                XMFLOAT4X4 lightViewProj;
                XMStoreFloat4x4(&lightViewProj, XMLoadFloat4x4(&lightView) * XMLoadFloat4x4(&lightProj));
                light.CascadeViewProjection[cascade] = lightViewProj;
            }
        }
        else
        {
            XMFLOAT4X4 lightView, lightProj;
            
            XMFLOAT4X4 lightViewProj;
            XMStoreFloat4x4(&lightViewProj, XMLoadFloat4x4(&lightView) * XMLoadFloat4x4(&lightProj));
            light.ViewProjection = lightViewProj;
        }
        
        shadowIndex++;
    }
}

void CN3LightManager::RenderShadowMaps()
{
    for (auto& shadowMap : m_ShadowMaps)
    {
        CN3Base::s_lpD3DDevContext->OMSetRenderTargets(0, nullptr, shadowMap.DSV.Get());
        CN3Base::s_lpD3DDevContext->RSSetViewports(1, &shadowMap.Viewport);
        
        CN3Base::s_lpD3DDevContext->ClearDepthStencilView(shadowMap.DSV.Get(),
                D3D11_CLEAR_DEPTH, 1.0f, 0);
    }
}

void CN3LightManager::SetupLightGrid(int width, int height, int tileSize)
{
    m_LightGrid.Width = width;
    m_LightGrid.Height = height;
    m_LightGrid.TileSize = tileSize;
    
    D3D11_BUFFER_DESC desc = {};
    desc.ByteWidth = sizeof(uint32_t) * 64 * (width / tileSize) * (height / tileSize);
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_UNORDERED_ACCESS | D3D11_BIND_SHADER_RESOURCE;
    desc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
    desc.StructureByteStride = sizeof(uint32_t);
    
    HRESULT hr = CN3Base::s_lpD3DDev->CreateBuffer(&desc, nullptr,
                 m_LightGrid.IndexBuffer.GetAddressOf());
    if (FAILED(hr))
        return;
        
    D3D11_UNORDERED_ACCESS_VIEW_DESC uavDesc = {};
    uavDesc.Format = DXGI_FORMAT_UNKNOWN;
    uavDesc.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
    uavDesc.Buffer.FirstElement = 0;
    uavDesc.Buffer.NumElements = 64 * (width / tileSize) * (height / tileSize);
    
    hr = CN3Base::s_lpD3DDev->CreateUnorderedAccessView(m_LightGrid.IndexBuffer.Get(),
            &uavDesc, m_LightGrid.UAV.GetAddressOf());
    if (FAILED(hr))
        return;
        
    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
    srvDesc.Format = DXGI_FORMAT_UNKNOWN;
    srvDesc.ViewDimension = D3D11_SRV_DIMENSION_BUFFER;
    srvDesc.Buffer.FirstElement = 0;
    srvDesc.Buffer.NumElements = 64 * (width / tileSize) * (height / tileSize);
    
    hr = CN3Base::s_lpD3DDev->CreateShaderResourceView(m_LightGrid.IndexBuffer.Get(),
            &srvDesc, m_LightGrid.SRV.GetAddressOf());
}

void CN3LightManager::UpdateLightGrid()
{
}

void CN3LightManager::BindLightBuffer()
{
    if (m_LightBuffer)
    {
        CN3Base::s_lpD3DDevContext->PSSetConstantBuffers(1, 1, m_LightBuffer.GetAddressOf());
    }
}

void CN3LightManager::BindShadowMaps()
{
    std::vector<ID3D11ShaderResourceView*> srvs;
    for (const auto& shadowMap : m_ShadowMaps)
    {
        srvs.push_back(shadowMap.SRV.Get());
    }
    
    if (!srvs.empty())
    {
        CN3Base::s_lpD3DDevContext->PSSetShaderResources(5, (UINT)srvs.size(), srvs.data());
    }
}

bool CN3LightManager::CreateBuffers()
{
    D3D11_BUFFER_DESC desc = {};
    desc.ByteWidth = sizeof(LightBufferData);
    desc.Usage = D3D11_USAGE_DYNAMIC;
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    
    HRESULT hr = CN3Base::s_lpD3DDev->CreateBuffer(&desc, nullptr, m_LightBuffer.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    return true;
}

bool CN3LightManager::CreateShadowMaps()
{
    m_ShadowMaps.clear();
    
    for (const auto& light : m_Lights)
    {
        if (!light.CastShadows)
            continue;
            
        int numMaps = (light.Type == LightType::Directional) ? m_ShadowParams.NumCascades : 1;
        
        for (int i = 0; i < numMaps; i++)
        {
            ShadowMap shadowMap;
            
            D3D11_TEXTURE2D_DESC desc = {};
            desc.Width = m_ShadowParams.Resolution;
            desc.Height = m_ShadowParams.Resolution;
            desc.MipLevels = 1;
            desc.ArraySize = 1;
            desc.Format = DXGI_FORMAT_R32_TYPELESS;
            desc.SampleDesc.Count = 1;
            desc.Usage = D3D11_USAGE_DEFAULT;
            desc.BindFlags = D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_SHADER_RESOURCE;
            
            HRESULT hr = CN3Base::s_lpD3DDev->CreateTexture2D(&desc, nullptr,
                        shadowMap.Texture.GetAddressOf());
            if (FAILED(hr))
                return false;
                
            D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc = {};
            dsvDesc.Format = DXGI_FORMAT_D32_FLOAT;
            dsvDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
            
            hr = CN3Base::s_lpD3DDev->CreateDepthStencilView(shadowMap.Texture.Get(),
                    &dsvDesc, shadowMap.DSV.GetAddressOf());
            if (FAILED(hr))
                return false;
                
            D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
            srvDesc.Format = DXGI_FORMAT_R32_FLOAT;
            srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
            srvDesc.Texture2D.MipLevels = 1;
            
            hr = CN3Base::s_lpD3DDev->CreateShaderResourceView(shadowMap.Texture.Get(),
                    &srvDesc, shadowMap.SRV.GetAddressOf());
            if (FAILED(hr))
                return false;
                
            shadowMap.Viewport.Width = (float)m_ShadowParams.Resolution;
            shadowMap.Viewport.Height = (float)m_ShadowParams.Resolution;
            shadowMap.Viewport.MinDepth = 0.0f;
            shadowMap.Viewport.MaxDepth = 1.0f;
            shadowMap.Viewport.TopLeftX = 0.0f;
            shadowMap.Viewport.TopLeftY = 0.0f;
            
            m_ShadowMaps.push_back(shadowMap);
        }
    }
    
    return true;
}

void CN3LightManager::UpdateCascadeSplits()
{
    float nearClip = 0.1f;
    float farClip = 1000.0f;
    float clipRange = farClip - nearClip;
    float ratio = farClip / nearClip;
    
    for (int i = 0; i < m_ShadowParams.NumCascades; i++)
    {
        float p = (i + 1) / (float)m_ShadowParams.NumCascades;
        float log = nearClip * std::pow(ratio, p);
        float uniform = nearClip + clipRange * p;
        float d = m_ShadowParams.SplitLambda * (log - uniform) + uniform;
        m_CascadeSplits[i] = d;
    }
}

void CN3LightManager::UpdateLightBuffers()
{
    if (!m_LightBuffer)
        return;
        
    D3D11_MAPPED_SUBRESOURCE mapped;
    HRESULT hr = CN3Base::s_lpD3DDevContext->Map(m_LightBuffer.Get(), 0,
                D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    if (SUCCEEDED(hr))
    {
        LightBufferData* data = (LightBufferData*)mapped.pData;
        
        int lightIndex = 0;
        int shadowedLightIndex = 0;
        
        for (const auto& light : m_Lights)
        {
            if (lightIndex >= 64)
                break;
                
            auto& lightData = data->Lights[lightIndex];
            
            lightData.PositionAndType = XMFLOAT4(light.Position.x, light.Position.y,
                                                light.Position.z, (float)light.Type);
            lightData.DirectionAndRange = XMFLOAT4(light.Direction.x, light.Direction.y,
                                                  light.Direction.z, light.Range);
            lightData.ColorAndIntensity = XMFLOAT4(light.Color.x, light.Color.y,
                                                  light.Color.z, light.Intensity);
            
            if (light.Type == LightType::Spot)
            {
                lightData.SpotAngles = XMFLOAT4(cosf(light.SpotAngle * 0.5f),
                                               cosf(light.SpotAngle * (1.0f - light.SpotBlend) * 0.5f),
                                               0.0f, 0.0f);
            }
            
            if (light.CastShadows)
            {
                lightData.ShadowData = XMFLOAT4((float)shadowedLightIndex,
                                               m_ShadowParams.DepthBias,
                                               m_ShadowParams.NormalBias,
                                               0.0f);
                lightData.ShadowMatrix = light.ViewProjection;
                shadowedLightIndex++;
            }
            
            lightIndex++;
        }
        
        data->LightCount = lightIndex;
        data->ShadowedLightCount = shadowedLightIndex;
        data->ShadowMapSize = XMFLOAT4((float)m_ShadowParams.Resolution,
                                      (float)m_ShadowParams.Resolution,
                                      1.0f / m_ShadowParams.Resolution,
                                      0.0f);
                                      
        for (int i = 0; i < 4; i++)
        {
            data->CascadeSplits.m128_f32[i] = (i < m_ShadowParams.NumCascades) ?
                                             m_CascadeSplits[i] : 0.0f;
        }
        
        CN3Base::s_lpD3DDevContext->Unmap(m_LightBuffer.Get(), 0);
    }
}

void CN3LightManager::CullLights()
{
}

XMFLOAT4X4 CN3LightManager::CalculateCropMatrix(const XMFLOAT4X4& viewProj,
        float nearPlane, float farPlane)
{
    return viewProj;
}

void CN3LightManager::StabilizeCascadeMatrix(XMFLOAT4X4& matrix, float worldUnitsPerTexel)
{
}
