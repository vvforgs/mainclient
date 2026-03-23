#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <wrl/client.h>
#include <unordered_map>
#include <string>
#include <vector>

using Microsoft::WRL::ComPtr;

struct PipelineStateHash
{
    D3D11_FILL_MODE FillMode;
    D3D11_CULL_MODE CullMode;
    BOOL FrontCounterClockwise;
    INT DepthBias;
    FLOAT DepthBiasClamp;
    FLOAT SlopeScaledDepthBias;
    BOOL DepthClipEnable;
    BOOL ScissorEnable;
    BOOL MultisampleEnable;
    BOOL AntialiasedLineEnable;
    
    BOOL BlendEnable;
    D3D11_BLEND SrcBlend;
    D3D11_BLEND DestBlend;
    D3D11_BLEND_OP BlendOp;
    D3D11_BLEND SrcBlendAlpha;
    D3D11_BLEND DestBlendAlpha;
    D3D11_BLEND_OP BlendOpAlpha;
    UINT8 RenderTargetWriteMask;
    BOOL AlphaToCoverageEnable;
    BOOL IndependentBlendEnable;
    
    BOOL DepthEnable;
    D3D11_DEPTH_WRITE_MASK DepthWriteMask;
    D3D11_COMPARISON_FUNC DepthFunc;
    BOOL StencilEnable;
    UINT8 StencilReadMask;
    UINT8 StencilWriteMask;
    D3D11_DEPTH_STENCILOP_DESC FrontFace;
    D3D11_DEPTH_STENCILOP_DESC BackFace;
    
    bool operator==(const PipelineStateHash& other) const;
};

namespace std
{
    template<>
    struct hash<PipelineStateHash>
    {
        size_t operator()(const PipelineStateHash& k) const;
    };
}

class CN3PipelineState : public CN3Base
{
public:
    CN3PipelineState();
    virtual ~CN3PipelineState();
    
    void Release();
    bool Create();
    
    ID3D11RasterizerState* GetRasterizerState(const D3D11_RASTERIZER_DESC& desc);
    ID3D11BlendState* GetBlendState(const D3D11_BLEND_DESC& desc);
    ID3D11DepthStencilState* GetDepthStencilState(const D3D11_DEPTH_STENCIL_DESC& desc);
    
    void SetDefaultStates();
    void SetWireframeState();
    void SetAlphaBlendState();
    void SetAdditiveBlendState();
    void SetDepthWriteState(bool enable);
    void SetDepthTestState(bool enable);
    
    void TrackStateChange(const std::string& name);
    void ResetStateTracking();
    
    int GetCacheHitCount() const { return m_CacheHits; }
    int GetCacheMissCount() const { return m_CacheMisses; }
    float GetCacheHitRate() const;
    
protected:
    std::unordered_map<PipelineStateHash, ComPtr<ID3D11RasterizerState>> m_RasterizerStates;
    std::unordered_map<PipelineStateHash, ComPtr<ID3D11BlendState>> m_BlendStates;
    std::unordered_map<PipelineStateHash, ComPtr<ID3D11DepthStencilState>> m_DepthStencilStates;
    
    ComPtr<ID3D11RasterizerState> m_CurrentRasterizerState;
    ComPtr<ID3D11BlendState> m_CurrentBlendState;
    ComPtr<ID3D11DepthStencilState> m_CurrentDepthStencilState;
    
    struct StateChange
    {
        std::string Name;
        float Time;
        int CacheHits;
        int CacheMisses;
    };
    std::vector<StateChange> m_StateChanges;
    
    int m_CacheHits;
    int m_CacheMisses;
    float m_StartTime;
};
