#include "StdAfxBase.h"
#include "N3ShaderSystem.h"
#include "N3Eng.h"
#include <fstream>
#include <sstream>
#include "N3DebugSystem.h"
#include <d3dcompiler.h>

CN3ShaderSystem* CN3ShaderSystem::s_pInstance = nullptr;

CN3ShaderSystem* CN3ShaderSystem::GetInstance()
{
    if (!s_pInstance)
        s_pInstance = new CN3ShaderSystem();
    return s_pInstance;
}

CN3ShaderSystem::CN3ShaderSystem()
{
    ZeroMemory(&m_ConstantBufferData, sizeof(ConstantBufferData));
    m_ConstantBufferData.World = XMMatrixIdentity();
    m_ConstantBufferData.View = XMMatrixIdentity();
    m_ConstantBufferData.Projection = XMMatrixIdentity();
}

CN3ShaderSystem::~CN3ShaderSystem()
{
    Release();
}

void CN3ShaderSystem::Release()
{
    m_pConstantBuffer.Reset();
    m_pInputLayout.Reset();
    m_pBasicPS.Reset();
    m_pBasicVS.Reset();
    
    m_VertexShaders.clear();
    m_PixelShaders.clear();
    m_InputLayouts.clear();
    
    m_ShaderPrograms.clear();
    m_ConstantBuffers.clear();
    
    if (s_pInstance)
    {
        delete s_pInstance;
        s_pInstance = nullptr;
    }
}

bool CN3ShaderSystem::Init()
{
    if(!CreateBasicShaders())
        return false;
        
    if(!CreateConstantBuffer())
        return false;
        
    return true;
}

bool CN3ShaderSystem::CreateBasicShaders()
{
    const char* vsSource = R"(
        cbuffer ConstantBuffer : register(b0)
        {
            matrix World;
            matrix View;
            matrix Projection;
            float4 LightDir;
            float4 LightColor;
            float4 AmbientColor;
            float4 EyePosition;
        };
        
        struct VS_INPUT
        {
            float4 Position : POSITION;
            float3 Normal : NORMAL;
            float2 TexCoord : TEXCOORD0;
        };
        
        struct VS_OUTPUT
        {
            float4 Position : SV_POSITION;
            float3 Normal : NORMAL;
            float2 TexCoord : TEXCOORD0;
            float3 WorldPos : TEXCOORD1;
        };
        
        VS_OUTPUT main(VS_INPUT input)
        {
            VS_OUTPUT output;
            
            output.Position = mul(input.Position, World);
            output.WorldPos = output.Position.xyz;
            output.Position = mul(output.Position, View);
            output.Position = mul(output.Position, Projection);
            
            output.Normal = mul(input.Normal, (float3x3)World);
            output.TexCoord = input.TexCoord;
            
            return output;
        }
    )";
    
    const char* psSource = R"(
        Texture2D DiffuseTexture : register(t0);
        SamplerState DiffuseSampler : register(s0);
        
        cbuffer ConstantBuffer : register(b0)
        {
            matrix World;
            matrix View;
            matrix Projection;
            float4 LightDir;
            float4 LightColor;
            float4 AmbientColor;
            float4 EyePosition;
        };
        
        struct PS_INPUT
        {
            float4 Position : SV_POSITION;
            float3 Normal : NORMAL;
            float2 TexCoord : TEXCOORD0;
            float3 WorldPos : TEXCOORD1;
        };
        
        float4 main(PS_INPUT input) : SV_Target
        {
            float4 diffuseColor = DiffuseTexture.Sample(DiffuseSampler, input.TexCoord);
            float3 normal = normalize(input.Normal);
            float3 lightDir = normalize(-LightDir.xyz);
            
            float3 viewDir = normalize(EyePosition.xyz - input.WorldPos);
            float3 halfDir = normalize(lightDir + viewDir);
            
            float diff = max(dot(normal, lightDir), 0);
            float spec = pow(max(dot(normal, halfDir), 0), 32);
            
            float3 ambient = AmbientColor.rgb * diffuseColor.rgb;
            float3 diffuse = LightColor.rgb * diff * diffuseColor.rgb;
            float3 specular = LightColor.rgb * spec;
            
            float3 finalColor = ambient + diffuse + specular;
            
            return float4(finalColor, diffuseColor.a);
        }
    )";
    
    ComPtr<ID3DBlob> vsBlob;
    ComPtr<ID3DBlob> errorBlob;
    HRESULT hr = D3DCompile(vsSource, strlen(vsSource), "BasicVS", nullptr, nullptr, "main", "vs_5_0", 
                           D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION, 0, &vsBlob, &errorBlob);
                           
    if(FAILED(hr))
    {
        if(errorBlob)
        {
            CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error, 
                "Failed to compile vertex shader: " + std::string((char*)errorBlob->GetBufferPointer()));
        }
        return false;
    }
    
    hr = CN3Base::s_pd3dDevice->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, &m_pBasicVS);
    if(FAILED(hr))
    {
        CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error, "Failed to create vertex shader");
        return false;
    }
    
    D3D11_INPUT_ELEMENT_DESC layout[] =
    {
        { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 }
    };
    
    hr = CN3Eng::s_lpD3DDev->CreateInputLayout(layout, ARRAYSIZE(layout), vsBlob->GetBufferPointer(),
                                     vsBlob->GetBufferSize(), &m_pInputLayout);
    if(FAILED(hr))
    {
        CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error, "Failed to create input layout");
        return false;
    }
    
    ComPtr<ID3DBlob> psBlob;
    hr = D3DCompile(psSource, strlen(psSource), "BasicPS", nullptr, nullptr, "main", "ps_5_0",
                    D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION, 0, &psBlob, &errorBlob);
                    
    if(FAILED(hr))
    {
        if(errorBlob)
        {
            CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error,
                "Failed to compile pixel shader: " + std::string((char*)errorBlob->GetBufferPointer()));
        }
        return false;
    }
    
    hr = CN3Eng::s_lpD3DDev->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, &m_pBasicPS);
    if(FAILED(hr))
    {
        CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error, "Failed to create pixel shader");
        return false;
    }
    
    return true;
}

bool CN3ShaderSystem::CreateConstantBuffer()
{
    D3D11_BUFFER_DESC bufferDesc = {};
    bufferDesc.Usage = D3D11_USAGE_DEFAULT;
    bufferDesc.ByteWidth = sizeof(ConstantBufferData);
    bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    
    HRESULT hr = CN3Eng::s_lpD3DDev->CreateBuffer(&bufferDesc, nullptr, &m_pConstantBuffer);
    if(FAILED(hr))
    {
        CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error, "Failed to create constant buffer");
        return false;
    }
    
    return true;
}

void CN3ShaderSystem::UpdateConstantBuffer()
{
    if(m_pConstantBuffer)
    {
        CN3Eng::s_lpD3DDevContext->UpdateSubresource(m_pConstantBuffer.Get(), 0, nullptr, &m_ConstantBufferData, 0, 0);
    }
}

void CN3ShaderSystem::SetWorldMatrix(const XMMATRIX& matrix)
{
    m_ConstantBufferData.World = XMMatrixTranspose(matrix);
    UpdateConstantBuffer();
}

void CN3ShaderSystem::SetViewMatrix(const XMMATRIX& matrix)
{
    m_ConstantBufferData.View = XMMatrixTranspose(matrix);
    UpdateConstantBuffer();
}

void CN3ShaderSystem::SetProjectionMatrix(const XMMATRIX& matrix)
{
    m_ConstantBufferData.Projection = XMMatrixTranspose(matrix);
    UpdateConstantBuffer();
}

void CN3ShaderSystem::SetLightDirection(const XMFLOAT4& direction)
{
    m_ConstantBufferData.LightDir = direction;
    UpdateConstantBuffer();
}

void CN3ShaderSystem::SetLightColor(const XMFLOAT4& color)
{
    m_ConstantBufferData.LightColor = color;
    UpdateConstantBuffer();
}

void CN3ShaderSystem::SetAmbientColor(const XMFLOAT4& color)
{
    m_ConstantBufferData.AmbientColor = color;
    UpdateConstantBuffer();
}

void CN3ShaderSystem::SetEyePosition(const XMFLOAT4& position)
{
    m_ConstantBufferData.EyePosition = position;
    UpdateConstantBuffer();
}

bool CN3ShaderSystem::CreateVertexShader(const std::string& name, const void* shaderBytecode, size_t bytecodeLength)
{
    ComPtr<ID3D11VertexShader> shader;
    HRESULT hr = CN3Eng::s_lpD3DDev->CreateVertexShader(shaderBytecode, bytecodeLength, nullptr, &shader);
    if(FAILED(hr))
    {
        CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error, "Failed to create vertex shader: " + name);
        return false;
    }
    
    m_VertexShaders[name] = shader;
    return true;
}

bool CN3ShaderSystem::CreatePixelShader(const std::string& name, const void* shaderBytecode, size_t bytecodeLength)
{
    ComPtr<ID3D11PixelShader> shader;
    HRESULT hr = CN3Eng::s_lpD3DDev->CreatePixelShader(shaderBytecode, bytecodeLength, nullptr, &shader);
    if(FAILED(hr))
    {
        CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error, "Failed to create pixel shader: " + name);
        return false;
    }
    
    m_PixelShaders[name] = shader;
    return true;
}

bool CN3ShaderSystem::CreateInputLayout(const std::string& name, const D3D11_INPUT_ELEMENT_DESC* elements, 
                                      UINT numElements, const void* shaderBytecode, size_t bytecodeLength)
{
    ComPtr<ID3D11InputLayout> layout;
    HRESULT hr = CN3Eng::s_lpD3DDev->CreateInputLayout(elements, numElements, shaderBytecode, bytecodeLength, &layout);
    if(FAILED(hr))
    {
        CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error, "Failed to create input layout: " + name);
        return false;
    }
    
    m_InputLayouts[name] = layout;
    return true;
}

void CN3ShaderSystem::SetVertexShader(const std::string& name)
{
    auto it = m_VertexShaders.find(name);
    if(it != m_VertexShaders.end())
    {
        CN3Eng::s_lpD3DDevContext->VSSetShader(it->second.Get(), nullptr, 0);
    }
}

void CN3ShaderSystem::SetPixelShader(const std::string& name)
{
    auto it = m_PixelShaders.find(name);
    if(it != m_PixelShaders.end())
    {
        CN3Eng::s_lpD3DDevContext->PSSetShader(it->second.Get(), nullptr, 0);
    }
}

void CN3ShaderSystem::SetInputLayout(const std::string& name)
{
    auto it = m_InputLayouts.find(name);
    if(it != m_InputLayouts.end())
    {
        CN3Eng::s_lpD3DDevContext->IASetInputLayout(it->second.Get());
    }
}

bool CN3ShaderSystem::CompileShaderFromFile(const std::string& filePath, const std::string& entryPoint,
                                          const std::string& target, ID3DBlob** ppBlobOut)
{
    UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef _DEBUG
    flags |= D3DCOMPILE_DEBUG;
#endif

    ComPtr<ID3DBlob> errorBlob;
    HRESULT hr = D3DCompileFromFile(
        std::wstring(filePath.begin(), filePath.end()).c_str(),
        nullptr,
        D3D_COMPILE_STANDARD_FILE_INCLUDE,
        entryPoint.c_str(),
        target.c_str(),
        flags,
        0,
        ppBlobOut,
        &errorBlob
    );

    if (FAILED(hr))
    {
        if (errorBlob)
        {
            std::string errorMsg = static_cast<const char*>(errorBlob->GetBufferPointer());
            CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error, 
                "Shader compilation failed: " + errorMsg);
        }
        return false;
    }

    return true;
}

bool CN3ShaderSystem::CreateShaderFromFile(const std::string& name, const ShaderDesc& desc)
{
    ShaderProgram program;
    ComPtr<ID3DBlob> shaderBlob;

    if (!desc.SourceFile.empty() && desc.Target.find("vs_") != std::string::npos)
    {
        if (!CompileShaderFromFile(desc.SourceFile, desc.EntryPoint, desc.Target, &shaderBlob))
            return false;

        HRESULT hr = CN3Eng::s_lpD3DDev->CreateVertexShader(
            shaderBlob->GetBufferPointer(),
            shaderBlob->GetBufferSize(),
            nullptr,
            &program.VertexShader
        );

        if (FAILED(hr))
        {
            CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error, 
                "Failed to create vertex shader");
            return false;
        }

        CacheShaderBinary(name, shaderBlob->GetBufferPointer(), shaderBlob->GetBufferSize());
    }

    if (!desc.SourceFile.empty() && desc.Target.find("ps_") != std::string::npos)
    {
        if (!CompileShaderFromFile(desc.SourceFile, desc.EntryPoint, desc.Target, &shaderBlob))
            return false;

        HRESULT hr = CN3Eng::s_lpD3DDev->CreatePixelShader(
            shaderBlob->GetBufferPointer(),
            shaderBlob->GetBufferSize(),
            nullptr,
            &program.PixelShader
        );

        if (FAILED(hr))
        {
            CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error, 
                "Failed to create pixel shader");
            return false;
        }
    }

    m_ShaderPrograms[name] = program;
    ReflectShaderResources(name);
    
    return true;
}

bool CN3ShaderSystem::CreateComputeShader(const std::string& name, const std::string& sourcePath)
{
    ShaderProgram program;
    ComPtr<ID3DBlob> shaderBlob;

    if (!CompileShaderFromFile(sourcePath, "CSMain", "cs_5_0", &shaderBlob))
        return false;

    HRESULT hr = CN3Eng::s_lpD3DDev->CreateComputeShader(
        shaderBlob->GetBufferPointer(),
        shaderBlob->GetBufferSize(),
        nullptr,
        &program.ComputeShader
    );

    if (FAILED(hr))
    {
        CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error, 
            "Failed to create compute shader");
        return false;
    }

    m_ShaderPrograms[name] = program;
    ReflectShaderResources(name);
    
    return true;
}

void CN3ShaderSystem::BindShaderProgram(const std::string& name)
{
    auto it = m_ShaderPrograms.find(name);
    if (it == m_ShaderPrograms.end())
    {
        CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Warning, 
            "Shader program not found: " + name);
        return;
    }

    auto& program = it->second;

    if (program.VertexShader)
        CN3Eng::s_lpD3DDevContext->VSSetShader(program.VertexShader.Get(), nullptr, 0);
    if (program.PixelShader)
        CN3Eng::s_lpD3DDevContext->PSSetShader(program.PixelShader.Get(), nullptr, 0);
    if (program.GeometryShader)
        CN3Eng::s_lpD3DDevContext->GSSetShader(program.GeometryShader.Get(), nullptr, 0);
    if (program.HullShader)
        CN3Eng::s_lpD3DDevContext->HSSetShader(program.HullShader.Get(), nullptr, 0);
    if (program.DomainShader)
        CN3Eng::s_lpD3DDevContext->DSSetShader(program.DomainShader.Get(), nullptr, 0);
    if (program.ComputeShader)
        CN3Eng::s_lpD3DDevContext->CSSetShader(program.ComputeShader.Get(), nullptr, 0);
    if (program.InputLayout)
        CN3Eng::s_lpD3DDevContext->IASetInputLayout(program.InputLayout.Get());
}

bool CN3ShaderSystem::CreateConstantBuffer(const std::string& name, const ConstantBufferDesc& desc)
{
    D3D11_BUFFER_DESC bufferDesc = {};
    bufferDesc.ByteWidth = desc.Size;
    bufferDesc.Usage = desc.Usage;
    bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    bufferDesc.CPUAccessFlags = desc.CPUAccessFlags;

    ComPtr<ID3D11Buffer> buffer;
    HRESULT hr = CN3Eng::s_lpD3DDev->CreateBuffer(&bufferDesc, nullptr, &buffer);
    
    if (FAILED(hr))
    {
        CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error, 
            "Failed to create constant buffer: " + name);
        return false;
    }

    m_ConstantBuffers[name] = buffer;
    return true;
}

bool CN3ShaderSystem::UpdateConstantBuffer(const std::string& name, const void* data)
{
    auto it = m_ConstantBuffers.find(name);
    if (it == m_ConstantBuffers.end())
        return false;

    D3D11_MAPPED_SUBRESOURCE mappedResource;
    
    HRESULT hr = CN3Eng::s_lpD3DDevContext->Map(it->second.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (FAILED(hr))
        return false;

    memcpy(mappedResource.pData, data, sizeof(data));
    CN3Eng::s_lpD3DDevContext->Unmap(it->second.Get(), 0);
    
    return true;
}

void CN3ShaderSystem::BindConstantBuffer(const std::string& name, uint32_t slot, bool vsStage, bool psStage)
{
    auto it = m_ConstantBuffers.find(name);
    if (it == m_ConstantBuffers.end())
        return;

    ID3D11Buffer* buffer = it->second.Get();

    if (vsStage)
        CN3Eng::s_lpD3DDevContext->VSSetConstantBuffers(slot, 1, &buffer);
    if (psStage)
        CN3Eng::s_lpD3DDevContext->PSSetConstantBuffers(slot, 1, &buffer);
}

void CN3ShaderSystem::ReflectShaderResources(const std::string& name)
{
}

void CN3ShaderSystem::CacheShaderBinary(const std::string& name, const void* shaderBytecode, size_t bytecodeLength)
{
}
