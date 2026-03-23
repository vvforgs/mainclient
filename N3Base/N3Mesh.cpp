#include "StdAfxBase.h"
#include "N3Mesh.h"
#include "N3PMesh.h"
#include "N3IMesh.h"
#include "N3ShaderSystem.h"

CN3Mesh::CN3Mesh()
    : m_VertexType(VertexType::PositionNormalTexture)
    , m_VertexStride(sizeof(N3Vertex::PositionNormalTexture))
    , m_VertexCount(0)
    , m_IndexCount(0)
{
    m_vMin = XMFLOAT3(0, 0, 0);
    m_vMax = XMFLOAT3(0, 0, 0);
}

CN3Mesh::~CN3Mesh()
{
    Release();
}

void CN3Mesh::Release()
{
    m_VertexData.clear();
    m_Indices.clear();
    ReleaseD3D11Buffers();
    
    CN3BaseFileAccess::Release();
}

template<typename T>
bool CN3Mesh::Create(const T* vertices, UINT vertexCount, const uint16_t* indices, UINT indexCount, const void* shaderByteCode, size_t byteCodeLength)
{
    if (!vertices || !indices || vertexCount == 0 || indexCount == 0)
        return false;

    Release();

    if constexpr (std::is_same_v<T, N3Vertex::Position>)
        m_VertexType = VertexType::Position;
    else if constexpr (std::is_same_v<T, N3Vertex::PositionColor>)
        m_VertexType = VertexType::PositionColor;
    else if constexpr (std::is_same_v<T, N3Vertex::PositionTexture>)
        m_VertexType = VertexType::PositionTexture;
    else if constexpr (std::is_same_v<T, N3Vertex::PositionNormalTexture>)
        m_VertexType = VertexType::PositionNormalTexture;
    else if constexpr (std::is_same_v<T, N3Vertex::PositionNormalTextureBlend>)
        m_VertexType = VertexType::PositionNormalTextureBlend;
    else if constexpr (std::is_same_v<T, N3Vertex::PositionNormalTangentTexture>)
        m_VertexType = VertexType::PositionNormalTangentTexture;
    else
        return false;

    m_VertexStride = sizeof(T);
    m_VertexCount = vertexCount;
    m_IndexCount = indexCount;

    m_VertexData.resize(m_VertexCount * m_VertexStride);
    memcpy(m_VertexData.data(), vertices, m_VertexData.size());

    m_Indices.resize(m_IndexCount);
    memcpy(m_Indices.data(), indices, m_IndexCount * sizeof(uint16_t));

    if (!CreateD3D11Buffers())
        return false;

    if (!CreateInputLayout(shaderByteCode, byteCodeLength))
        return false;

    FindMinMax();
    return true;
}

bool CN3Mesh::CreateD3D11Buffers()
{
    ReleaseD3D11Buffers();

    D3D11_BUFFER_DESC vbDesc = {};
    vbDesc.Usage = D3D11_USAGE_DEFAULT;
    vbDesc.ByteWidth = m_VertexCount * m_VertexStride;
    vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA vbData = {};
    vbData.pSysMem = m_VertexData.data();

    HRESULT hr = s_lpD3DDev->CreateBuffer(&vbDesc, &vbData, &m_pVB);
    if (FAILED(hr))
        return false;

    D3D11_BUFFER_DESC ibDesc = {};
    ibDesc.Usage = D3D11_USAGE_DEFAULT;
    ibDesc.ByteWidth = m_IndexCount * sizeof(uint16_t);
    ibDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

    D3D11_SUBRESOURCE_DATA ibData = {};
    ibData.pSysMem = m_Indices.data();

    hr = s_lpD3DDev->CreateBuffer(&ibDesc, &ibData, &m_pIB);
    if (FAILED(hr))
        return false;

    return true;
}

bool CN3Mesh::CreateInputLayout(const void* shaderByteCode, size_t byteCodeLength)
{
    const D3D11_INPUT_ELEMENT_DESC* layoutDesc = nullptr;
    UINT numElements = 0;

    switch (m_VertexType)
    {
    case VertexType::Position:
        layoutDesc = N3Vertex::Position::Layout;
        numElements = N3Vertex::Position::ElementCount;
        break;
    case VertexType::PositionColor:
        layoutDesc = N3Vertex::PositionColor::Layout;
        numElements = N3Vertex::PositionColor::ElementCount;
        break;
    case VertexType::PositionTexture:
        layoutDesc = N3Vertex::PositionTexture::Layout;
        numElements = N3Vertex::PositionTexture::ElementCount;
        break;
    case VertexType::PositionNormalTexture:
        layoutDesc = N3Vertex::PositionNormalTexture::Layout;
        numElements = N3Vertex::PositionNormalTexture::ElementCount;
        break;
    case VertexType::PositionNormalTextureBlend:
        layoutDesc = N3Vertex::PositionNormalTextureBlend::Layout;
        numElements = N3Vertex::PositionNormalTextureBlend::ElementCount;
        break;
    case VertexType::PositionNormalTangentTexture:
        layoutDesc = N3Vertex::PositionNormalTangentTexture::Layout;
        numElements = N3Vertex::PositionNormalTangentTexture::ElementCount;
        break;
    default:
        return false;
    }

    HRESULT hr = s_lpD3DDev->CreateInputLayout(
        layoutDesc,
        numElements,
        shaderByteCode,
        byteCodeLength,
        &m_pInputLayout);

    return SUCCEEDED(hr);
}

void CN3Mesh::ReleaseD3D11Buffers()
{
    m_pVB.Reset();
    m_pIB.Reset();
    m_pInputLayout.Reset();
}

void CN3Mesh::FindMinMax()
{
    if (m_VertexCount == 0 || m_VertexData.empty())
        return;

    m_vMin = XMFLOAT3(FLT_MAX, FLT_MAX, FLT_MAX);
    m_vMax = XMFLOAT3(-FLT_MAX, -FLT_MAX, -FLT_MAX);

    const uint8_t* pVertex = m_VertexData.data();
    for (UINT i = 0; i < m_VertexCount; i++)
    {
        const XMFLOAT3* pPos = reinterpret_cast<const XMFLOAT3*>(pVertex);

        m_vMin.x = std::min(m_vMin.x, pPos->x);
        m_vMin.y = std::min(m_vMin.y, pPos->y);
        m_vMin.z = std::min(m_vMin.z, pPos->z);

        m_vMax.x = std::max(m_vMax.x, pPos->x);
        m_vMax.y = std::max(m_vMax.y, pPos->y);
        m_vMax.z = std::max(m_vMax.z, pPos->z);

        pVertex += m_VertexStride;
    }
}

void CN3Mesh::Render()
{
    if (!m_pVB || !m_pIB || !m_pInputLayout || m_IndexCount == 0)
        return;

    s_lpD3DDevContext->IASetInputLayout(m_pInputLayout.Get());

    UINT stride = m_VertexStride;
    UINT offset = 0;
    s_lpD3DDevContext->IASetVertexBuffers(0, 1, m_pVB.GetAddressOf(), &stride, &offset);

    s_lpD3DDevContext->IASetIndexBuffer(m_pIB.Get(), DXGI_FORMAT_R16_UINT, 0);

    s_lpD3DDevContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    s_lpD3DDevContext->DrawIndexed(m_IndexCount, 0, 0);
}

bool CN3Mesh::Load(HANDLE hFile)
{
    if (CN3BaseFileAccess::Load(hFile) == false) return false;

    DWORD dwNum;
    ReadFile(hFile, &m_vMin, sizeof(__Vector3), &dwNum, nullptr);
    ReadFile(hFile, &m_vMax, sizeof(__Vector3), &dwNum, nullptr);

    ReadFile(hFile, &m_VertexCount, sizeof(int), &dwNum, nullptr);
    ReadFile(hFile, &m_IndexCount, sizeof(int), &dwNum, nullptr);

    if (m_VertexCount > 0)
    {
        m_VertexType = VertexType::PositionNormalTexture;
        m_VertexStride = sizeof(N3Vertex::PositionNormalTexture);
        m_VertexData.resize(m_VertexCount * m_VertexStride);
        ReadFile(hFile, m_VertexData.data(), m_VertexCount * m_VertexStride, &dwNum, nullptr);
    }

    if (m_IndexCount > 0)
    {
        m_Indices.resize(m_IndexCount);
        ReadFile(hFile, m_Indices.data(), m_IndexCount * sizeof(uint16_t), &dwNum, nullptr);
    }

    if (!CreateD3D11Buffers())
        return false;

    return true;
}

void CN3Mesh::Create_Cube(const XMFLOAT3& vMin, const XMFLOAT3& vMax)
{
    Release();

    N3Vertex::PositionNormalTexture vertices[24];
    uint16_t indices[36];

    vertices[0] = {{vMin.x, vMin.y, vMin.z}, {0, 0, -1}, {0, 1}};
    vertices[1] = {{vMin.x, vMax.y, vMin.z}, {0, 0, -1}, {0, 0}};
    vertices[2] = {{vMax.x, vMax.y, vMin.z}, {0, 0, -1}, {1, 0}};
    vertices[3] = {{vMax.x, vMin.y, vMin.z}, {0, 0, -1}, {1, 1}};

    vertices[4] = {{vMax.x, vMin.y, vMax.z}, {0, 0, 1}, {0, 1}};
    vertices[5] = {{vMax.x, vMax.y, vMax.z}, {0, 0, 1}, {0, 0}};
    vertices[6] = {{vMin.x, vMax.y, vMax.z}, {0, 0, 1}, {1, 0}};
    vertices[7] = {{vMin.x, vMin.y, vMax.z}, {0, 0, 1}, {1, 1}};

    vertices[8] = {{vMin.x, vMin.y, vMax.z}, {-1, 0, 0}, {0, 1}};
    vertices[9] = {{vMin.x, vMax.y, vMax.z}, {-1, 0, 0}, {0, 0}};
    vertices[10] = {{vMin.x, vMax.y, vMin.z}, {-1, 0, 0}, {1, 0}};
    vertices[11] = {{vMin.x, vMin.y, vMin.z}, {-1, 0, 0}, {1, 1}};

    vertices[12] = {{vMax.x, vMin.y, vMin.z}, {1, 0, 0}, {0, 1}};
    vertices[13] = {{vMax.x, vMax.y, vMin.z}, {1, 0, 0}, {0, 0}};
    vertices[14] = {{vMax.x, vMax.y, vMax.z}, {1, 0, 0}, {1, 0}};
    vertices[15] = {{vMax.x, vMin.y, vMax.z}, {1, 0, 0}, {1, 1}};

    vertices[16] = {{vMin.x, vMax.y, vMin.z}, {0, 1, 0}, {0, 1}};
    vertices[17] = {{vMin.x, vMax.y, vMax.z}, {0, 1, 0}, {0, 0}};
    vertices[18] = {{vMax.x, vMax.y, vMax.z}, {0, 1, 0}, {1, 0}};
    vertices[19] = {{vMax.x, vMax.y, vMin.z}, {0, 1, 0}, {1, 1}};

    vertices[20] = {{vMin.x, vMin.y, vMax.z}, {0, -1, 0}, {0, 1}};
    vertices[21] = {{vMin.x, vMin.y, vMin.z}, {0, -1, 0}, {0, 0}};
    vertices[22] = {{vMax.x, vMin.y, vMin.z}, {0, -1, 0}, {1, 0}};
    vertices[23] = {{vMax.x, vMin.y, vMax.z}, {0, -1, 0}, {1, 1}};

    int idx = 0;
    for (int i = 0; i < 6; i++)
    {
        indices[idx++] = i * 4 + 0;
        indices[idx++] = i * 4 + 1;
        indices[idx++] = i * 4 + 2;
        indices[idx++] = i * 4 + 0;
        indices[idx++] = i * 4 + 2;
        indices[idx++] = i * 4 + 3;
    }

    const void* vsCode = nullptr;
    size_t codeLength = 0;
    CN3ShaderSystem::GetInstance()->GetVertexShaderBytecode("Basic", &vsCode, &codeLength);

    Create(vertices, 24, indices, 36, vsCode, codeLength);
}

bool CN3Mesh::Import(CN3PMesh* pPMesh)
{
    if (!pPMesh) return false;

    Release();

    m_VertexType = VertexType::PositionNormalTexture;
    m_VertexStride = sizeof(N3Vertex::PositionNormalTexture);
    m_VertexCount = pPMesh->GetMaxNumVertices();
    m_IndexCount = pPMesh->GetMaxNumIndices();

    m_VertexData.resize(m_VertexCount * m_VertexStride);
    memcpy(m_VertexData.data(), pPMesh->GetVertices(), m_VertexData.size());

    m_Indices.resize(m_IndexCount);
    memcpy(m_Indices.data(), pPMesh->GetIndices(), m_IndexCount * sizeof(uint16_t));

    const void* vsCode = nullptr;
    size_t codeLength = 0;
    CN3ShaderSystem::GetInstance()->GetVertexShaderBytecode("Basic", &vsCode, &codeLength);

    if (!CreateD3D11Buffers() || !CreateInputLayout(vsCode, codeLength))
        return false;

    FindMinMax();
    return true;
}
