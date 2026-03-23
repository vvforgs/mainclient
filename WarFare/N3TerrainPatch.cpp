#include "StdAfx.h"
#include "N3TerrainPatch.h"
#include "N3Terrain.h"
#include "N3Eng.h"

int CN3TerrainPatch::m_VBSize[4] = { 0, 0, 0, 0 };
int CN3TerrainPatch::m_IBSize[4] = { 0, 0, 0, 0 };

CN3TerrainPatch::CN3TerrainPatch()
{
    m_bIsRender = TRUE;
    m_pRefTerrain = nullptr;
    m_pRefColorTex = nullptr;
    
    m_CellSize = 0;
    m_NumCell = 0;
    m_iLevel = 0;
    
    m_pTileTexIndx[0] = nullptr;
    m_pTileTexIndx[1] = nullptr;
    m_pIsTileFull = nullptr;
    
    m_pRefLightMapTex = nullptr;
    m_NumLightMapTex = 0;
    
    memset(m_IsBlunt, 0, sizeof(m_IsBlunt));
    memset(&m_ti_LBPoint, 0, sizeof(m_ti_LBPoint));
}

CN3TerrainPatch::~CN3TerrainPatch()
{
    Release();
}

void CN3TerrainPatch::Release()
{
    m_VertexBuffer.Reset();
    m_IndexBuffer.Reset();
    m_InstanceBuffer.Reset();
    m_LightMapVB.Reset();
    
    if (m_pTileTexIndx[0]) { delete[] m_pTileTexIndx[0]; m_pTileTexIndx[0] = nullptr; }
    if (m_pTileTexIndx[1]) { delete[] m_pTileTexIndx[1]; m_pTileTexIndx[1] = nullptr; }
    if (m_pIsTileFull) { delete[] m_pIsTileFull; m_pIsTileFull = nullptr; }
    
    if (m_pRefLightMapTex) { delete[] m_pRefLightMapTex; m_pRefLightMapTex = nullptr; }
    
    m_Instances.clear();
    
    CN3Base::Release();
}

void CN3TerrainPatch::Init()
{
    Release();
}

void CN3TerrainPatch::Init(CN3Terrain* pTerrain)
{
    if (nullptr == pTerrain) return;
    m_pRefTerrain = pTerrain;
}

bool CN3TerrainPatch::CreateBuffers()
{
    ID3D11Device* pDevice = CN3Base::s_lpD3DDev;
    if (!pDevice) return false;
    
    D3D11_BUFFER_DESC vbDesc;
    ZeroMemory(&vbDesc, sizeof(vbDesc));
    vbDesc.Usage = D3D11_USAGE_DYNAMIC;
    vbDesc.ByteWidth = sizeof(TERRAIN_VERTEX) * m_VBSize[m_iLevel];
    vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    vbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    
    HRESULT hr = pDevice->CreateBuffer(&vbDesc, nullptr, m_VertexBuffer.GetAddressOf());
    if (FAILED(hr)) return false;
    
    D3D11_BUFFER_DESC ibDesc;
    ZeroMemory(&ibDesc, sizeof(ibDesc));
    ibDesc.Usage = D3D11_USAGE_DYNAMIC;
    ibDesc.ByteWidth = sizeof(uint16_t) * m_IBSize[m_iLevel];
    ibDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    ibDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    
    hr = pDevice->CreateBuffer(&ibDesc, nullptr, m_IndexBuffer.GetAddressOf());
    if (FAILED(hr)) return false;
    
    D3D11_BUFFER_DESC instDesc;
    ZeroMemory(&instDesc, sizeof(instDesc));
    instDesc.Usage = D3D11_USAGE_DYNAMIC;
    instDesc.ByteWidth = sizeof(InstanceData) * 1000;
    instDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    instDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    
    hr = pDevice->CreateBuffer(&instDesc, nullptr, m_InstanceBuffer.GetAddressOf());
    if (FAILED(hr)) return false;
    
    return true;
}

void CN3TerrainPatch::UpdateVertexBuffer()
{
    ID3D11DeviceContext* pContext = CN3Base::s_lpD3DDevContext;
    if (!pContext || !m_VertexBuffer) return;
    
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    HRESULT hr = pContext->Map(m_VertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (FAILED(hr)) return;
    
    TERRAIN_VERTEX* pVertices = (TERRAIN_VERTEX*)mappedResource.pData;
    
    pContext->Unmap(m_VertexBuffer.Get(), 0);
}

void CN3TerrainPatch::UpdateIndexBuffer()
{
    ID3D11DeviceContext* pContext = CN3Base::s_lpD3DDevContext;
    if (!pContext || !m_IndexBuffer) return;
    
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    HRESULT hr = pContext->Map(m_IndexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (FAILED(hr)) return;
    
    uint16_t* pIndices = (uint16_t*)mappedResource.pData;
    
    pContext->Unmap(m_IndexBuffer.Get(), 0);
}

void CN3TerrainPatch::AddInstance(const XMFLOAT4X4& world, const XMFLOAT4& color,
                                 const XMFLOAT2& texScale, const XMFLOAT2& texOffset)
{
    InstanceData instance;
    instance.World = world;
    instance.Color = color;
    instance.TextureScale = texScale;
    instance.TextureOffset = texOffset;
    
    m_Instances.push_back(instance);
}

void CN3TerrainPatch::UpdateInstanceBuffer()
{
    if (m_Instances.empty()) return;
    
    ID3D11DeviceContext* pContext = CN3Base::s_lpD3DDevContext;
    if (!pContext || !m_InstanceBuffer) return;
    
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    HRESULT hr = pContext->Map(m_InstanceBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (FAILED(hr)) return;
    
    memcpy(mappedResource.pData, m_Instances.data(), sizeof(InstanceData) * m_Instances.size());
    
    pContext->Unmap(m_InstanceBuffer.Get(), 0);
}

void CN3TerrainPatch::RenderInstanced()
{
    if (m_Instances.empty()) return;
    
    ID3D11DeviceContext* pContext = CN3Base::s_lpD3DDevContext;
    if (!pContext) return;
    
    UINT strides[2] = { sizeof(TERRAIN_VERTEX), sizeof(InstanceData) };
    UINT offsets[2] = { 0, 0 };
    ID3D11Buffer* vbs[2] = { m_VertexBuffer.Get(), m_InstanceBuffer.Get() };
    pContext->IASetVertexBuffers(0, 2, vbs, strides, offsets);
    
    pContext->IASetIndexBuffer(m_IndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);
    
    pContext->DrawIndexedInstanced(m_IBSize[m_iLevel], (UINT)m_Instances.size(), 0, 0, 0);
}

void CN3TerrainPatch::Render()
{
    if (!m_bIsRender) return;
    
    ID3D11DeviceContext* pContext = CN3Base::s_lpD3DDevContext;
    if (!pContext) return;
    
    UINT stride = sizeof(TERRAIN_VERTEX);
    UINT offset = 0;
    pContext->IASetVertexBuffers(0, 1, m_VertexBuffer.GetAddressOf(), &stride, &offset);
    
    pContext->IASetIndexBuffer(m_IndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);
    
    pContext->DrawIndexed(m_IBSize[m_iLevel], 0, 0);
}

void CN3TerrainPatch::SetLevel(int level)
{
    if (level == m_iLevel) return;
    
    m_iLevel = level;
    UpdateVertexBuffer();
    UpdateIndexBuffer();
}

float CN3TerrainPatch::UVConvert(float uv)
{
    __ASSERT(m_pRefTerrain, "No terrain reference!");
    if (!m_pRefTerrain) return 0.0f;
    
    float fUVSize = (float)m_pRefTerrain->m_NumTileTex;
    float fUVDelta = 1.0f / fUVSize;
    
    return uv * fUVDelta;
}

void CN3TerrainPatch::Tick()
{
    if (!m_bIsRender) return;
    
    if (!m_Instances.empty())
    {
        UpdateInstanceBuffer();
    }
}
