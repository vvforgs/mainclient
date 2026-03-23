#include "StdAfxBase.h"
#include "N3VertexBufferMgr.h"
#include "N3Base.h"

std::unordered_map<std::string, CN3VertexBufferMgr::BufferData> CN3VertexBufferMgr::m_Buffers;

CN3VertexBufferMgr::CN3VertexBufferMgr()
{
}

CN3VertexBufferMgr::~CN3VertexBufferMgr()
{
    Release();
}

void CN3VertexBufferMgr::Release()
{
    m_Buffers.clear();
    CN3Base::Release();
}

bool CN3VertexBufferMgr::CreateVertexBuffer(
    const std::string& bufferName,
    const void* vertices,
    UINT vertexCount,
    UINT vertexStride,
    const D3D11_INPUT_ELEMENT_DESC* inputLayout,
    UINT numElements,
    const void* shaderByteCode,
    size_t byteCodeLength,
    const uint16_t* indices,
    UINT indexCount,
    D3D11_PRIMITIVE_TOPOLOGY topology)
{
    if (bufferName.empty() || !vertices || vertexCount == 0 || vertexStride == 0)
        return false;

    ReleaseBuffer(bufferName);

    BufferData buffer;
    buffer.VertexCount = vertexCount;
    buffer.VertexStride = vertexStride;
    buffer.IndexCount = indexCount;
    buffer.PrimitiveTopology = topology;

    D3D11_BUFFER_DESC vbDesc = {};
    vbDesc.Usage = D3D11_USAGE_DEFAULT;
    vbDesc.ByteWidth = vertexCount * vertexStride;
    vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA vbData = {};
    vbData.pSysMem = vertices;

    HRESULT hr = s_pd3dDevice->CreateBuffer(&vbDesc, &vbData, buffer.VertexBuffer.GetAddressOf());
    if (FAILED(hr))
        return false;

    if (indices && indexCount > 0)
    {
        D3D11_BUFFER_DESC ibDesc = {};
        ibDesc.Usage = D3D11_USAGE_DEFAULT;
        ibDesc.ByteWidth = indexCount * sizeof(uint16_t);
        ibDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

        D3D11_SUBRESOURCE_DATA ibData = {};
        ibData.pSysMem = indices;

        hr = s_pd3dDevice->CreateBuffer(&ibDesc, &ibData, buffer.IndexBuffer.GetAddressOf());
        if (FAILED(hr))
            return false;
    }

    if (!CreateInputLayout(buffer, inputLayout, numElements, shaderByteCode, byteCodeLength))
        return false;

    m_Buffers[bufferName] = buffer;
    return true;
}

bool CN3VertexBufferMgr::CreateDynamicVertexBuffer(
    const std::string& bufferName,
    UINT maxVertexCount,
    UINT vertexStride,
    const D3D11_INPUT_ELEMENT_DESC* inputLayout,
    UINT numElements,
    const void* shaderByteCode,
    size_t byteCodeLength,
    UINT maxIndexCount,
    D3D11_PRIMITIVE_TOPOLOGY topology)
{
    if (bufferName.empty() || maxVertexCount == 0 || vertexStride == 0)
        return false;

    ReleaseBuffer(bufferName);

    BufferData buffer;
    buffer.VertexCount = maxVertexCount;
    buffer.VertexStride = vertexStride;
    buffer.IndexCount = maxIndexCount;
    buffer.PrimitiveTopology = topology;

    D3D11_BUFFER_DESC vbDesc = {};
    vbDesc.Usage = D3D11_USAGE_DYNAMIC;
    vbDesc.ByteWidth = maxVertexCount * vertexStride;
    vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    vbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    HRESULT hr = s_pd3dDevice->CreateBuffer(&vbDesc, nullptr, buffer.VertexBuffer.GetAddressOf());
    if (FAILED(hr))
        return false;

    if (maxIndexCount > 0)
    {
        D3D11_BUFFER_DESC ibDesc = {};
        ibDesc.Usage = D3D11_USAGE_DYNAMIC;
        ibDesc.ByteWidth = maxIndexCount * sizeof(uint16_t);
        ibDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
        ibDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

        hr = s_pd3dDevice->CreateBuffer(&ibDesc, nullptr, buffer.IndexBuffer.GetAddressOf());
        if (FAILED(hr))
            return false;
    }

    if (!CreateInputLayout(buffer, inputLayout, numElements, shaderByteCode, byteCodeLength))
        return false;

    m_Buffers[bufferName] = buffer;
    return true;
}

bool CN3VertexBufferMgr::UpdateVertexBuffer(
    const std::string& bufferName,
    const void* vertices,
    UINT vertexCount,
    const uint16_t* indices,
    UINT indexCount)
{
    auto it = m_Buffers.find(bufferName);
    if (it == m_Buffers.end() || !vertices)
        return false;

    BufferData& buffer = it->second;
    if (vertexCount > buffer.VertexCount)
        return false;

    if (!s_pd3dDeviceContext)
        return false;

    s_pd3dDeviceContext->UpdateSubresource(buffer.VertexBuffer.Get(), 0, nullptr,
                              vertices, buffer.VertexStride * vertexCount, 0);

    if (indices && indexCount > 0 && buffer.IndexBuffer)
    {
        if (indexCount > buffer.IndexCount)
            return false;

        s_pd3dDeviceContext->UpdateSubresource(buffer.IndexBuffer.Get(), 0, nullptr,
                                  indices, sizeof(uint16_t) * indexCount, 0);
        buffer.IndexCount = indexCount;
    }

    buffer.VertexCount = vertexCount;
    return true;
}

bool CN3VertexBufferMgr::CreateInputLayout(
    BufferData& buffer,
    const D3D11_INPUT_ELEMENT_DESC* inputLayout,
    UINT numElements,
    const void* shaderByteCode,
    size_t byteCodeLength)
{
    if (!inputLayout || numElements == 0 || !shaderByteCode || byteCodeLength == 0)
        return false;

    HRESULT hr = s_pd3dDevice->CreateInputLayout(
        inputLayout,
        numElements,
        shaderByteCode,
        byteCodeLength,
        buffer.InputLayout.GetAddressOf());

    return SUCCEEDED(hr);
}

void CN3VertexBufferMgr::ReleaseBuffer(const std::string& bufferName)
{
    m_Buffers.erase(bufferName);
}

CN3VertexBufferMgr::BufferData* CN3VertexBufferMgr::GetBuffer(const std::string& bufferName)
{
    auto it = m_Buffers.find(bufferName);
    if (it != m_Buffers.end())
        return &(it->second);
    return nullptr;
}

void CN3VertexBufferMgr::SetVertexBuffer(const std::string& bufferName)
{
    auto it = m_Buffers.find(bufferName);
    if (it == m_Buffers.end())
        return;

    if (!s_pd3dDeviceContext)
        return;

    BufferData& buffer = it->second;
    UINT stride = buffer.VertexStride;
    UINT offset = buffer.Offset;

    s_pd3dDeviceContext->IASetInputLayout(buffer.InputLayout.Get());
    s_pd3dDeviceContext->IASetVertexBuffers(0, 1, buffer.VertexBuffer.GetAddressOf(), &stride, &offset);
    
    if (buffer.IndexBuffer)
        s_pd3dDeviceContext->IASetIndexBuffer(buffer.IndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);
    
    s_pd3dDeviceContext->IASetPrimitiveTopology(buffer.PrimitiveTopology);
}

void CN3VertexBufferMgr::DrawIndexed(const std::string& bufferName)
{
    auto it = m_Buffers.find(bufferName);
    if (it == m_Buffers.end() || !it->second.IndexBuffer)
        return;

    if (!s_pd3dDeviceContext)
        return;

    SetVertexBuffer(bufferName);
    s_pd3dDeviceContext->DrawIndexed(it->second.IndexCount, 0, 0);
}

void CN3VertexBufferMgr::Draw(const std::string& bufferName)
{
    auto it = m_Buffers.find(bufferName);
    if (it == m_Buffers.end())
        return;

    if (!s_pd3dDeviceContext)
        return;

    SetVertexBuffer(bufferName);
    s_pd3dDeviceContext->Draw(it->second.VertexCount, 0);
}

bool CN3VertexBufferMgr::LockVertexBuffer(const std::string& bufferName, void** ppData)
{
    auto it = m_Buffers.find(bufferName);
    if (it == m_Buffers.end() || !ppData)
        return false;

    if (!s_pd3dDeviceContext)
        return false;

    D3D11_MAPPED_SUBRESOURCE mapped;
    HRESULT hr = s_pd3dDeviceContext->Map(it->second.VertexBuffer.Get(), 0,
                              D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    if (FAILED(hr))
        return false;

    *ppData = mapped.pData;
    return true;
}

void CN3VertexBufferMgr::UnlockVertexBuffer(const std::string& bufferName)
{
    auto it = m_Buffers.find(bufferName);
    if (it == m_Buffers.end())
        return;

    if (!s_pd3dDeviceContext)
        return;

    s_pd3dDeviceContext->Unmap(it->second.VertexBuffer.Get(), 0);
}

bool CN3VertexBufferMgr::LockIndexBuffer(const std::string& bufferName, void** ppData)
{
    auto it = m_Buffers.find(bufferName);
    if (it == m_Buffers.end() || !it->second.IndexBuffer || !ppData)
        return false;

    if (!s_pd3dDeviceContext)
        return false;

    D3D11_MAPPED_SUBRESOURCE mapped;
    HRESULT hr = s_pd3dDeviceContext->Map(it->second.IndexBuffer.Get(), 0,
                              D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    if (FAILED(hr))
        return false;

    *ppData = mapped.pData;
    return true;
}

void CN3VertexBufferMgr::UnlockIndexBuffer(const std::string& bufferName)
{
    auto it = m_Buffers.find(bufferName);
    if (it == m_Buffers.end() || !it->second.IndexBuffer)
        return;

    if (!s_pd3dDeviceContext)
        return;

    s_pd3dDeviceContext->Unmap(it->second.IndexBuffer.Get(), 0);
}
