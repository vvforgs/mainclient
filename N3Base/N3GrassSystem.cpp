#include "StdAfxBase.h"
#include "N3GrassSystem.h"
#include "N3Texture.h"

CN3GrassSystem::CN3GrassSystem()
{
    m_pGrassTexture = NULL;
    m_pNoiseTexture = NULL;
    m_pDistributionMap = NULL;
    
    m_MaxInstances = 0;
    m_ActiveInstances = 0;
    m_VisibleInstances = 0;
    m_UpdateTime = 0.0f;
    m_RenderTime = 0.0f;
    
    m_WindDirection = XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f);
    m_GrassParams = XMFLOAT4(0.3f, 1.0f, 0.05f, 0.15f);
    m_DensityParams = XMFLOAT4(0.1f, 1.0f, 0.2f, 0.0f);
    m_LODParams = XMFLOAT4(10.0f, 100.0f, 0.3f, 1.0f);
    m_TimeParams = XMFLOAT4(0.0f, 0.0f, 0.0f, 0.0f);
}

CN3GrassSystem::~CN3GrassSystem()
{
    Release();
}

void CN3GrassSystem::Release()
{
    if (m_pGrassTexture) { delete m_pGrassTexture; m_pGrassTexture = NULL; }
    if (m_pNoiseTexture) { delete m_pNoiseTexture; m_pNoiseTexture = NULL; }
    if (m_pDistributionMap) { delete m_pDistributionMap; m_pDistributionMap = NULL; }
    
    m_Patches.clear();
    
    CN3Base::Release();
}

bool CN3GrassSystem::Create(int maxInstances)
{
    m_MaxInstances = maxInstances;
    
    if (!CreateBuffers()) return false;
    if (!CreateShaders()) return false;
    
    return true;
}

bool CN3GrassSystem::CreateBuffers()
{
    ID3D11Device* pDevice = CN3Base::s_lpD3DDev;
    if (!pDevice) return false;
    
    const int verticesPerBlade = 7;
    std::vector<XMFLOAT3> vertices(verticesPerBlade);
    
    vertices[0] = XMFLOAT3(-0.5f, 0.0f, 0.0f);
    vertices[1] = XMFLOAT3(0.5f, 0.0f, 0.0f);
    vertices[2] = XMFLOAT3(-0.3f, 0.5f, 0.0f);
    vertices[3] = XMFLOAT3(0.3f, 0.5f, 0.0f);
    vertices[4] = XMFLOAT3(-0.1f, 1.0f, 0.0f);
    vertices[5] = XMFLOAT3(0.1f, 1.0f, 0.0f);
    vertices[6] = XMFLOAT3(0.0f, 1.1f, 0.0f);
    
    D3D11_BUFFER_DESC vbDesc;
    ZeroMemory(&vbDesc, sizeof(vbDesc));
    vbDesc.Usage = D3D11_USAGE_DEFAULT;
    vbDesc.ByteWidth = sizeof(XMFLOAT3) * verticesPerBlade;
    vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    
    D3D11_SUBRESOURCE_DATA vbData;
    ZeroMemory(&vbData, sizeof(vbData));
    vbData.pSysMem = vertices.data();
    
    HRESULT hr = pDevice->CreateBuffer(&vbDesc, &vbData, m_VertexBuffer.GetAddressOf());
    if (FAILED(hr)) return false;
    
    const int indicesPerBlade = 18;
    std::vector<uint16_t> indices = {
        0, 1, 2,
        1, 3, 2,
        2, 3, 4,
        3, 5, 4,
        4, 5, 6,
        5, 6, 4
    };
    
    D3D11_BUFFER_DESC ibDesc;
    ZeroMemory(&ibDesc, sizeof(ibDesc));
    ibDesc.Usage = D3D11_USAGE_DEFAULT;
    ibDesc.ByteWidth = sizeof(uint16_t) * indicesPerBlade;
    ibDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    
    D3D11_SUBRESOURCE_DATA ibData;
    ZeroMemory(&ibData, sizeof(ibData));
    ibData.pSysMem = indices.data();
    
    hr = pDevice->CreateBuffer(&ibDesc, &ibData, m_IndexBuffer.GetAddressOf());
    if (FAILED(hr)) return false;
    
    D3D11_BUFFER_DESC instanceDesc;
    ZeroMemory(&instanceDesc, sizeof(instanceDesc));
    instanceDesc.Usage = D3D11_USAGE_DEFAULT;
    instanceDesc.ByteWidth = sizeof(GrassInstance) * m_MaxInstances;
    instanceDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_UNORDERED_ACCESS;
    instanceDesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
    instanceDesc.StructureByteStride = sizeof(GrassInstance);
    
    hr = pDevice->CreateBuffer(&instanceDesc, NULL, m_InstanceBuffer.GetAddressOf());
    if (FAILED(hr)) return false;
    
    D3D11_BUFFER_DESC cbDesc;
    ZeroMemory(&cbDesc, sizeof(cbDesc));
    cbDesc.Usage = D3D11_USAGE_DYNAMIC;
    cbDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    cbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    
    cbDesc.ByteWidth = sizeof(XMFLOAT4) * 5;
    hr = pDevice->CreateBuffer(&cbDesc, NULL, m_cbGrassParams.GetAddressOf());
    if (FAILED(hr)) return false;
    
    cbDesc.ByteWidth = sizeof(XMFLOAT4) * 3;
    hr = pDevice->CreateBuffer(&cbDesc, NULL, m_cbMaterial.GetAddressOf());
    if (FAILED(hr)) return false;
    
    return true;
}

void CN3GrassSystem::UpdateGrass(const XMFLOAT3& cameraPos, float deltaTime)
{
    ID3D11DeviceContext* pContext = CN3Base::s_lpD3DDevContext;
    if (!pContext) return;
    
    m_TimeParams.x += deltaTime;
    m_TimeParams.y = deltaTime;
    m_TimeParams.z += deltaTime * m_WindDirection.w;
    
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    HRESULT hr = pContext->Map(m_cbGrassParams.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (SUCCEEDED(hr))
    {
        XMFLOAT4* dataPtr = (XMFLOAT4*)mappedResource.pData;
        dataPtr[0] = m_WindDirection;
        dataPtr[1] = m_GrassParams;
        dataPtr[2] = m_DensityParams;
        dataPtr[3] = m_LODParams;
        dataPtr[4] = m_TimeParams;
        pContext->Unmap(m_cbGrassParams.Get(), 0);
    }
    
    ID3D11ShaderResourceView* srvs[] = {
        m_pDistributionMap ? m_pDistributionMap->GetSRV() : NULL
    };
    ID3D11UnorderedAccessView* uavs[] = {
        m_InstanceBuffer.Get()
    };
    
    pContext->CSSetShaderResources(0, 1, srvs);
    pContext->CSSetUnorderedAccessViews(0, 1, uavs, NULL);
    pContext->CSSetShader(m_ComputeShader.Get(), NULL, 0);
    
    UINT numThreadGroups = (m_MaxInstances + 255) / 256;
    pContext->Dispatch(numThreadGroups, 1, 1);
    
    ID3D11ShaderResourceView* nullSRV[1] = { NULL };
    ID3D11UnorderedAccessView* nullUAV[1] = { NULL };
    pContext->CSSetShaderResources(0, 1, nullSRV);
    pContext->CSSetUnorderedAccessViews(0, 1, nullUAV, NULL);
}

void CN3GrassSystem::Render()
{
    ID3D11DeviceContext* pContext = CN3Base::s_lpD3DDevContext;
    if (!pContext) return;
    
    pContext->VSSetShader(m_VertexShader.Get(), NULL, 0);
    pContext->PSSetShader(m_PixelShader.Get(), NULL, 0);
    
    UINT strides[2] = { sizeof(XMFLOAT3), sizeof(GrassInstance) };
    UINT offsets[2] = { 0, 0 };
    ID3D11Buffer* vbs[2] = { m_VertexBuffer.Get(), m_InstanceBuffer.Get() };
    
    pContext->IASetVertexBuffers(0, 2, vbs, strides, offsets);
    pContext->IASetIndexBuffer(m_IndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);
    pContext->IASetInputLayout(m_InputLayout.Get());
    pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    
    pContext->VSSetConstantBuffers(0, 1, m_cbGrassParams.GetAddressOf());
    pContext->PSSetConstantBuffers(0, 1, m_cbMaterial.GetAddressOf());
    
    ID3D11ShaderResourceView* srvs[] = {
        m_pGrassTexture ? m_pGrassTexture->GetSRV() : NULL,
        m_pNoiseTexture ? m_pNoiseTexture->GetSRV() : NULL
    };
    pContext->PSSetShaderResources(0, 2, srvs);
    
    pContext->DrawIndexedInstanced(18, m_MaxInstances, 0, 0, 0);
    
    ID3D11ShaderResourceView* nullSRV[2] = { NULL, NULL };
    pContext->PSSetShaderResources(0, 2, nullSRV);
}

bool CN3GrassSystem::SetGrassTexture(const std::string& filename)
{
    if (m_pGrassTexture) delete m_pGrassTexture;
    m_pGrassTexture = new CN3Texture;
    return m_pGrassTexture->LoadFromFile(filename);
}

bool CN3GrassSystem::SetNoiseTexture(const std::string& filename)
{
    if (m_pNoiseTexture) delete m_pNoiseTexture;
    m_pNoiseTexture = new CN3Texture;
    return m_pNoiseTexture->LoadFromFile(filename);
}

bool CN3GrassSystem::SetDistributionMap(const std::string& filename)
{
    if (m_pDistributionMap) delete m_pDistributionMap;
    m_pDistributionMap = new CN3Texture;
    return m_pDistributionMap->LoadFromFile(filename);
}

void CN3GrassSystem::SetWindParameters(const XMFLOAT3& direction, float strength)
{
    m_WindDirection = XMFLOAT4(direction.x, direction.y, direction.z, strength);
}

void CN3GrassSystem::SetGrassParameters(float minHeight, float maxHeight, float minWidth, float maxWidth)
{
    m_GrassParams = XMFLOAT4(minHeight, maxHeight, minWidth, maxWidth);
}

void CN3GrassSystem::SetDensityParameters(float minDensity, float maxDensity, float variation)
{
    m_DensityParams = XMFLOAT4(minDensity, maxDensity, variation, m_DensityParams.w);
}

void CN3GrassSystem::SetLODParameters(float minDistance, float maxDistance, float minScale, float maxScale)
{
    m_LODParams = XMFLOAT4(minDistance, maxDistance, minScale, maxScale);
}
