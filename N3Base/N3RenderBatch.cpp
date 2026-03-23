#include "StdAfxBase.h"
#include "N3RenderBatch.h"
#include "N3Mesh.h"
#include "N3PMesh.h"
#include "N3Material.h"
#include "N3Texture.h"

CN3RenderBatch::CN3RenderBatch()
{
    m_MaxInstanceCount = 1000;
    m_BatchThreshold = 10;
    m_DrawCallCount = 0;
    m_InstanceCount = 0;
    m_BatchCount = 0;
}

CN3RenderBatch::~CN3RenderBatch()
{
    Release();
}

void CN3RenderBatch::Release()
{
    m_InstanceBuffer = nullptr;
    m_InstanceData.clear();
    m_Batches.clear();
    
    m_DrawCallCount = 0;
    m_InstanceCount = 0;
    m_BatchCount = 0;
    
    CN3Base::Release();
}

bool CN3RenderBatch::Create()
{
    return CreateInstanceBuffer(m_MaxInstanceCount);
}

bool CN3RenderBatch::CreateInstanceBuffer(int maxInstances)
{
    ID3D11Device* pDevice = CN3Base::s_lpD3DDev;
    if (!pDevice) return false;
    
    D3D11_BUFFER_DESC desc;
    ZeroMemory(&desc, sizeof(desc));
    desc.Usage = D3D11_USAGE_DYNAMIC;
    desc.ByteWidth = sizeof(InstanceData) * maxInstances;
    desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    
    HRESULT hr = pDevice->CreateBuffer(&desc, NULL, m_InstanceBuffer.GetAddressOf());
    return SUCCEEDED(hr);
}

void CN3RenderBatch::BeginBatch()
{
    m_Batches.clear();
    m_DrawCallCount = 0;
    m_InstanceCount = 0;
    m_BatchCount = 0;
}

void CN3RenderBatch::EndBatch()
{
    for (auto& pair : m_Batches)
    {
        if (!pair.second.empty())
            FlushBatch(pair.first);
    }
    
    m_Batches.clear();
}

void CN3RenderBatch::AddMesh(CN3Mesh* pMesh, const XMFLOAT4X4& world, const BatchKey& key)
{
    if (!pMesh) return;
    
    InstanceData instance;
    XMStoreFloat4x4(&instance.World, XMLoadFloat4x4(&world));
    instance.Color = XMFLOAT4(1, 1, 1, 1);
    
    auto& batch = m_Batches[key];
    batch.push_back(std::make_pair((void*)pMesh, instance));
    
    if ((int)batch.size() >= m_BatchThreshold)
        FlushBatch(key);
}

void CN3RenderBatch::AddPMesh(CN3PMesh* pPMesh, const XMFLOAT4X4& world, const BatchKey& key)
{
    if (!pPMesh) return;
    
    InstanceData instance;
    XMStoreFloat4x4(&instance.World, XMLoadFloat4x4(&world));
    instance.Color = XMFLOAT4(1, 1, 1, 1);
    
    auto& batch = m_Batches[key];
    batch.push_back(std::make_pair((void*)pPMesh, instance));
    
    if ((int)batch.size() >= m_BatchThreshold)
        FlushBatch(key);
}

void CN3RenderBatch::FlushBatch(const BatchKey& key)
{
    auto it = m_Batches.find(key);
    if (it == m_Batches.end() || it->second.empty())
        return;
        
    ID3D11DeviceContext* pContext = CN3Base::s_lpD3DDevContext;
    if (!pContext) return;
    
    D3D11_MAPPED_SUBRESOURCE mapped;
    HRESULT hr = pContext->Map(m_InstanceBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    if (SUCCEEDED(hr))
    {
        InstanceData* pData = (InstanceData*)mapped.pData;
        int instanceCount = 0;
        
        for (const auto& pair : it->second)
        {
            if (instanceCount >= m_MaxInstanceCount)
                break;
                
            pData[instanceCount++] = pair.second;
        }
        
        pContext->Unmap(m_InstanceBuffer.Get(), 0);
        
        if (key.Material)
            key.Material->Apply();
        if (key.Texture)
            key.Texture->Apply();
            
        pContext->IASetInputLayout(key.InputLayout);
        pContext->VSSetShader(key.VertexShader, NULL, 0);
        pContext->PSSetShader(key.PixelShader, NULL, 0);
        
        UINT strides[2] = { sizeof(XMFLOAT3), sizeof(InstanceData) };
        UINT offsets[2] = { 0, 0 };
        ID3D11Buffer* vbs[2] = { NULL, m_InstanceBuffer.Get() };
        
        CN3Mesh* pMesh = (CN3Mesh*)it->second[0].first;
        if (pMesh)
        {
            vbs[0] = pMesh->GetVertexBuffer();
            pContext->IASetVertexBuffers(0, 2, vbs, strides, offsets);
            pContext->IASetIndexBuffer(pMesh->GetIndexBuffer(), DXGI_FORMAT_R16_UINT, 0);
            pContext->DrawIndexedInstanced(pMesh->GetIndexCount(), instanceCount, 0, 0, 0);
        }
        
        m_DrawCallCount++;
        m_InstanceCount += instanceCount;
        m_BatchCount++;
    }
    
    it->second.clear();
}

void CN3RenderBatch::SetMaxInstanceCount(int count)
{
    if (count <= 0 || count == m_MaxInstanceCount)
        return;
        
    m_MaxInstanceCount = count;
    CreateInstanceBuffer(count);
}

void CN3RenderBatch::SetBatchThreshold(int threshold)
{
    m_BatchThreshold = max(1, threshold);
}
