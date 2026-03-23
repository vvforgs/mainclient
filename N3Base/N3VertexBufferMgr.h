#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <wrl/client.h>
#include <unordered_map>
#include <string>

using Microsoft::WRL::ComPtr;

class CN3VertexBufferMgr : public CN3Base
{
public:
    struct BufferData
    {
        ComPtr<ID3D11Buffer> VertexBuffer;
        ComPtr<ID3D11Buffer> IndexBuffer;
        ComPtr<ID3D11InputLayout> InputLayout;
        
        UINT VertexCount;
        UINT VertexStride;
        UINT IndexCount;
        UINT Offset;
        D3D11_PRIMITIVE_TOPOLOGY PrimitiveTopology;

        BufferData()
            : VertexCount(0)
            , VertexStride(0)
            , IndexCount(0)
            , Offset(0)
            , PrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST)
        {
        }
    };

protected:
    static std::unordered_map<std::string, BufferData> m_Buffers;

public:
    CN3VertexBufferMgr();
    virtual ~CN3VertexBufferMgr();

    void Release() override;

    bool CreateVertexBuffer(
        const std::string& bufferName,
        const void* vertices,
        UINT vertexCount,
        UINT vertexStride,
        const D3D11_INPUT_ELEMENT_DESC* inputLayout,
        UINT numElements,
        const void* shaderByteCode,
        size_t byteCodeLength,
        const uint16_t* indices = nullptr,
        UINT indexCount = 0,
        D3D11_PRIMITIVE_TOPOLOGY topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    bool CreateDynamicVertexBuffer(
        const std::string& bufferName,
        UINT maxVertexCount,
        UINT vertexStride,
        const D3D11_INPUT_ELEMENT_DESC* inputLayout,
        UINT numElements,
        const void* shaderByteCode,
        size_t byteCodeLength,
        UINT maxIndexCount = 0,
        D3D11_PRIMITIVE_TOPOLOGY topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    bool UpdateVertexBuffer(
        const std::string& bufferName,
        const void* vertices,
        UINT vertexCount,
        const uint16_t* indices = nullptr,
        UINT indexCount = 0);

    void ReleaseBuffer(const std::string& bufferName);
    BufferData* GetBuffer(const std::string& bufferName);

    void SetVertexBuffer(const std::string& bufferName);
    void DrawIndexed(const std::string& bufferName);
    void Draw(const std::string& bufferName);

    bool LockVertexBuffer(const std::string& bufferName, void** ppData);
    void UnlockVertexBuffer(const std::string& bufferName);
    bool LockIndexBuffer(const std::string& bufferName, void** ppData);
    void UnlockIndexBuffer(const std::string& bufferName);

protected:
    bool CreateInputLayout(
        BufferData& buffer,
        const D3D11_INPUT_ELEMENT_DESC* inputLayout,
        UINT numElements,
        const void* shaderByteCode,
        size_t byteCodeLength);
};
