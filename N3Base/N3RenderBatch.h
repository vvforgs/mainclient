#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <vector>
#include <unordered_map>

using namespace DirectX;
using Microsoft::WRL::ComPtr;

class CN3Mesh;
class CN3PMesh;
class CN3Texture;
class CN3Material;

struct BatchKey
{
    CN3Material* Material;
    CN3Texture* Texture;
    ID3D11InputLayout* InputLayout;
    ID3D11VertexShader* VertexShader;
    ID3D11PixelShader* PixelShader;
    
    bool operator==(const BatchKey& other) const
    {
        return Material == other.Material &&
               Texture == other.Texture &&
               InputLayout == other.InputLayout &&
               VertexShader == other.VertexShader &&
               PixelShader == other.PixelShader;
    }
};

namespace std
{
    template<>
    struct hash<BatchKey>
    {
        size_t operator()(const BatchKey& k) const
        {
            return ((size_t)k.Material) ^
                   ((size_t)k.Texture << 1) ^
                   ((size_t)k.InputLayout << 2) ^
                   ((size_t)k.VertexShader << 3) ^
                   ((size_t)k.PixelShader << 4);
        }
    };
}

struct InstanceData
{
    XMFLOAT4X4 World;
    XMFLOAT4 Color;
};

class CN3RenderBatch : public CN3Base
{
public:
    CN3RenderBatch();
    virtual ~CN3RenderBatch();
    
    void Release();
    bool Create();
    void BeginBatch();
    void EndBatch();
    
    void AddMesh(CN3Mesh* pMesh, const XMFLOAT4X4& world, const BatchKey& key);
    void AddPMesh(CN3PMesh* pPMesh, const XMFLOAT4X4& world, const BatchKey& key);
    
    void SetMaxInstanceCount(int count);
    void SetBatchThreshold(int threshold);
    
    int GetDrawCallCount() const { return m_DrawCallCount; }
    int GetInstanceCount() const { return m_InstanceCount; }
    int GetBatchCount() const { return m_BatchCount; }
    
protected:
    void FlushBatch(const BatchKey& key);
    bool CreateInstanceBuffer(int maxInstances);
    
protected:
    ComPtr<ID3D11Buffer> m_InstanceBuffer;
    std::vector<InstanceData> m_InstanceData;
    
    std::unordered_map<BatchKey, std::vector<std::pair<void*, InstanceData>>> m_Batches;
    int m_MaxInstanceCount;
    int m_BatchThreshold;
    
    int m_DrawCallCount;
    int m_InstanceCount;
    int m_BatchCount;
};
