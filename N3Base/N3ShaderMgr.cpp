#include "StdAfxBase.h"
#include "N3ShaderMgr.h"

CN3ShaderMgr* CN3ShaderMgr::s_pShaderMgr = nullptr;

CN3ShaderMgr::CN3ShaderMgr()
{
    s_pShaderMgr = this;
    Init();
}

CN3ShaderMgr::~CN3ShaderMgr()
{
    Release();
    s_pShaderMgr = nullptr;
}

void CN3ShaderMgr::Init()
{
    CN3Base::Init();
    m_ShaderPath = "Shaders/";
}

void CN3ShaderMgr::Release()
{
    m_Shaders.clear();
    CN3Base::Release();
}

bool CN3ShaderMgr::CompileAndCreateShader(
    const std::string& shaderName,
    const std::string& entryPoint,
    const std::string& target,
    ShaderType type,
    const D3D_SHADER_MACRO* defines)
{
    if (shaderName.empty() || entryPoint.empty() || target.empty())
        return false;

    ReleaseShader(shaderName);

    ComPtr<ID3DBlob> pCode;
    ComPtr<ID3DBlob> pErrorMsgs;

    UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef _DEBUG
    flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

    HRESULT hr = D3DCompile(
        shaderName.c_str(),
        (SIZE_T)shaderName.length(),
        nullptr,
        defines,
        D3D_COMPILE_STANDARD_FILE_INCLUDE,
        entryPoint.c_str(),
        target.c_str(),
        flags,
        0,
        pCode.GetAddressOf(),
        pErrorMsgs.GetAddressOf());

    if (FAILED(hr))
    {
        if (pErrorMsgs)
        {
            OutputDebugStringA(static_cast<const char*>(pErrorMsgs->GetBufferPointer()));
        }
        return false;
    }

    return CreateShaderFromByteCode(shaderName, pCode.Get(), type);
}

bool CN3ShaderMgr::CreateShaderFromFile(
    const std::string& shaderName,
    const std::string& fileName,
    const std::string& entryPoint,
    const std::string& target,
    ShaderType type,
    const D3D_SHADER_MACRO* defines)
{
    if (shaderName.empty() || fileName.empty() || entryPoint.empty() || target.empty())
        return false;

    ReleaseShader(shaderName);

    ComPtr<ID3DBlob> pCode;
    HRESULT hr = CompileShaderFromFile(fileName, entryPoint, target, defines, pCode.GetAddressOf());
    if (FAILED(hr))
        return false;

    return CreateShaderFromByteCode(shaderName, pCode.Get(), type);
}

bool CN3ShaderMgr::CreateShaderFromByteCode(
    const std::string& shaderName,
    ID3DBlob* pByteCode,
    ShaderType type)
{
    if (!pByteCode || !CN3Base::s_pd3dDevice)
        return false;

    ShaderData shader;
    shader.Type = type;
    shader.ByteCode = pByteCode;

    HRESULT hr = E_FAIL;
    switch (type)
    {
    case SHADER_TYPE_VERTEX:
        hr = CN3Base::s_pd3dDevice->CreateVertexShader(
            pByteCode->GetBufferPointer(),
            pByteCode->GetBufferSize(),
            nullptr,
            shader.VS.GetAddressOf());
        break;

    case SHADER_TYPE_PIXEL:
        hr = CN3Base::s_pd3dDevice->CreatePixelShader(
            pByteCode->GetBufferPointer(),
            pByteCode->GetBufferSize(),
            nullptr,
            shader.PS.GetAddressOf());
        break;

    case SHADER_TYPE_GEOMETRY:
        hr = CN3Base::s_pd3dDevice->CreateGeometryShader(
            pByteCode->GetBufferPointer(),
            pByteCode->GetBufferSize(),
            nullptr,
            shader.GS.GetAddressOf());
        break;

    case SHADER_TYPE_COMPUTE:
        hr = CN3Base::s_pd3dDevice->CreateComputeShader(
            pByteCode->GetBufferPointer(),
            pByteCode->GetBufferSize(),
            nullptr,
            shader.CS.GetAddressOf());
        break;
    }

    if (FAILED(hr))
        return false;

    m_Shaders[shaderName] = shader;
    return true;
}

void CN3ShaderMgr::ReleaseShader(const std::string& shaderName)
{
    m_Shaders.erase(shaderName);
}

CN3ShaderMgr::ShaderData* CN3ShaderMgr::GetShader(const std::string& shaderName)
{
    auto it = m_Shaders.find(shaderName);
    if (it != m_Shaders.end())
        return &(it->second);
    return nullptr;
}

ID3DBlob* CN3ShaderMgr::GetShaderByteCode(const std::string& shaderName)
{
    auto shader = GetShader(shaderName);
    return shader ? shader->ByteCode.Get() : nullptr;
}

void CN3ShaderMgr::SetVertexShader(const std::string& shaderName)
{
    auto shader = GetShader(shaderName);
    if (!shader || shader->Type != SHADER_TYPE_VERTEX)
        return;

    if (CN3Base::s_pd3dDeviceContext)
        CN3Base::s_pd3dDeviceContext->VSSetShader(shader->VS.Get(), nullptr, 0);
}

void CN3ShaderMgr::SetPixelShader(const std::string& shaderName)
{
    auto shader = GetShader(shaderName);
    if (!shader || shader->Type != SHADER_TYPE_PIXEL)
        return;

    if (CN3Base::s_pd3dDeviceContext)
        CN3Base::s_pd3dDeviceContext->PSSetShader(shader->PS.Get(), nullptr, 0);
}

void CN3ShaderMgr::SetGeometryShader(const std::string& shaderName)
{
    auto shader = GetShader(shaderName);
    if (!shader || shader->Type != SHADER_TYPE_GEOMETRY)
        return;

    if (CN3Base::s_pd3dDeviceContext)
        CN3Base::s_pd3dDeviceContext->GSSetShader(shader->GS.Get(), nullptr, 0);
}

void CN3ShaderMgr::SetComputeShader(const std::string& shaderName)
{
    auto shader = GetShader(shaderName);
    if (!shader || shader->Type != SHADER_TYPE_COMPUTE)
        return;

    if (CN3Base::s_pd3dDeviceContext)
        CN3Base::s_pd3dDeviceContext->CSSetShader(shader->CS.Get(), nullptr, 0);
}

std::string CN3ShaderMgr::GetShaderProfile(ShaderType type, UINT majorVer, UINT minorVer)
{
    std::string profile;
    switch (type)
    {
    case SHADER_TYPE_VERTEX:   profile = "vs_"; break;
    case SHADER_TYPE_PIXEL:    profile = "ps_"; break;
    case SHADER_TYPE_GEOMETRY: profile = "gs_"; break;
    case SHADER_TYPE_COMPUTE:  profile = "cs_"; break;
    default: return "";
    }

    profile += std::to_string(majorVer) + "_" + std::to_string(minorVer);
    return profile;
}

HRESULT CN3ShaderMgr::CompileShaderFromFile(
    const std::string& fileName,
    const std::string& entryPoint,
    const std::string& target,
    const D3D_SHADER_MACRO* defines,
    ID3DBlob** ppBlobOut)
{
    if (!ppBlobOut)
        return E_INVALIDARG;

    UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef _DEBUG
    flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

    ComPtr<ID3DBlob> pErrorBlob;
    HRESULT hr = D3DCompileFromFile(
        std::wstring(fileName.begin(), fileName.end()).c_str(),
        defines,
        D3D_COMPILE_STANDARD_FILE_INCLUDE,
        entryPoint.c_str(),
        target.c_str(),
        flags,
        0,
        ppBlobOut,
        pErrorBlob.GetAddressOf());

    if (FAILED(hr))
    {
        if (pErrorBlob)
        {
            OutputDebugStringA(static_cast<const char*>(pErrorBlob->GetBufferPointer()));
        }
        return hr;
    }

    return S_OK;
}
