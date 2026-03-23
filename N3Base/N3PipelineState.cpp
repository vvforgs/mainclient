#include "StdAfxBase.h"
#include "N3PipelineState.h"

bool PipelineStateHash::operator==(const PipelineStateHash& other) const
{
    if (FillMode != other.FillMode ||
        CullMode != other.CullMode ||
        FrontCounterClockwise != other.FrontCounterClockwise ||
        DepthBias != other.DepthBias ||
        DepthBiasClamp != other.DepthBiasClamp ||
        SlopeScaledDepthBias != other.SlopeScaledDepthBias ||
        DepthClipEnable != other.DepthClipEnable ||
        ScissorEnable != other.ScissorEnable ||
        MultisampleEnable != other.MultisampleEnable ||
        AntialiasedLineEnable != other.AntialiasedLineEnable)
        return false;
        
    if (BlendEnable != other.BlendEnable ||
        SrcBlend != other.SrcBlend ||
        DestBlend != other.DestBlend ||
        BlendOp != other.BlendOp ||
        SrcBlendAlpha != other.SrcBlendAlpha ||
        DestBlendAlpha != other.DestBlendAlpha ||
        BlendOpAlpha != other.BlendOpAlpha ||
        RenderTargetWriteMask != other.RenderTargetWriteMask ||
        AlphaToCoverageEnable != other.AlphaToCoverageEnable ||
        IndependentBlendEnable != other.IndependentBlendEnable)
        return false;
        
    if (DepthEnable != other.DepthEnable ||
        DepthWriteMask != other.DepthWriteMask ||
        DepthFunc != other.DepthFunc ||
        StencilEnable != other.StencilEnable ||
        StencilReadMask != other.StencilReadMask ||
        StencilWriteMask != other.StencilWriteMask)
        return false;
        
    if (memcmp(&FrontFace, &other.FrontFace, sizeof(D3D11_DEPTH_STENCILOP_DESC)) != 0 ||
        memcmp(&BackFace, &other.BackFace, sizeof(D3D11_DEPTH_STENCILOP_DESC)) != 0)
        return false;
        
    return true;
}

size_t std::hash<PipelineStateHash>::operator()(const PipelineStateHash& k) const
{
    size_t hash = 0;
    
    hash ^= k.FillMode;
    hash ^= k.CullMode << 1;
    hash ^= k.FrontCounterClockwise << 2;
    hash ^= k.DepthBias << 3;
    hash ^= *reinterpret_cast<const size_t*>(&k.DepthBiasClamp) << 4;
    hash ^= *reinterpret_cast<const size_t*>(&k.SlopeScaledDepthBias) << 5;
    hash ^= k.DepthClipEnable << 6;
    hash ^= k.ScissorEnable << 7;
    hash ^= k.MultisampleEnable << 8;
    hash ^= k.AntialiasedLineEnable << 9;
    
    hash ^= k.BlendEnable << 10;
    hash ^= k.SrcBlend << 11;
    hash ^= k.DestBlend << 12;
    hash ^= k.BlendOp << 13;
    hash ^= k.SrcBlendAlpha << 14;
    hash ^= k.DestBlendAlpha << 15;
    hash ^= k.BlendOpAlpha << 16;
    hash ^= k.RenderTargetWriteMask << 17;
    hash ^= k.AlphaToCoverageEnable << 18;
    hash ^= k.IndependentBlendEnable << 19;
    
    hash ^= k.DepthEnable << 20;
    hash ^= k.DepthWriteMask << 21;
    hash ^= k.DepthFunc << 22;
    hash ^= k.StencilEnable << 23;
    hash ^= k.StencilReadMask << 24;
    hash ^= k.StencilWriteMask << 25;
    
    hash ^= std::hash<D3D11_DEPTH_STENCILOP_DESC>{}(k.FrontFace) << 26;
    hash ^= std::hash<D3D11_DEPTH_STENCILOP_DESC>{}(k.BackFace) << 27;
    
    return hash;
}

CN3PipelineState::CN3PipelineState()
{
    m_CacheHits = 0;
    m_CacheMisses = 0;
    m_StartTime = CN3Base::TimeGet();
}

CN3PipelineState::~CN3PipelineState()
{
    Release();
}

void CN3PipelineState::Release()
{
    m_RasterizerStates.clear();
    m_BlendStates.clear();
    m_DepthStencilStates.clear();
    
    m_CurrentRasterizerState = nullptr;
    m_CurrentBlendState = nullptr;
    m_CurrentDepthStencilState = nullptr;
    
    m_StateChanges.clear();
    
    m_CacheHits = 0;
    m_CacheMisses = 0;
    
    CN3Base::Release();
}

bool CN3PipelineState::Create()
{
    SetDefaultStates();
    return true;
}

ID3D11RasterizerState* CN3PipelineState::GetRasterizerState(const D3D11_RASTERIZER_DESC& desc)
{
    PipelineStateHash hash = {};
    hash.FillMode = desc.FillMode;
    hash.CullMode = desc.CullMode;
    hash.FrontCounterClockwise = desc.FrontCounterClockwise;
    hash.DepthBias = desc.DepthBias;
    hash.DepthBiasClamp = desc.DepthBiasClamp;
    hash.SlopeScaledDepthBias = desc.SlopeScaledDepthBias;
    hash.DepthClipEnable = desc.DepthClipEnable;
    hash.ScissorEnable = desc.ScissorEnable;
    hash.MultisampleEnable = desc.MultisampleEnable;
    hash.AntialiasedLineEnable = desc.AntialiasedLineEnable;
    
    auto it = m_RasterizerStates.find(hash);
    if (it != m_RasterizerStates.end())
    {
        m_CacheHits++;
        return it->second.Get();
    }
    
    ComPtr<ID3D11RasterizerState> state;
    HRESULT hr = CN3Base::s_lpD3DDev->CreateRasterizerState(&desc, state.GetAddressOf());
    if (SUCCEEDED(hr))
    {
        m_RasterizerStates[hash] = state;
        m_CacheMisses++;
        return state.Get();
    }
    
    return nullptr;
}

ID3D11BlendState* CN3PipelineState::GetBlendState(const D3D11_BLEND_DESC& desc)
{
    PipelineStateHash hash = {};
    hash.BlendEnable = desc.RenderTarget[0].BlendEnable;
    hash.SrcBlend = desc.RenderTarget[0].SrcBlend;
    hash.DestBlend = desc.RenderTarget[0].DestBlend;
    hash.BlendOp = desc.RenderTarget[0].BlendOp;
    hash.SrcBlendAlpha = desc.RenderTarget[0].SrcBlendAlpha;
    hash.DestBlendAlpha = desc.RenderTarget[0].DestBlendAlpha;
    hash.BlendOpAlpha = desc.RenderTarget[0].BlendOpAlpha;
    hash.RenderTargetWriteMask = desc.RenderTarget[0].RenderTargetWriteMask;
    hash.AlphaToCoverageEnable = desc.AlphaToCoverageEnable;
    hash.IndependentBlendEnable = desc.IndependentBlendEnable;
    
    auto it = m_BlendStates.find(hash);
    if (it != m_BlendStates.end())
    {
        m_CacheHits++;
        return it->second.Get();
    }
    
    ComPtr<ID3D11BlendState> state;
    HRESULT hr = CN3Base::s_lpD3DDev->CreateBlendState(&desc, state.GetAddressOf());
    if (SUCCEEDED(hr))
    {
        m_BlendStates[hash] = state;
        m_CacheMisses++;
        return state.Get();
    }
    
    return nullptr;
}

ID3D11DepthStencilState* CN3PipelineState::GetDepthStencilState(const D3D11_DEPTH_STENCIL_DESC& desc)
{
    PipelineStateHash hash = {};
    hash.DepthEnable = desc.DepthEnable;
    hash.DepthWriteMask = desc.DepthWriteMask;
    hash.DepthFunc = desc.DepthFunc;
    hash.StencilEnable = desc.StencilEnable;
    hash.StencilReadMask = desc.StencilReadMask;
    hash.StencilWriteMask = desc.StencilWriteMask;
    hash.FrontFace = desc.FrontFace;
    hash.BackFace = desc.BackFace;
    
    auto it = m_DepthStencilStates.find(hash);
    if (it != m_DepthStencilStates.end())
    {
        m_CacheHits++;
        return it->second.Get();
    }
    
    ComPtr<ID3D11DepthStencilState> state;
    HRESULT hr = CN3Base::s_lpD3DDev->CreateDepthStencilState(&desc, state.GetAddressOf());
    if (SUCCEEDED(hr))
    {
        m_DepthStencilStates[hash] = state;
        m_CacheMisses++;
        return state.Get();
    }
    
    return nullptr;
}

void CN3PipelineState::SetDefaultStates()
{
    D3D11_RASTERIZER_DESC rastDesc = {};
    rastDesc.FillMode = D3D11_FILL_SOLID;
    rastDesc.CullMode = D3D11_CULL_BACK;
    rastDesc.FrontCounterClockwise = FALSE;
    rastDesc.DepthBias = 0;
    rastDesc.DepthBiasClamp = 0.0f;
    rastDesc.SlopeScaledDepthBias = 0.0f;
    rastDesc.DepthClipEnable = TRUE;
    rastDesc.ScissorEnable = FALSE;
    rastDesc.MultisampleEnable = FALSE;
    rastDesc.AntialiasedLineEnable = FALSE;
    
    m_CurrentRasterizerState = GetRasterizerState(rastDesc);
    
    D3D11_BLEND_DESC blendDesc = {};
    blendDesc.AlphaToCoverageEnable = FALSE;
    blendDesc.IndependentBlendEnable = FALSE;
    blendDesc.RenderTarget[0].BlendEnable = FALSE;
    blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
    blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ZERO;
    blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
    blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
    blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    
    m_CurrentBlendState = GetBlendState(blendDesc);
    
    D3D11_DEPTH_STENCIL_DESC depthDesc = {};
    depthDesc.DepthEnable = TRUE;
    depthDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    depthDesc.DepthFunc = D3D11_COMPARISON_LESS;
    depthDesc.StencilEnable = FALSE;
    depthDesc.StencilReadMask = D3D11_DEFAULT_STENCIL_READ_MASK;
    depthDesc.StencilWriteMask = D3D11_DEFAULT_STENCIL_WRITE_MASK;
    
    m_CurrentDepthStencilState = GetDepthStencilState(depthDesc);
    
    if (CN3Base::s_lpD3DDevContext)
    {
        CN3Base::s_lpD3DDevContext->RSSetState(m_CurrentRasterizerState.Get());
        CN3Base::s_lpD3DDevContext->OMSetBlendState(m_CurrentBlendState.Get(), NULL, 0xFFFFFFFF);
        CN3Base::s_lpD3DDevContext->OMSetDepthStencilState(m_CurrentDepthStencilState.Get(), 0);
    }
}

void CN3PipelineState::SetWireframeState()
{
    D3D11_RASTERIZER_DESC desc = {};
    desc.FillMode = D3D11_FILL_WIREFRAME;
    desc.CullMode = D3D11_CULL_NONE;
    desc.DepthClipEnable = TRUE;
    
    ID3D11RasterizerState* state = GetRasterizerState(desc);
    if (state)
    {
        m_CurrentRasterizerState = state;
        CN3Base::s_lpD3DDevContext->RSSetState(state);
    }
}

void CN3PipelineState::SetAlphaBlendState()
{
    D3D11_BLEND_DESC desc = {};
    desc.RenderTarget[0].BlendEnable = TRUE;
    desc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
    desc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
    desc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    desc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
    desc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
    desc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    desc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    
    ID3D11BlendState* state = GetBlendState(desc);
    if (state)
    {
        m_CurrentBlendState = state;
        CN3Base::s_lpD3DDevContext->OMSetBlendState(state, NULL, 0xFFFFFFFF);
    }
}

void CN3PipelineState::SetAdditiveBlendState()
{
    D3D11_BLEND_DESC desc = {};
    desc.RenderTarget[0].BlendEnable = TRUE;
    desc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
    desc.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;
    desc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    desc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
    desc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
    desc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    desc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    
    ID3D11BlendState* state = GetBlendState(desc);
    if (state)
    {
        m_CurrentBlendState = state;
        CN3Base::s_lpD3DDevContext->OMSetBlendState(state, NULL, 0xFFFFFFFF);
    }
}

void CN3PipelineState::SetDepthWriteState(bool enable)
{
    D3D11_DEPTH_STENCIL_DESC desc = {};
    desc.DepthEnable = TRUE;
    desc.DepthWriteMask = enable ? D3D11_DEPTH_WRITE_MASK_ALL : D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = D3D11_COMPARISON_LESS;
    
    ID3D11DepthStencilState* state = GetDepthStencilState(desc);
    if (state)
    {
        m_CurrentDepthStencilState = state;
        CN3Base::s_lpD3DDevContext->OMSetDepthStencilState(state, 0);
    }
}

void CN3PipelineState::SetDepthTestState(bool enable)
{
    D3D11_DEPTH_STENCIL_DESC desc = {};
    desc.DepthEnable = enable;
    desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    desc.DepthFunc = D3D11_COMPARISON_LESS;
    
    ID3D11DepthStencilState* state = GetDepthStencilState(desc);
    if (state)
    {
        m_CurrentDepthStencilState = state;
        CN3Base::s_lpD3DDevContext->OMSetDepthStencilState(state, 0);
    }
}

void CN3PipelineState::TrackStateChange(const std::string& name)
{
    StateChange change;
    change.Name = name;
    change.Time = CN3Base::TimeGet() - m_StartTime;
    change.CacheHits = m_CacheHits;
    change.CacheMisses = m_CacheMisses;
    
    m_StateChanges.push_back(change);
}

void CN3PipelineState::ResetStateTracking()
{
    m_StateChanges.clear();
    m_StartTime = CN3Base::TimeGet();
    m_CacheHits = 0;
    m_CacheMisses = 0;
}

float CN3PipelineState::GetCacheHitRate() const
{
    int total = m_CacheHits + m_CacheMisses;
    return total > 0 ? (float)m_CacheHits / total : 0.0f;
}
