#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>

using Microsoft::WRL::ComPtr;

enum class ShaderFlags : uint32_t
{
    None = 0,
    Skinned = 1 << 0,
    Instanced = 1 << 1,
    AlphaTest = 1 << 2,
    NormalMap = 1 << 3,
    SpecularMap = 1 << 4,
    EmissiveMap = 1 << 5,
    Shadows = 1 << 6,
    SSAO = 1 << 7,
    HDR = 1 << 8,
    PBR = 1 << 9
};

struct ShaderParameter
{
    std::string Name;
    D3D_SHADER_VARIABLE_TYPE Type;
    uint32_t Offset;
    uint32_t Size;
    uint32_t Elements;
    uint32_t BindPoint;
    uint32_t BindCount;
};

struct ShaderResource
{
    std::string Name;
    D3D_SHADER_INPUT_TYPE Type;
    uint32_t BindPoint;
    uint32_t BindCount;
};

struct ShaderReflection
{
    std::vector<ShaderParameter> Constants;
    std::vector<ShaderResource> Resources;
    std::vector<D3D11_INPUT_ELEMENT_DESC> InputLayout;
    uint32_t ConstantBufferSize;
};

struct ShaderVariant
{
    ComPtr<ID3D11VertexShader> VertexShader;
    ComPtr<ID3D11PixelShader> PixelShader;
    ComPtr<ID3D11InputLayout> InputLayout;
    ComPtr<ID3D11Buffer> ConstantBuffer;
    ShaderReflection Reflection;
    uint32_t Flags;
};

class CN3ShaderProgram : public CN3Base
{
public:
    CN3ShaderProgram();
    virtual ~CN3ShaderProgram();
    
    bool Create(const std::string& name, const std::string& vsFile, const std::string& psFile);
    void Release() override;
    
    ShaderVariant* GetVariant(uint32_t flags);
    void ReleaseVariant(uint32_t flags);
    
    void SetConstantBuffer(const void* data, uint32_t size);
    void SetTexture(const std::string& name, ID3D11ShaderResourceView* srv);
    void SetSampler(const std::string& name, ID3D11SamplerState* sampler);
    
    const ShaderReflection& GetReflection(uint32_t flags);
    
protected:
    bool CreateVariant(uint32_t flags);
    bool CompileShader(const std::string& file, const std::string& profile, const D3D_SHADER_MACRO* defines,
                      ComPtr<ID3DBlob>& shaderBlob);
    bool ReflectShader(ID3DBlob* shaderBlob, ShaderReflection& reflection);
    
protected:
    std::string m_Name;
    std::string m_VSFile;
    std::string m_PSFile;
    std::unordered_map<uint32_t, std::unique_ptr<ShaderVariant>> m_Variants;
};

class CN3ShaderManager : public CN3Base
{
public:
    CN3ShaderManager();
    virtual ~CN3ShaderManager();
    
    void Release() override;
    bool Create();
    
    CN3ShaderProgram* CreateProgram(const std::string& name, const std::string& vsFile, const std::string& psFile);
    CN3ShaderProgram* GetProgram(const std::string& name);
    void ReleaseProgram(const std::string& name);
    
    void SetGlobalTexture(const std::string& name, ID3D11ShaderResourceView* srv);
    void SetGlobalSampler(const std::string& name, ID3D11SamplerState* sampler);
    
    void SaveCache(const std::string& path);
    void LoadCache(const std::string& path);
    void ClearCache();
    
    struct ShaderStats
    {
        int ProgramCount;
        int VariantCount;
        size_t CacheSize;
        int CompileCount;
        float CompileTime;
    };
    
    ShaderStats GetStats() const;
    
protected:
    std::unordered_map<std::string, std::unique_ptr<CN3ShaderProgram>> m_Programs;
    
    std::unordered_map<std::string, ID3D11ShaderResourceView*> m_GlobalTextures;
    std::unordered_map<std::string, ID3D11SamplerState*> m_GlobalSamplers;
    
    int m_CompileCount;
    float m_CompileTime;
};
