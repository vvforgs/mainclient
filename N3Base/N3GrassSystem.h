#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <vector>

using namespace DirectX;
using Microsoft::WRL::ComPtr;

class CN3Texture;

struct GrassInstance
{
    XMFLOAT4 Position;
    XMFLOAT4 Color;
    XMFLOAT4 Scale;
    XMFLOAT4 Animation;
};

struct GrassPatch
{
    XMFLOAT4 Center;
    XMFLOAT4 Density;
};

class CN3GrassSystem : public CN3Base
{
public:
    CN3GrassSystem();
    virtual ~CN3GrassSystem();
    
    void Release();
    bool Create(int maxInstances = 1000000);
    void UpdateGrass(const XMFLOAT3& cameraPos, float deltaTime);
    void Render();
    
    bool SetGrassTexture(const std::string& filename);
    bool SetNoiseTexture(const std::string& filename);
    bool SetDistributionMap(const std::string& filename);
    
    void SetWindParameters(const XMFLOAT3& direction, float strength);
    void SetGrassParameters(float minHeight, float maxHeight, float minWidth, float maxWidth);
    void SetDensityParameters(float minDensity, float maxDensity, float variation);
    void SetLODParameters(float minDistance, float maxDistance, float minScale, float maxScale);
    
protected:
    bool CreateBuffers();
    bool CreateShaders();
    void UpdateConstantBuffers();
    
protected:
    ComPtr<ID3D11Buffer> m_VertexBuffer;
    ComPtr<ID3D11Buffer> m_IndexBuffer;
    ComPtr<ID3D11Buffer> m_InstanceBuffer;
    ComPtr<ID3D11Buffer> m_PatchBuffer;
    
    ComPtr<ID3D11ComputeShader> m_ComputeShader;
    ComPtr<ID3D11VertexShader> m_VertexShader;
    ComPtr<ID3D11PixelShader> m_PixelShader;
    ComPtr<ID3D11InputLayout> m_InputLayout;
    
    ComPtr<ID3D11Buffer> m_cbGrassParams;
    ComPtr<ID3D11Buffer> m_cbMaterial;
    
    CN3Texture* m_pGrassTexture;
    CN3Texture* m_pNoiseTexture;
    CN3Texture* m_pDistributionMap;
    
    XMFLOAT4 m_WindDirection;
    XMFLOAT4 m_GrassParams;
    XMFLOAT4 m_DensityParams;
    XMFLOAT4 m_LODParams;
    XMFLOAT4 m_TimeParams;
    
    int m_MaxInstances;
    int m_ActiveInstances;
    std::vector<GrassPatch> m_Patches;
    
    int m_VisibleInstances;
    float m_UpdateTime;
    float m_RenderTime;
};
