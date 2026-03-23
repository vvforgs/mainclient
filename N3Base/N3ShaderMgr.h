#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <d3dcompiler.h>
#include <wrl/client.h>
#include <map>
#include <string>

using Microsoft::WRL::ComPtr;

enum ShaderType
{
    SHADER_TYPE_VERTEX,
    SHADER_TYPE_PIXEL,
    SHADER_TYPE_GEOMETRY,
    SHADER_TYPE_COMPUTE
};

class CN3ShaderMgr : public CN3Base
{
public:
    struct ShaderData
    {
        ShaderType Type;
        ComPtr<ID3DBlob> ByteCode;
        ComPtr<ID3D11VertexShader> VS;
        ComPtr<ID3D11PixelShader> PS;
        ComPtr<ID3D11GeometryShader> GS;
        ComPtr<ID3D11ComputeShader> CS;
    };

    static CN3ShaderMgr* s_pShaderMgr;

protected:
    std::map<std::string, ShaderData> m_Shaders;
    std::string m_ShaderPath;

public:
    CN3ShaderMgr();
    virtual ~CN3ShaderMgr();

    void Init();
    void Release() override;

    bool CompileAndCreateShader(
        const std::string& shaderName,
        const std::string& entryPoint,
        const std::string& target,
        ShaderType type,
        const D3D_SHADER_MACRO* defines = nullptr);

    bool CreateShaderFromFile(
        const std::string& shaderName,
        const std::string& fileName,
        const std::string& entryPoint,
        const std::string& target,
        ShaderType type,
        const D3D_SHADER_MACRO* defines = nullptr);

    bool CreateShaderFromByteCode(
        const std::string& shaderName,
        ID3DBlob* pByteCode,
        ShaderType type);

    void ReleaseShader(const std::string& shaderName);

    ShaderData* GetShader(const std::string& shaderName);
    ID3DBlob* GetShaderByteCode(const std::string& shaderName);

    void SetVertexShader(const std::string& shaderName);
    void SetPixelShader(const std::string& shaderName);
    void SetGeometryShader(const std::string& shaderName);
    void SetComputeShader(const std::string& shaderName);

    static std::string GetShaderProfile(ShaderType type, UINT majorVer = 5, UINT minorVer = 0);

    void SetShaderPath(const std::string& path) { m_ShaderPath = path; }
    const std::string& GetShaderPath() const { return m_ShaderPath; }

protected:
    HRESULT CompileShaderFromFile(
        const std::string& fileName,
        const std::string& entryPoint,
        const std::string& target,
        const D3D_SHADER_MACRO* defines,
        ID3DBlob** ppBlobOut);
};
