#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <vector>
#include <memory>

using namespace DirectX;
using Microsoft::WRL::ComPtr;

enum class LightType
{
    Directional,
    Point,
    Spot,
    Area
};

struct ShadowParameters
{
    int Resolution;
    int NumCascades;
    float SplitLambda;
    float CascadeBlendArea;
    float DepthBias;
    float NormalBias;
    bool StabilizeCascades;
    bool VisualizeCascades;
};

struct Light
{
    LightType Type;
    XMFLOAT3 Position;
    XMFLOAT3 Direction;
    XMFLOAT3 Color;
    float Intensity;
    float Range;
    float SpotAngle;
    float SpotBlend;
    XMFLOAT2 AreaSize;
    bool CastShadows;
    int ShadowMapIndex;
    XMFLOAT4X4 ViewProjection;
    std::vector<XMFLOAT4X4> CascadeViewProjection;
};

class CN3LightManager : public CN3Base
{
public:
    CN3LightManager();
    virtual ~CN3LightManager();
    
    void Release();
    bool Create();
    void Update();
    
    int AddLight(const Light& light);
    void RemoveLight(int index);
    void UpdateLight(int index, const Light& light);
    const Light& GetLight(int index) const;
    
    void SetupShadowMaps(const ShadowParameters& params);
    void UpdateShadowMaps();
    void RenderShadowMaps();
    
    void SetupLightGrid(int width, int height, int tileSize);
    void UpdateLightGrid();
    
    void BindLightBuffer();
    void BindShadowMaps();
    
    void RenderDebugVisualization();
    void SetDebugFlags(uint32_t flags);
    
protected:
    bool CreateBuffers();
    bool CreateShadowMaps();
    void UpdateCascadeSplits();
    void UpdateLightBuffers();
    void CullLights();
    
    XMFLOAT4X4 CalculateCropMatrix(const XMFLOAT4X4& viewProj, float nearPlane, float farPlane);
    void StabilizeCascadeMatrix(XMFLOAT4X4& matrix, float worldUnitsPerTexel);
    
protected:
    std::vector<Light> m_Lights;
    std::vector<XMFLOAT4X4> m_ShadowTransforms;
    
    struct ShadowMap
    {
        ComPtr<ID3D11Texture2D> Texture;
        ComPtr<ID3D11ShaderResourceView> SRV;
        ComPtr<ID3D11DepthStencilView> DSV;
        D3D11_VIEWPORT Viewport;
    };
    
    std::vector<ShadowMap> m_ShadowMaps;
    ShadowParameters m_ShadowParams;
    std::vector<float> m_CascadeSplits;
    
    struct LightGrid
    {
        ComPtr<ID3D11Buffer> IndexBuffer;
        ComPtr<ID3D11UnorderedAccessView> UAV;
        ComPtr<ID3D11ShaderResourceView> SRV;
        int Width;
        int Height;
        int TileSize;
    };
    
    LightGrid m_LightGrid;
    
    struct LightBufferData
    {
        struct LightData
        {
            XMFLOAT4 PositionAndType;
            XMFLOAT4 DirectionAndRange;
            XMFLOAT4 ColorAndIntensity;
            XMFLOAT4 SpotAngles;
            XMFLOAT4 ShadowData;
            XMFLOAT4X4 ShadowMatrix;
        };
        
        LightData Lights[64];
        XMFLOAT4 CascadeSplits;
        XMFLOAT4 ShadowMapSize;
        uint32_t LightCount;
        uint32_t ShadowedLightCount;
        XMFLOAT2 Padding;
    };
    
    ComPtr<ID3D11Buffer> m_LightBuffer;
    ComPtr<ID3D11Buffer> m_ShadowBuffer;
    
    uint32_t m_DebugFlags;
    ComPtr<ID3D11Buffer> m_DebugBuffer;
};
