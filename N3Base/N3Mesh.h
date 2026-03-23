#pragma once

#include "N3BaseFileAccess.h"
#include "N3Vertex.h"
#include <d3d11.h>
#include <wrl/client.h>
#include <vector>

using Microsoft::WRL::ComPtr;

class CN3IMesh;
class CN3PMesh;

class CN3Mesh : public CN3BaseFileAccess
{
public:
    enum class VertexType
    {
        Position,
        PositionColor,
        PositionTexture,
        PositionNormalTexture,
        PositionNormalTextureBlend,
        PositionNormalTangentTexture
    };

protected:
    std::vector<uint8_t> m_VertexData;
    std::vector<uint16_t> m_Indices;

    ComPtr<ID3D11Buffer> m_pVB;
    ComPtr<ID3D11Buffer> m_pIB;
    ComPtr<ID3D11InputLayout> m_pInputLayout;

    VertexType m_VertexType;
    UINT m_VertexStride;
    UINT m_VertexCount;
    UINT m_IndexCount;

    XMFLOAT3 m_vMin;
    XMFLOAT3 m_vMax;

public:
    CN3Mesh();
    virtual ~CN3Mesh();

    void Release() override;

    const XMFLOAT3& Min() const { return m_vMin; }
    const XMFLOAT3& Max() const { return m_vMax; }

    const void* VertexData() const { return m_VertexData.data(); }
    const uint16_t* Indices() const { return m_Indices.data(); }
    UINT VertexCount() const { return m_VertexCount; }
    UINT IndexCount() const { return m_IndexCount; }

    ID3D11Buffer* GetVertexBuffer() const { return m_pVB.Get(); }
    ID3D11Buffer* GetIndexBuffer() const { return m_pIB.Get(); }
    ID3D11InputLayout* GetInputLayout() const { return m_pInputLayout.Get(); }
    UINT GetVertexStride() const { return m_VertexStride; }

    DXGI_FORMAT GetIndexFormat() const { return DXGI_FORMAT_R16_UINT; }
    VertexType GetVertexType() const { return m_VertexType; }

    template<typename T>
    bool Create(const T* vertices, UINT vertexCount, const uint16_t* indices, UINT indexCount, const void* shaderByteCode, size_t byteCodeLength);
    
    void Create_Cube(const XMFLOAT3& vMin, const XMFLOAT3& vMax);
    bool Import(CN3PMesh* pPMesh);
    bool Load(HANDLE hFile) override;
    
    void Render();

#ifdef _N3TOOL
    bool Import(CN3IMesh* pIMesh);    
    bool Save(HANDLE hFile) override;
    void Create_Axis(float fLength);
    void MakeIndexed();
    void ReGenerateSmoothNormal();
#endif

protected:
    void FindMinMax();

    bool CreateD3D11Buffers();
    bool CreateInputLayout(const void* shaderByteCode, size_t byteCodeLength);
    void ReleaseD3D11Buffers();
};
