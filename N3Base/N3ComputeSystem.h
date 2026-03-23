#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <unordered_map>
#include <vector>
#include <string>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

struct ComputeDispatchParameters
{
    UINT ThreadGroupX;
    UINT ThreadGroupY;
    UINT ThreadGroupZ;
};

struct ComputeBufferDesc
{
    UINT ElementSize;
    UINT ElementCount;
    D3D11_USAGE Usage;
    UINT BindFlags;
    UINT CPUAccessFlags;
    UINT MiscFlags;
    bool IsStructured;
    bool IsRawBuffer;
};

struct ComputeShaderCacheEntry
{
    ComPtr<ID3D11ComputeShader> Shader;
    std::vector<D3D11_SIGNATURE_PARAMETER_DESC> InputParameters;
    std::vector<D3D11_SIGNATURE_PARAMETER_DESC> OutputParameters;
    std::vector<D3D11_SHADER_BUFFER_DESC> ConstantBuffers;
    std::vector<D3D11_SHADER_INPUT_BIND_DESC> Resources;
};

class CN3ComputeSystem : public CN3Base
{
public:
    CN3ComputeSystem();
    virtual ~CN3ComputeSystem();
    
    void Release() override;
    bool Create();
    
    bool CreateComputeShader(const std::string& name,
                            const void* shaderBytecode, size_t bytecodeLength);
    void SetComputeShader(const std::string& name);
    
    bool CreateBuffer(const std::string& name, const ComputeBufferDesc& desc,
                     const void* initialData = nullptr);
    void SetBuffer(const std::string& name, UINT slot, bool isUnorderedAccess = false);
    
    void* MapBuffer(const std::string& name, D3D11_MAP mapType);
    void UnmapBuffer(const std::string& name);
    
    void SetConstantBuffer(const std::string& name, UINT slot);
    void SetShaderResource(const std::string& name, UINT slot);
    void SetUnorderedAccessView(const std::string& name, UINT slot, UINT initialCount = -1);
    
    void Dispatch(UINT threadGroupX, UINT threadGroupY = 1, UINT threadGroupZ = 1);
    void DispatchIndirect(ID3D11Buffer* argsBuffer, UINT alignedByteOffset = 0);
    
    const ComputeShaderCacheEntry* GetShaderMetadata(const std::string& name) const;
    
    void BeginPerfEvent(const std::string& name);
    void EndPerfEvent();
    
protected:
    std::unordered_map<std::string, ComputeShaderCacheEntry> m_ShaderCache;
    
    struct BufferCache
    {
        ComPtr<ID3D11Buffer> Buffer;
        ComPtr<ID3D11ShaderResourceView> SRV;
        ComPtr<ID3D11UnorderedAccessView> UAV;
        ComputeBufferDesc Desc;
    };
    std::unordered_map<std::string, BufferCache> m_BufferCache;
    
    ID3D11ComputeShader* m_CurrentShader;
    
    struct PerfEventData
    {
        std::string Name;
        UINT64 StartTime;
        UINT64 EndTime;
    };
    std::vector<PerfEventData> m_PerfEvents;
    
protected:
    bool CreateShaderResourceView(BufferCache& cache);
    bool CreateUnorderedAccessView(BufferCache& cache);
    bool ExtractShaderMetadata(const std::string& name, const void* shaderBytecode,
                              size_t bytecodeLength);
};
