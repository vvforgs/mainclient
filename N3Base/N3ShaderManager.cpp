#include "StdAfxBase.h"
#include "N3ShaderManager.h"

CN3ShaderProgram::CN3ShaderProgram()
{
}

CN3ShaderProgram::~CN3ShaderProgram()
{
    Release();
}

void CN3ShaderProgram::Release()
{
    m_Variants.clear();
    CN3Base::Release();
}

bool CN3ShaderProgram::Create(const std::string& name, const std::string& vsFile, const std::string& psFile)
{
    m_Name = name;
    m_VSFile = vsFile;
    m_PSFile = psFile;
    
    return CreateVariant(0);
}

ShaderVariant* CN3ShaderProgram::GetVariant(uint32_t flags)
{
    auto it = m_Variants.find(flags);
    if (it != m_Variants.end())
        return it->second.get();
        
    if (CreateVariant(flags))
        return m_Variants[flags].get();
        
    return nullptr;
}

void CN3ShaderProgram::ReleaseVariant(uint32_t flags)
{
    m_Variants.erase(flags);
}

void CN3ShaderProgram::SetConstantBuffer(const void* data, uint32_t size)
{
    for (auto& pair : m_Variants)
    {
        if (pair.second->ConstantBuffer)
        {
            D3D11_MAPPED_SUBRESOURCE mapped;
            HRESULT hr = CN3Base::s_lpD3DDevContext->Map(pair.second->ConstantBuffer.Get(), 0,
                        D3D11_MAP_WRITE_DISCARD, 0, &mapped);
            if (SUCCEEDED(hr))
            {
                memcpy(mapped.pData, data, size);
                CN3Base::s_lpD3DDevContext->Unmap(pair.second->ConstantBuffer.Get(), 0);
            }
        }
    }
}

void CN3ShaderProgram::SetTexture(const std::string& name, ID3D11ShaderResourceView* srv)
{
    for (auto& pair : m_Variants)
    {
        const auto& resources = pair.second->Reflection.Resources;
        auto it = std::find_if(resources.begin(), resources.end(),
                              [&](const ShaderResource& r) { return r.Name == name; });
                              
        if (it != resources.end())
        {
            CN3Base::s_lpD3DDevContext->PSSetShaderResources(it->BindPoint, 1, &srv);
        }
    }
}

void CN3ShaderProgram::SetSampler(const std::string& name, ID3D11SamplerState* sampler)
{
    for (auto& pair : m_Variants)
    {
        const auto& resources = pair.second->Reflection.Resources;
        auto it = std::find_if(resources.begin(), resources.end(),
                              [&](const ShaderResource& r) { return r.Name == name; });
                              
        if (it != resources.end())
        {
            CN3Base::s_lpD3DDevContext->PSSetSamplers(it->BindPoint, 1, &sampler);
        }
    }
}

const ShaderReflection& CN3ShaderProgram::GetReflection(uint32_t flags)
{
    static ShaderReflection emptyReflection;
    auto variant = GetVariant(flags);
    return variant ? variant->Reflection : emptyReflection;
}

bool CN3ShaderProgram::CreateVariant(uint32_t flags)
{
    std::vector<D3D_SHADER_MACRO> defines;
    if (flags & (uint32_t)ShaderFlags::Skinned)
        defines.push_back({"SKINNED", "1"});
    if (flags & (uint32_t)ShaderFlags::Instanced)
        defines.push_back({"INSTANCED", "1"});
    if (flags & (uint32_t)ShaderFlags::AlphaTest)
        defines.push_back({"ALPHA_TEST", "1"});
    if (flags & (uint32_t)ShaderFlags::NormalMap)
        defines.push_back({"NORMAL_MAP", "1"});
    if (flags & (uint32_t)ShaderFlags::SpecularMap)
        defines.push_back({"SPECULAR_MAP", "1"});
    if (flags & (uint32_t)ShaderFlags::EmissiveMap)
        defines.push_back({"EMISSIVE_MAP", "1"});
    if (flags & (uint32_t)ShaderFlags::Shadows)
        defines.push_back({"SHADOWS", "1"});
    if (flags & (uint32_t)ShaderFlags::SSAO)
        defines.push_back({"SSAO", "1"});
    if (flags & (uint32_t)ShaderFlags::HDR)
        defines.push_back({"HDR", "1"});
    if (flags & (uint32_t)ShaderFlags::PBR)
        defines.push_back({"PBR", "1"});
    defines.push_back({nullptr, nullptr});
    
    ComPtr<ID3DBlob> vsBlob;
    if (!CompileShader(m_VSFile, "vs_5_0", defines.data(), vsBlob))
        return false;
        
    ComPtr<ID3DBlob> psBlob;
    if (!CompileShader(m_PSFile, "ps_5_0", defines.data(), psBlob))
        return false;
        
    auto variant = std::make_unique<ShaderVariant>();
    variant->Flags = flags;
    
    HRESULT hr = CN3Base::s_lpD3DDev->CreateVertexShader(vsBlob->GetBufferPointer(),
                 vsBlob->GetBufferSize(), nullptr, variant->VertexShader.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    hr = CN3Base::s_lpD3DDev->CreatePixelShader(psBlob->GetBufferPointer(),
            psBlob->GetBufferSize(), nullptr, variant->PixelShader.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    if (!ReflectShader(vsBlob.Get(), variant->Reflection))
        return false;
        
    if (!variant->Reflection.InputLayout.empty())
    {
        hr = CN3Base::s_lpD3DDev->CreateInputLayout(variant->Reflection.InputLayout.data(),
                (UINT)variant->Reflection.InputLayout.size(),
                vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(),
                variant->InputLayout.GetAddressOf());
        if (FAILED(hr))
            return false;
    }
    
    if (variant->Reflection.ConstantBufferSize > 0)
    {
        D3D11_BUFFER_DESC desc = {};
        desc.ByteWidth = variant->Reflection.ConstantBufferSize;
        desc.Usage = D3D11_USAGE_DYNAMIC;
        desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        
        hr = CN3Base::s_lpD3DDev->CreateBuffer(&desc, nullptr, variant->ConstantBuffer.GetAddressOf());
        if (FAILED(hr))
            return false;
    }
    
    m_Variants[flags] = std::move(variant);
    return true;
}

bool CN3ShaderProgram::CompileShader(const std::string& file, const std::string& profile,
                                    const D3D_SHADER_MACRO* defines, ComPtr<ID3DBlob>& shaderBlob)
{
    UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef _DEBUG
    flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif
    
    ComPtr<ID3DBlob> errorBlob;
    HRESULT hr = D3DCompileFromFile(std::wstring(file.begin(), file.end()).c_str(), defines, D3D_COMPILE_STANDARD_FILE_INCLUDE,
                                   "main", profile.c_str(), flags, 0, shaderBlob.GetAddressOf(),
                                   errorBlob.GetAddressOf());
                                   
    if (FAILED(hr))
    {
        if (errorBlob)
        {
            OutputDebugStringA((char*)errorBlob->GetBufferPointer());
        }
        return false;
    }
    
    return true;
}

bool CN3ShaderProgram::ReflectShader(ID3DBlob* shaderBlob, ShaderReflection& reflection)
{
    ComPtr<ID3D11ShaderReflection> reflector;
    HRESULT hr = D3DReflect(shaderBlob->GetBufferPointer(), shaderBlob->GetBufferSize(),
                           IID_ID3D11ShaderReflection, (void**)reflector.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    D3D11_SHADER_DESC shaderDesc;
    hr = reflector->GetDesc(&shaderDesc);
    if (FAILED(hr))
        return false;
        
    for (UINT i = 0; i < shaderDesc.ConstantBuffers; i++)
    {
        ID3D11ShaderReflectionConstantBuffer* cb = reflector->GetConstantBufferByIndex(i);
        D3D11_SHADER_BUFFER_DESC cbDesc;
        hr = cb->GetDesc(&cbDesc);
        if (FAILED(hr))
            continue;
            
        reflection.ConstantBufferSize = cbDesc.Size;
        
        for (UINT j = 0; j < cbDesc.Variables; j++)
        {
            ID3D11ShaderReflectionVariable* var = cb->GetVariableByIndex(j);
            D3D11_SHADER_VARIABLE_DESC varDesc;
            hr = var->GetDesc(&varDesc);
            if (FAILED(hr))
                continue;
                
            ID3D11ShaderReflectionType* type = var->GetType();
            D3D11_SHADER_TYPE_DESC typeDesc;
            hr = type->GetDesc(&typeDesc);
            if (FAILED(hr))
                continue;
                
            ShaderParameter param;
            param.Name = varDesc.Name;
            param.Type = typeDesc.Type;
            param.Offset = varDesc.StartOffset;
            param.Size = varDesc.Size;
            param.Elements = typeDesc.Elements;
            
            reflection.Constants.push_back(param);
        }
    }
    
    for (UINT i = 0; i < shaderDesc.BoundResources; i++)
    {
        D3D11_SHADER_INPUT_BIND_DESC bindDesc;
        hr = reflector->GetResourceBindingDesc(i, &bindDesc);
        if (FAILED(hr))
            continue;
            
        ShaderResource resource;
        resource.Name = bindDesc.Name;
        resource.Type = bindDesc.Type;
        resource.BindPoint = bindDesc.BindPoint;
        resource.BindCount = bindDesc.BindCount;
        
        reflection.Resources.push_back(resource);
    }
    
    for (UINT i = 0; i < shaderDesc.InputParameters; i++)
    {
        D3D11_SIGNATURE_PARAMETER_DESC paramDesc;
        hr = reflector->GetInputParameterDesc(i, &paramDesc);
        if (FAILED(hr))
            continue;
            
        D3D11_INPUT_ELEMENT_DESC elementDesc;
        elementDesc.SemanticName = paramDesc.SemanticName;
        elementDesc.SemanticIndex = paramDesc.SemanticIndex;
        elementDesc.Format = DXGI_FORMAT_R32G32B32_FLOAT;
        elementDesc.InputSlot = 0;
        elementDesc.AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;
        elementDesc.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
        elementDesc.InstanceDataStepRate = 0;
        
        reflection.InputLayout.push_back(elementDesc);
    }
    
    return true;
}

CN3ShaderManager::CN3ShaderManager()
    : m_CompileCount(0)
    , m_CompileTime(0.0f)
{
}

CN3ShaderManager::~CN3ShaderManager()
{
    Release();
}

void CN3ShaderManager::Release()
{
    m_Programs.clear();
    m_GlobalTextures.clear();
    m_GlobalSamplers.clear();
    
    m_CompileCount = 0;
    m_CompileTime = 0.0f;
    
    CN3Base::Release();
}

bool CN3ShaderManager::Create()
{
    return true;
}

CN3ShaderProgram* CN3ShaderManager::CreateProgram(const std::string& name,
        const std::string& vsFile, const std::string& psFile)
{
    auto program = std::make_unique<CN3ShaderProgram>();
    if (!program->Create(name, vsFile, psFile))
        return nullptr;
        
    auto result = program.get();
    m_Programs[name] = std::move(program);
    return result;
}

CN3ShaderProgram* CN3ShaderManager::GetProgram(const std::string& name)
{
    auto it = m_Programs.find(name);
    return it != m_Programs.end() ? it->second.get() : nullptr;
}

void CN3ShaderManager::ReleaseProgram(const std::string& name)
{
    m_Programs.erase(name);
}

void CN3ShaderManager::SetGlobalTexture(const std::string& name, ID3D11ShaderResourceView* srv)
{
    m_GlobalTextures[name] = srv;
    
    for (auto& pair : m_Programs)
    {
        pair.second->SetTexture(name, srv);
    }
}

void CN3ShaderManager::SetGlobalSampler(const std::string& name, ID3D11SamplerState* sampler)
{
    m_GlobalSamplers[name] = sampler;
    
    for (auto& pair : m_Programs)
    {
        pair.second->SetSampler(name, sampler);
    }
}

void CN3ShaderManager::SaveCache(const std::string& path)
{
}

void CN3ShaderManager::LoadCache(const std::string& path)
{
}

void CN3ShaderManager::ClearCache()
{
}

CN3ShaderManager::ShaderStats CN3ShaderManager::GetStats() const
{
    ShaderStats stats = {};
    stats.ProgramCount = (int)m_Programs.size();
    
    for (const auto& pair : m_Programs)
    {
        stats.VariantCount += (int)pair.second->GetReflection(0).Constants.size();
    }
    
    stats.CompileCount = m_CompileCount;
    stats.CompileTime = m_CompileTime;
    
    return stats;
}
