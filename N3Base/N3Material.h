#pragma once
#include "N3Base.h"
#include <DirectXMath.h>

using namespace DirectX;

class CN3Material : public CN3Base
{
public:
    enum class MaterialType
    {
        Standard,
        PBR
    };

    struct MaterialData
    {
        XMFLOAT4 Diffuse;
        XMFLOAT4 Ambient;
        XMFLOAT4 Specular;
        XMFLOAT4 Emissive;
        float SpecularPower;
        float Metallic;
        float Roughness;
        float Padding;
    };

protected:
    MaterialType m_Type;
    MaterialData m_Data;
    ComPtr<ID3D11Buffer> m_pMaterialBuffer;
    
    bool CreateMaterialBuffer();
    void UpdateMaterialBuffer();

public:
    bool Init(MaterialType type = MaterialType::Standard);
    virtual void Release();
    
    void SetDiffuse(const XMFLOAT4& color);
    void SetAmbient(const XMFLOAT4& color);
    void SetSpecular(const XMFLOAT4& color);
    void SetEmissive(const XMFLOAT4& color);
    void SetSpecularPower(float power);
    void SetMetallic(float metallic);
    void SetRoughness(float roughness);
    
    const XMFLOAT4& GetDiffuse() const { return m_Data.Diffuse; }
    const XMFLOAT4& GetAmbient() const { return m_Data.Ambient; }
    const XMFLOAT4& GetSpecular() const { return m_Data.Specular; }
    const XMFLOAT4& GetEmissive() const { return m_Data.Emissive; }
    float GetSpecularPower() const { return m_Data.SpecularPower; }
    float GetMetallic() const { return m_Data.metallic; }
    float GetRoughness() const { return m_Data.Roughness; }
            MaterialType GetType() const { return m_Type; }
            ID3D11Buffer* GetMaterialBuffer() const { return m_pMaterialBuffer.Get(); }
            MaterialData& GetData() { return m_Data; }
};
