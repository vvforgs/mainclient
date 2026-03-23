#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <wrl/client.h>
#include <unordered_map>
#include <string>

using Microsoft::WRL::ComPtr;

class CN3RenderStateMgr
{
public:
    struct RenderStateData
    {
        ComPtr<ID3D11RasterizerState> RasterizerState;
        ComPtr<ID3D11BlendState> BlendState;
        ComPtr<ID3D11DepthStencilState> DepthStencilState;
    };

    static std::unordered_map<std::string, RenderStateData> s_RenderStates;

    CN3RenderStateMgr();
    ~CN3RenderStateMgr();

    static HRESULT CreateRasterizerState(
        const std::string& stateName,
        D3D11_FILL_MODE fillMode = D3D11_FILL_SOLID,
        D3D11_CULL_MODE cullMode = D3D11_CULL_BACK,
        bool frontCounterClockwise = false,
        bool depthClipEnable = true,
        bool scissorEnable = false,
        bool multisampleEnable = false,
        bool antialiasedLineEnable = false);

    static HRESULT CreateBlendState(
        const std::string& stateName,
        bool alphaBlendEnable = false,
        D3D11_BLEND srcBlend = D3D11_BLEND_ONE,
        D3D11_BLEND destBlend = D3D11_BLEND_ZERO,
        D3D11_BLEND_OP blendOp = D3D11_BLEND_OP_ADD,
        D3D11_BLEND srcBlendAlpha = D3D11_BLEND_ONE,
        D3D11_BLEND destBlendAlpha = D3D11_BLEND_ZERO,
        D3D11_BLEND_OP blendOpAlpha = D3D11_BLEND_OP_ADD,
        UINT8 renderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL);

    static HRESULT CreateDepthStencilState(
        const std::string& stateName,
        bool depthEnable = true,
        bool depthWriteEnable = true,
        D3D11_COMPARISON_FUNC depthFunc = D3D11_COMPARISON_LESS,
        bool stencilEnable = false,
        UINT8 stencilReadMask = 0xFF,
        UINT8 stencilWriteMask = 0xFF,
        D3D11_DEPTH_STENCILOP_DESC frontFace = { D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP, D3D11_COMPARISON_ALWAYS },
        D3D11_DEPTH_STENCILOP_DESC backFace = { D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP, D3D11_STENCIL_OP_KEEP, D3D11_COMPARISON_ALWAYS });

    static HRESULT CreateDefaultStates();
    static HRESULT CreateAlphaBlendState();
    static HRESULT CreateAdditiveBlendState();
    static HRESULT CreateNoCullState();
    static HRESULT CreateWireframeState();
    static HRESULT CreateDepthWriteDisabledState();

    static void ReleaseState(const std::string& stateName);
    static void ReleaseAllStates();

    static RenderStateData* GetState(const std::string& stateName);

    static void SetRasterizerState(const std::string& stateName);
    static void SetBlendState(const std::string& stateName, const float blendFactor[4] = nullptr, UINT sampleMask = 0xFFFFFFFF);
    static void SetDepthStencilState(const std::string& stateName, UINT stencilRef = 0);

    static void SetWorldMatrix(const XMFLOAT4X4& mtx);
    static void SetViewMatrix(const XMFLOAT4X4& mtx);
    static void SetProjectionMatrix(const XMFLOAT4X4& mtx);
    static void GetTransform(int type, XMFLOAT4X4* pMtx);
    static void SetTransform(int type, const XMFLOAT4X4& mtx);

    static void SetFogEnabled(bool enabled);
    static void SetFogColor(uint32_t color);
    static void SetFogStart(float start);
    static void SetFogEnd(float end);
    static void SetFogDensity(float density);
    
    static void SetFillMode(D3D11_FILL_MODE fillMode);
    static void SetTexture(int slot, ID3D11ShaderResourceView* pSRV);

    static D3D11_CULL_MODE GetCullMode();
    static void SetCullMode(D3D11_CULL_MODE mode);
    
    static bool GetLighting();
    static void SetLighting(bool enabled);
    
    static bool GetAlphaBlendEnable();
    static void SetAlphaBlendEnable(bool enabled);
    
    static bool GetFogEnable();
    static void SetFogEnable(bool enabled);
    
    static void SetMaterial(const __Material& mtl);
    
    static void SetRenderInfo(const __Material& mtl);
    
    static void DrawIndexedPrimitiveUP(
        D3D11_PRIMITIVE_TOPOLOGY topology,
        UINT vertexStart,
        UINT vertexCount,
        UINT indexCount,
        const void* pIndexData,
        DXGI_FORMAT indexFormat,
        const void* pVertexData,
        UINT vertexStride);
    
    static void DrawPrimitiveUP(
        D3D11_PRIMITIVE_TOPOLOGY topology,
        UINT primitiveCount,
        const void* pVertexData,
        UINT vertexStride);
};
