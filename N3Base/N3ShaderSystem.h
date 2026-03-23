#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <DirectXMath.h>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>

using namespace DirectX;

class CN3ShaderSystem : public CN3Base
{
public:
    struct ConstantBufferData
    {
        XMMATRIX World;
        XMMATRIX View;
        XMMATRIX Projection;
        XMFLOAT4 LightDir;
        XMFLOAT4 LightColor;
        XMFLOAT4 AmbientColor;
        XMFLOAT4 EyePosition;
    };

    struct ShaderDesc
    {
        std::string SourceFile;
        std::string EntryPoint;
        std::string Target;
    };

    struct ShaderProgram
    {
        ComPtr<ID3D11VertexShader> VertexShader;
        ComPtr<ID3D11PixelShader> PixelShader;
        ComPtr<ID3D11GeometryShader> GeometryShader;
        ComPtr<ID3D11HullShader> HullShader;
        ComPtr<ID3D11DomainShader> DomainShader;
        ComPtr<ID3D11ComputeShader> ComputeShader;
        ComPtr<ID3D11InputLayout> InputLayout;
    };

    struct ConstantBufferDesc
    {
        uint32_t Size;
        D3D11_USAGE Usage;
        uint32_t CPUAccessFlags;
    };

protected:
    ComPtr<ID3D11VertexShader> m_pBasicVS;
    ComPtr<ID3D11PixelShader> m_pBasicPS;
    ComPtr<ID3D11InputLayout> m_pInputLayout;
    ComPtr<ID3D11Buffer> m_pConstantBuffer;
    
    ConstantBufferData m_ConstantBufferData;
    
    std::map<std::string, ComPtr<ID3D11VertexShader>> m_VertexShaders;
    std::map<std::string, ComPtr<ID3D11PixelShader>> m_PixelShaders;
    std::map<std::string, ComPtr<ID3D11InputLayout>> m_InputLayouts;
    
    std::unordered_map<std::string, ShaderProgram> m_ShaderPrograms;
    std::unordered_map<std::string, ComPtr<ID3D11Buffer>> m_ConstantBuffers;
    
    static CN3ShaderSystem* s_pInstance;

    bool CreateBasicShaders();
    bool CreateConstantBuffer();
    void UpdateConstantBuffer();
    void ReflectShaderResources(const std::string& name);
    void CacheShaderBinary(const std::string& name, const void* shaderBytecode, size_t bytecodeLength);

public:
    static CN3ShaderSystem* GetInstance();
    
    CN3ShaderSystem();
    virtual ~CN3ShaderSystem();
    
    bool Init();
    virtual void Release() override;
    
    void SetWorldMatrix(const XMMATRIX& matrix);
    void SetViewMatrix(const XMMATRIX& matrix);
    void SetProjectionMatrix(const XMMATRIX& matrix);
    void SetLightDirection(const XMFLOAT4& direction);
    void SetLightColor(const XMFLOAT4& color);
    void SetAmbientColor(const XMFLOAT4& color);
    void SetEyePosition(const XMFLOAT4& position);
    
    bool CreateVertexShader(const std::string& name, const void* shaderBytecode, size_t bytecodeLength);
    bool CreatePixelShader(const std::string& name, const void* shaderBytecode, size_t bytecodeLength);
    bool CreateInputLayout(const std::string& name, const D3D11_INPUT_ELEMENT_DESC* elements, UINT numElements, const void* shaderBytecode, size_t bytecodeLength);
    
    void SetVertexShader(const std::string& name);
    void SetPixelShader(const std::string& name);
    void SetInputLayout(const std::string& name);
    
    bool CompileShaderFromFile(const std::string& filePath, const std::string& entryPoint,
                              const std::string& target, ID3DBlob** ppBlobOut);
    
    bool CreateShaderFromFile(const std::string& name, const ShaderDesc& desc);
    bool CreateComputeShader(const std::string& name, const std::string& sourcePath);
    
    void BindShaderProgram(const std::string& name);
    
    bool CreateConstantBuffer(const std::string& name, const ConstantBufferDesc& desc);
    bool UpdateConstantBuffer(const std::string& name, const void* data);
    void BindConstantBuffer(const std::string& name, uint32_t slot, bool vsStage = true, bool psStage = true);
    
    ID3D11VertexShader* GetBasicVS() const { return m_pBasicVS.Get(); }
    ID3D11PixelShader* GetBasicPS() const { return m_pBasicPS.Get(); }
    ID3D11InputLayout* GetBasicInputLayout() const { return m_pInputLayout.Get(); }
    ID3D11Buffer* GetMainConstantBuffer() const { return m_pConstantBuffer.Get(); }
};
