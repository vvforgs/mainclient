#include "StdAfxBase.h"
#include "N3ComputeSystem.h"
#include <d3dcompiler.h>

CN3ComputeSystem::CN3ComputeSystem()
    : m_CurrentShader(nullptr)
{
}

CN3ComputeSystem::~CN3ComputeSystem()
{
    Release();
}

void CN3ComputeSystem::Release()
{
    m_ShaderCache.clear();
    m_BufferCache.clear();
    m_PerfEvents.clear();
    m_CurrentShader = nullptr;
    
    CN3Base::Release();
}

bool CN3ComputeSystem::Create()
{
    return true;
}

bool CN3ComputeSystem::CreateComputeShader(const std::string& name,
        const void* shaderBytecode, size_t bytecodeLength)
{
    if (!shaderBytecode || bytecodeLength == 0)
        return false;
        
    ComPtr<ID3D11ComputeShader> shader;
    HRESULT hr = CN3Base::s_pd3dDevice->CreateComputeShader(shaderBytecode,
                 bytecodeLength, nullptr, shader.GetAddressOf());
                 
    if (FAILED(hr))
        return false;
        
    ComputeShaderCacheEntry entry;
    entry.Shader = shader;
    
    if (!ExtractShaderMetadata(name, shaderBytecode, bytecodeLength))
        return false;
        
    m_ShaderCache[name] = std::move(entry);
    return true;
}

void CN3ComputeSystem::SetComputeShader(const std::string& name)
{
    auto it = m_ShaderCache.find(name);
    if (it != m_ShaderCache.end())
    {
        m_CurrentShader = it->second.Shader.Get();
        CN3Base::s_pd3dDeviceContext->CSSetShader(m_CurrentShader, nullptr, 0);
    }
}

bool CN3ComputeSystem::CreateBuffer(const std::string& name,
                                  const ComputeBufferDesc& desc, const void* initialData)
{
    D3D11_BUFFER_DESC bufferDesc = {};
    bufferDesc.ByteWidth = desc.ElementSize * desc.ElementCount;
    bufferDesc.Usage = desc.Usage;
    bufferDesc.BindFlags = desc.BindFlags;
    bufferDesc.CPUAccessFlags = desc.CPUAccessFlags;
    bufferDesc.MiscFlags = desc.MiscFlags;
    
    if (desc.IsStructured)
        bufferDesc.MiscFlags |= D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
        
    if (desc.IsRawBuffer)
        bufferDesc.MiscFlags |= D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
        
    if (desc.IsStructured)
        bufferDesc.StructureByteStride = desc.ElementSize;
        
    D3D11_SUBRESOURCE_DATA initData = {};
    initData.pSysMem = initialData;
    
    BufferCache cache;
    cache.Desc = desc;
    
    HRESULT hr = CN3Base::s_pd3dDevice->CreateBuffer(&bufferDesc,
                 initialData ? &initData : nullptr, cache.Buffer.GetAddressOf());
                 
    if (FAILED(hr))
        return false;
        
    if (desc.BindFlags & D3D11_BIND_SHADER_RESOURCE)
    {
        if (!CreateShaderResourceView(cache))
            return false;
    }
    
    if (desc.BindFlags & D3D11_BIND_UNORDERED_ACCESS)
    {
        if (!CreateUnorderedAccessView(cache))
            return false;
    }
    
    m_BufferCache[name] = std::move(cache);
    return true;
}

void CN3ComputeSystem::SetBuffer(const std::string& name, UINT slot,
                                bool isUnorderedAccess)
{
    auto it = m_BufferCache.find(name);
    if (it != m_BufferCache.end())
    {
        if (isUnorderedAccess)
        {
            if (it->second.UAV)
            {
                CN3Base::s_pd3dDeviceContext->CSSetUnorderedAccessViews(slot, 1,
                        it->second.UAV.GetAddressOf(), nullptr);
            }
        }
        else
        {
            if (it->second.SRV)
            {
                CN3Base::s_pd3dDeviceContext->CSSetShaderResources(slot, 1,
                        it->second.SRV.GetAddressOf());
            }
        }
    }
}

void* CN3ComputeSystem::MapBuffer(const std::string& name, D3D11_MAP mapType)
{
    auto it = m_BufferCache.find(name);
    if (it != m_BufferCache.end())
    {
        D3D11_MAPPED_SUBRESOURCE mappedResource;
        HRESULT hr = CN3Base::s_pd3dDeviceContext->Map(it->second.Buffer.Get(), 0,
                     mapType, 0, &mappedResource);
                     
        if (SUCCEEDED(hr))
            return mappedResource.pData;
    }
    return nullptr;
}

void CN3ComputeSystem::UnmapBuffer(const std::string& name)
{
    auto it = m_BufferCache.find(name);
    if (it != m_BufferCache.end())
    {
        CN3Base::s_pd3dDeviceContext->Unmap(it->second.Buffer.Get(), 0);
    }
}

void CN3ComputeSystem::SetConstantBuffer(const std::string& name, UINT slot)
{
    auto it = m_BufferCache.find(name);
    if (it != m_BufferCache.end())
    {
        CN3Base::s_pd3dDeviceContext->CSSetConstantBuffers(slot, 1,
                it->second.Buffer.GetAddressOf());
    }
}

void CN3ComputeSystem::SetShaderResource(const std::string& name, UINT slot)
{
    auto it = m_BufferCache.find(name);
    if (it != m_BufferCache.end() && it->second.SRV)
    {
        CN3Base::s_pd3dDeviceContext->CSSetShaderResources(slot, 1,
                it->second.SRV.GetAddressOf());
    }
}

void CN3ComputeSystem::SetUnorderedAccessView(const std::string& name, UINT slot,
        UINT initialCount)
{
    auto it = m_BufferCache.find(name);
    if (it != m_BufferCache.end() && it->second.UAV)
    {
        CN3Base::s_pd3dDeviceContext->CSSetUnorderedAccessViews(slot, 1,
                it->second.UAV.GetAddressOf(), &initialCount);
    }
}

void CN3ComputeSystem::Dispatch(UINT threadGroupX, UINT threadGroupY, UINT threadGroupZ)
{
    if (m_CurrentShader)
    {
        CN3Base::s_pd3dDeviceContext->Dispatch(threadGroupX, threadGroupY, threadGroupZ);
    }
}

void CN3ComputeSystem::DispatchIndirect(ID3D11Buffer* argsBuffer,
                                       UINT alignedByteOffset)
{
    if (m_CurrentShader && argsBuffer)
    {
        CN3Base::s_pd3dDeviceContext->DispatchIndirect(argsBuffer, alignedByteOffset);
    }
}

const ComputeShaderCacheEntry* CN3ComputeSystem::GetShaderMetadata(
    const std::string& name) const
{
    auto it = m_ShaderCache.find(name);
    if (it != m_ShaderCache.end())
    {
        return &it->second;
    }
    return nullptr;
}

void CN3ComputeSystem::BeginPerfEvent(const std::string& name)
{
    PerfEventData event;
    event.Name = name;
    event.StartTime = 0;
    m_PerfEvents.push_back(event);
}

void CN3ComputeSystem::EndPerfEvent()
{
    if (!m_PerfEvents.empty())
    {
        m_PerfEvents.back().EndTime = 0;
    }
}

bool CN3ComputeSystem::CreateShaderResourceView(BufferCache& cache)
{
    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
    
    if (cache.Desc.IsStructured)
    {
        srvDesc.Format = DXGI_FORMAT_UNKNOWN;
        srvDesc.ViewDimension = D3D11_SRV_DIMENSION_BUFFER;
        srvDesc.Buffer.FirstElement = 0;
        srvDesc.Buffer.NumElements = cache.Desc.ElementCount;
    }
    else if (cache.Desc.IsRawBuffer)
    {
        srvDesc.Format = DXGI_FORMAT_R32_TYPELESS;
        srvDesc.ViewDimension = D3D11_SRV_DIMENSION_BUFFEREX;
        srvDesc.BufferEx.FirstElement = 0;
        srvDesc.BufferEx.NumElements = cache.Desc.ElementCount;
        srvDesc.BufferEx.Flags = D3D11_BUFFEREX_SRV_FLAG_RAW;
    }
    else
    {
        srvDesc.Format = DXGI_FORMAT_R32_FLOAT;
        srvDesc.ViewDimension = D3D11_SRV_DIMENSION_BUFFER;
        srvDesc.Buffer.FirstElement = 0;
        srvDesc.Buffer.NumElements = cache.Desc.ElementCount;
    }
    
    HRESULT hr = CN3Base::s_pd3dDevice->CreateShaderResourceView(cache.Buffer.Get(),
                 &srvDesc, cache.SRV.GetAddressOf());
                 
    return SUCCEEDED(hr);
}

bool CN3ComputeSystem::CreateUnorderedAccessView(BufferCache& cache)
{
    D3D11_UNORDERED_ACCESS_VIEW_DESC uavDesc = {};
    
    if (cache.Desc.IsStructured)
    {
        uavDesc.Format = DXGI_FORMAT_UNKNOWN;
        uavDesc.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
        uavDesc.Buffer.FirstElement = 0;
        uavDesc.Buffer.NumElements = cache.Desc.ElementCount;
        uavDesc.Buffer.Flags = 0;
    }
    else if (cache.Desc.IsRawBuffer)
    {
        uavDesc.Format = DXGI_FORMAT_R32_TYPELESS;
        uavDesc.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
        uavDesc.Buffer.FirstElement = 0;
        uavDesc.Buffer.NumElements = cache.Desc.ElementCount;
        uavDesc.Buffer.Flags = D3D11_BUFFER_UAV_FLAG_RAW;
    }
    else
    {
        uavDesc.Format = DXGI_FORMAT_R32_FLOAT;
        uavDesc.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
        uavDesc.Buffer.FirstElement = 0;
        uavDesc.Buffer.NumElements = cache.Desc.ElementCount;
        uavDesc.Buffer.Flags = 0;
    }
    
    HRESULT hr = CN3Base::s_pd3dDevice->CreateUnorderedAccessView(cache.Buffer.Get(),
                 &uavDesc, cache.UAV.GetAddressOf());
                 
    return SUCCEEDED(hr);
}

bool CN3ComputeSystem::ExtractShaderMetadata(const std::string& name,
        const void* shaderBytecode, size_t bytecodeLength)
{
    ComPtr<ID3D11ShaderReflection> reflection;
    HRESULT hr = D3DReflect(shaderBytecode, bytecodeLength,
                           IID_ID3D11ShaderReflection, (void**)reflection.GetAddressOf());
                           
    if (FAILED(hr))
        return false;
        
    auto& entry = m_ShaderCache[name];
    
    D3D11_SHADER_DESC shaderDesc;
    hr = reflection->GetDesc(&shaderDesc);
    if (FAILED(hr))
        return false;
        
    for (UINT i = 0; i < shaderDesc.InputParameters; i++)
    {
        D3D11_SIGNATURE_PARAMETER_DESC paramDesc;
        hr = reflection->GetInputParameterDesc(i, &paramDesc);
        if (SUCCEEDED(hr))
        {
            entry.InputParameters.push_back(paramDesc);
        }
    }
    
    for (UINT i = 0; i < shaderDesc.OutputParameters; i++)
    {
        D3D11_SIGNATURE_PARAMETER_DESC paramDesc;
        hr = reflection->GetOutputParameterDesc(i, &paramDesc);
        if (SUCCEEDED(hr))
        {
            entry.OutputParameters.push_back(paramDesc);
        }
    }
    
    for (UINT i = 0; i < shaderDesc.ConstantBuffers; i++)
    {
        ID3D11ShaderReflectionConstantBuffer* cb = reflection->GetConstantBufferByIndex(i);
        D3D11_SHADER_BUFFER_DESC bufferDesc;
        hr = cb->GetDesc(&bufferDesc);
        if (SUCCEEDED(hr))
        {
            entry.ConstantBuffers.push_back(bufferDesc);
        }
    }
    
    for (UINT i = 0; i < shaderDesc.BoundResources; i++)
    {
        D3D11_SHADER_INPUT_BIND_DESC resourceDesc;
        hr = reflection->GetResourceBindingDesc(i, &resourceDesc);
        if (SUCCEEDED(hr))
        {
            entry.Resources.push_back(resourceDesc);
        }
    }
    
    return true;
}
