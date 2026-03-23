#include "StdAfxBase.h"
#include "N3IndexBufferMgr.h"
#include "N3Base.h"

CN3IndexBufferMgr::CN3IndexBufferMgr()
{
}

CN3IndexBufferMgr::~CN3IndexBufferMgr()
{
    Release();
}

void CN3IndexBufferMgr::Release()
{
    m_Buffers.clear();
    CN3Base::Release();
}

bool CN3IndexBufferMgr::CreateIndexBuffer(
    const std::string& bufferName,
    const void* indices,
    UINT indexCount,
    DXGI_FORMAT format,
    D3D11_PRIMITIVE_TOPOLOGY topology)
{
    if (bufferName.empty() || !indices || indexCount == 0)
        return false;

    ReleaseBuffer(bufferName);

    BufferData buffer;
    buffer.IndexCount = indexCount;
    buffer.Format = format;
    buffer.PrimitiveTopology = topology;

    D3D11_BUFFER_DESC ibDesc;
    ZeroMemory(&ibDesc, sizeof(ibDesc));
    ibDesc.Usage = D3D11_USAGE_DEFAULT;
    ibDesc.ByteWidth = indexCount * GetFormatSize(format);
    ibDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

    D3D11_SUBRESOURCE_DATA ibData;
    ZeroMemory(&ibData, sizeof(ibData));
    ibData.pSysMem = indices;

    HRESULT hr = s_lpD3DDev->CreateBuffer(&ibDesc, &ibData, buffer.IndexBuffer.GetAddressOf());
    if (FAILED(hr))
        return false;

    m_Buffers[bufferName] = buffer;
    return true;
}

bool CN3IndexBufferMgr::CreateDynamicIndexBuffer(
    const std::string& bufferName,
    UINT maxIndexCount,
    DXGI_FORMAT format,
    D3D11_PRIMITIVE_TOPOLOGY topology)
{
    if (bufferName.empty() || maxIndexCount == 0)
        return false;

    ReleaseBuffer(bufferName);

    BufferData buffer;
    buffer.IndexCount = maxIndexCount;
    buffer.Format = format;
    buffer.PrimitiveTopology = topology;

    D3D11_BUFFER_DESC ibDesc;
    ZeroMemory(&ibDesc, sizeof(ibDesc));
    ibDesc.Usage = D3D11_USAGE_DYNAMIC;
    ibDesc.ByteWidth = maxIndexCount * GetFormatSize(format);
    ibDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    ibDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    HRESULT hr = s_lpD3DDev->CreateBuffer(&ibDesc, nullptr, buffer.IndexBuffer.GetAddressOf());
    if (FAILED(hr))
        return false;

    m_Buffers[bufferName] = buffer;
    return true;
}

bool CN3IndexBufferMgr::UpdateIndexBuffer(
    const std::string& bufferName,
    const void* indices,
    UINT indexCount)
{
    auto it = m_Buffers.find(bufferName);
    if (it == m_Buffers.end() || !indices)
        return false;

    BufferData& buffer = it->second;
    if (indexCount > buffer.IndexCount)
        return false;

    ID3D11DeviceContext* pContext = nullptr;
    s_lpD3DDev->GetImmediateContext(&pContext);
    if (!pContext)
        return false;

    pContext->UpdateSubresource(buffer.IndexBuffer.Get(), 0, nullptr,
                              indices, GetFormatSize(buffer.Format) * indexCount, 0);

    buffer.IndexCount = indexCount;
    return true;
}

void CN3IndexBufferMgr::ReleaseBuffer(const std::string& bufferName)
{
    m_Buffers.erase(bufferName);
}

CN3IndexBufferMgr::BufferData* CN3IndexBufferMgr::GetBuffer(const std::string& bufferName)
{
    auto it = m_Buffers.find(bufferName);
    if (it != m_Buffers.end())
        return &(it->second);
    return nullptr;
}

void CN3IndexBufferMgr::SetIndexBuffer(const std::string& bufferName)
{
    auto it = m_Buffers.find(bufferName);
    if (it == m_Buffers.end())
        return;

    ID3D11DeviceContext* pContext = nullptr;
    s_lpD3DDev->GetImmediateContext(&pContext);
    if (!pContext)
        return;

    BufferData& buffer = it->second;
    pContext->IASetIndexBuffer(buffer.IndexBuffer.Get(), buffer.Format, 0);
    pContext->IASetPrimitiveTopology(buffer.PrimitiveTopology);
}

void CN3IndexBufferMgr::DrawIndexed(const std::string& bufferName, UINT startIndexLocation, INT baseVertexLocation)
{
    auto it = m_Buffers.find(bufferName);
    if (it == m_Buffers.end())
        return;

    ID3D11DeviceContext* pContext = nullptr;
    s_lpD3DDev->GetImmediateContext(&pContext);
    if (!pContext)
        return;

    SetIndexBuffer(bufferName);
    pContext->DrawIndexed(it->second.IndexCount, startIndexLocation, baseVertexLocation);
}

bool CN3IndexBufferMgr::LockIndexBuffer(const std::string& bufferName, void** ppData)
{
    auto it = m_Buffers.find(bufferName);
    if (it == m_Buffers.end() || !ppData)
        return false;

    ID3D11DeviceContext* pContext = nullptr;
    s_lpD3DDev->GetImmediateContext(&pContext);
    if (!pContext)
        return false;

    D3D11_MAPPED_SUBRESOURCE mapped;
    HRESULT hr = pContext->Map(it->second.IndexBuffer.Get(), 0,
                              D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    if (FAILED(hr))
        return false;

    *ppData = mapped.pData;
    return true;
}

void CN3IndexBufferMgr::UnlockIndexBuffer(const std::string& bufferName)
{
    auto it = m_Buffers.find(bufferName);
    if (it == m_Buffers.end())
        return;

    ID3D11DeviceContext* pContext = nullptr;
    s_lpD3DDev->GetImmediateContext(&pContext);
    if (!pContext)
        return;

    pContext->Unmap(it->second.IndexBuffer.Get(), 0);
}

UINT CN3IndexBufferMgr::GetFormatSize(DXGI_FORMAT format)
{
    switch (format)
    {
    case DXGI_FORMAT_R16_UINT:
        return sizeof(uint16_t);
    case DXGI_FORMAT_R32_UINT:
        return sizeof(uint32_t);
    default:
        return sizeof(uint16_t);
    }
}
