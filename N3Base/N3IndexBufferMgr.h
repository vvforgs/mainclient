#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <wrl/client.h>
#include <unordered_map>
#include <vector>

using Microsoft::WRL::ComPtr;

class CN3IndexBufferMgr : public CN3Base
{
public:
    struct BufferData
    {
        ComPtr<ID3D11Buffer> IndexBuffer;
        UINT IndexCount;
        DXGI_FORMAT Format;
        D3D11_PRIMITIVE_TOPOLOGY PrimitiveTopology;
        
        BufferData()
            : IndexCount(0)
            , Format(DXGI_FORMAT_R16_UINT)
            , PrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST)
        {}
    };

protected:
    std::unordered_map<std::string, BufferData> m_Buffers;

public:
    bool CreateIndexBuffer(
        const std::string& bufferName,
        const void* indices,
        UINT indexCount,
        DXGI_FORMAT format = DXGI_FORMAT_R16_UINT,
        D3D11_PRIMITIVE_TOPOLOGY topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    bool CreateDynamicIndexBuffer(
        const std::string& bufferName,
        UINT maxIndexCount,
        DXGI_FORMAT format = DXGI_FORMAT_R16_UINT,
        D3D11_PRIMITIVE_TOPOLOGY topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    bool UpdateIndexBuffer(
        const std::string& bufferName,
        const void* indices,
        UINT indexCount);

    void ReleaseBuffer(const std::string& bufferName);
    void Release() override;
    
    BufferData* GetBuffer(const std::string& bufferName);
    
    void SetIndexBuffer(const std::string& bufferName);
    void DrawIndexed(const std::string& bufferName, UINT startIndexLocation = 0, INT baseVertexLocation = 0);

    bool LockIndexBuffer(const std::string& bufferName, void** ppData);
    void UnlockIndexBuffer(const std::string& bufferName);

    static UINT GetFormatSize(DXGI_FORMAT format);

public:
    CN3IndexBufferMgr();
    virtual ~CN3IndexBufferMgr();
};
