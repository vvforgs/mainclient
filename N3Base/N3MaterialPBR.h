#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <string>
#include <memory>

using namespace DirectX;
using Microsoft::WRL::ComPtr;

struct PBRParameters
{
    XMFLOAT4 BaseColor;
    float Metallic;
    float Roughness;
    float AmbientOcclusion;
    float EmissiveIntensity;
    XMFLOAT3 EmissiveColor;
    float Padding;
};

struct PBRTextures
{
    ComPtr<ID3D11ShaderResourceView> BaseColorMap;
    ComPtr<ID3D11ShaderResourceView> MetallicRoughnessMap;
    ComPtr<ID3D11ShaderResourceView> NormalMap;
    ComPtr<ID3D11ShaderResourceView> OcclusionMap;
    ComPtr<ID3D11ShaderResourceView> EmissiveMap;
    ComPtr<ID3D11ShaderResourceView> EnvironmentMap;
    ComPtr<ID3D11ShaderResourceView> IrradianceMap;
    ComPtr<ID3D11ShaderResourceView> PrefilterMap;
    ComPtr<ID3D11ShaderResourceView> BRDFLutMap;
};

class CN3MaterialPBR : public CN3Base
{
public:
    CN3MaterialPBR();
    virtual ~CN3MaterialPBR();
    
    void Release();
    bool Create();
    
    void SetBaseColor(const XMFLOAT4& color) { m_Parameters.BaseColor = color; }
    void SetMetallic(float metallic) { m_Parameters.Metallic = metallic; }
    void SetRoughness(float roughness) { m_Parameters.Roughness = roughness; }
    void SetAmbientOcclusion(float ao) { m_Parameters.AmbientOcclusion = ao; }
    void SetEmissiveColor(const XMFLOAT3& color) { m_Parameters.EmissiveColor = color; }
    void SetEmissiveIntensity(float intensity) { m_Parameters.EmissiveIntensity = intensity; }
    
    const PBRParameters& GetParameters() const { return m_Parameters; }
    
    bool SetBaseColorMap(const std::string& filename);
    bool SetMetallicRoughnessMap(const std::string& filename);
    bool SetNormalMap(const std::string& filename);
    bool SetOcclusionMap(const std::string& filename);
    bool SetEmissiveMap(const std::string& filename);
    bool SetEnvironmentMap(const std::string& filename);
    
    bool SetupIBL(const std::string& envMap);
    void UpdateIBL();
    
    void Apply();
    
    bool LoadFromFile(const std::string& filename);
    bool SaveToFile(const std::string& filename) const;
    
    void SetPresetMetal();
    void SetPresetPlastic();
    void SetPresetWood();
    void SetPresetFabric();
    void SetPresetGlass();
    
protected:
    bool CreateConstantBuffer();
    bool GenerateIBLMaps();
    bool ComputeIrradianceMap();
    bool ComputePrefilterMap();
    bool ComputeBRDFLut();
    
protected:
    PBRParameters m_Parameters;
    PBRTextures m_Textures;
    
    ComPtr<ID3D11Buffer> m_ConstantBuffer;
    
    int m_IrradianceSize;
    int m_PrefilterSize;
    int m_BRDFLutSize;
    
    bool m_HasNormalMap;
    bool m_HasMetallicRoughnessMap;
    bool m_HasOcclusionMap;
    bool m_HasEmissiveMap;
    bool m_HasIBL;
};
