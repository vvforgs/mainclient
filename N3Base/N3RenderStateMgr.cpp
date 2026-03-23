#include "StdAfxBase.h"
#include "N3RenderStateMgr.h"

std::unordered_map<std::string, CN3RenderStateMgr::RenderStateData> CN3RenderStateMgr::s_RenderStates;

CN3RenderStateMgr::CN3RenderStateMgr()
{
}

CN3RenderStateMgr::~CN3RenderStateMgr()
{
    ReleaseAllStates();
}

HRESULT CN3RenderStateMgr::CreateRasterizerState(
    const std::string& stateName,
    D3D11_FILL_MODE fillMode,
    D3D11_CULL_MODE cullMode,
    bool frontCounterClockwise,
    bool depthClipEnable,
    bool scissorEnable,
    bool multisampleEnable,
    bool antialiasedLineEnable)
{
    if (!CN3Base::s_pd3dDevice)
        return E_FAIL;

    auto* state = GetState(stateName);
    if (!state)
    {
        s_RenderStates[stateName] = RenderStateData();
        state = &s_RenderStates[stateName];
    }

    D3D11_RASTERIZER_DESC desc;
    ZeroMemory(&desc, sizeof(desc));
    desc.FillMode = fillMode;
    desc.CullMode = cullMode;
    desc.FrontCounterClockwise = frontCounterClockwise;
    desc.DepthBias = 0;
    desc.DepthBiasClamp = 0.0f;
    desc.SlopeScaledDepthBias = 0.0f;
    desc.DepthClipEnable = depthClipEnable;
    desc.ScissorEnable = scissorEnable;
    desc.MultisampleEnable = multisampleEnable;
    desc.AntialiasedLineEnable = antialiasedLineEnable;

    return CN3Base::s_pd3dDevice->CreateRasterizerState(&desc, state->RasterizerState.ReleaseAndGetAddressOf());
}

HRESULT CN3RenderStateMgr::CreateBlendState(
    const std::string& stateName,
    bool alphaBlendEnable,
    D3D11_BLEND srcBlend,
    D3D11_BLEND destBlend,
    D3D11_BLEND_OP blendOp,
    D3D11_BLEND srcBlendAlpha,
    D3D11_BLEND destBlendAlpha,
    D3D11_BLEND_OP blendOpAlpha,
    UINT8 renderTargetWriteMask)
{
    if (!CN3Base::s_pd3dDevice)
        return E_FAIL;

    auto* state = GetState(stateName);
    if (!state)
    {
        s_RenderStates[stateName] = RenderStateData();
        state = &s_RenderStates[stateName];
    }

    D3D11_BLEND_DESC desc;
    ZeroMemory(&desc, sizeof(desc));
    desc.AlphaToCoverageEnable = false;
    desc.IndependentBlendEnable = false;
    desc.RenderTarget[0].BlendEnable = alphaBlendEnable;
    desc.RenderTarget[0].SrcBlend = srcBlend;
    desc.RenderTarget[0].DestBlend = destBlend;
    desc.RenderTarget[0].BlendOp = blendOp;
    desc.RenderTarget[0].SrcBlendAlpha = srcBlendAlpha;
    desc.RenderTarget[0].DestBlendAlpha = destBlendAlpha;
    desc.RenderTarget[0].BlendOpAlpha = blendOpAlpha;
    desc.RenderTarget[0].RenderTargetWriteMask = renderTargetWriteMask;

    return CN3Base::s_pd3dDevice->CreateBlendState(&desc, state->BlendState.ReleaseAndGetAddressOf());
}

HRESULT CN3RenderStateMgr::CreateDepthStencilState(
    const std::string& stateName,
    bool depthEnable,
    bool depthWriteEnable,
    D3D11_COMPARISON_FUNC depthFunc,
    bool stencilEnable,
    UINT8 stencilReadMask,
    UINT8 stencilWriteMask,
    D3D11_DEPTH_STENCILOP_DESC frontFace,
    D3D11_DEPTH_STENCILOP_DESC backFace)
{
    if (!CN3Base::s_pd3dDevice)
        return E_FAIL;

    auto* state = GetState(stateName);
    if (!state)
    {
        s_RenderStates[stateName] = RenderStateData();
        state = &s_RenderStates[stateName];
    }

    D3D11_DEPTH_STENCIL_DESC desc;
    ZeroMemory(&desc, sizeof(desc));
    desc.DepthEnable = depthEnable;
    desc.DepthWriteMask = depthWriteEnable ? D3D11_DEPTH_WRITE_MASK_ALL : D3D11_DEPTH_WRITE_MASK_ZERO;
    desc.DepthFunc = depthFunc;
    desc.StencilEnable = stencilEnable;
    desc.StencilReadMask = stencilReadMask;
    desc.StencilWriteMask = stencilWriteMask;
    desc.FrontFace = frontFace;
    desc.BackFace = backFace;

    return CN3Base::s_pd3dDevice->CreateDepthStencilState(&desc, state->DepthStencilState.ReleaseAndGetAddressOf());
}

HRESULT CN3RenderStateMgr::CreateDefaultStates()
{
    HRESULT hr;

    hr = CreateRasterizerState("Default");
    if (FAILED(hr)) return hr;

    hr = CreateBlendState("Default");
    if (FAILED(hr)) return hr;

    hr = CreateDepthStencilState("Default");
    if (FAILED(hr)) return hr;

    return S_OK;
}

HRESULT CN3RenderStateMgr::CreateAlphaBlendState()
{
    return CreateBlendState("AlphaBlend", true,
        D3D11_BLEND_SRC_ALPHA, D3D11_BLEND_INV_SRC_ALPHA);
}

HRESULT CN3RenderStateMgr::CreateAdditiveBlendState()
{
    return CreateBlendState("Additive", true,
        D3D11_BLEND_SRC_ALPHA, D3D11_BLEND_ONE);
}

HRESULT CN3RenderStateMgr::CreateNoCullState()
{
    return CreateRasterizerState("NoCull", D3D11_FILL_SOLID, D3D11_CULL_NONE);
}

HRESULT CN3RenderStateMgr::CreateWireframeState()
{
    return CreateRasterizerState("Wireframe", D3D11_FILL_WIREFRAME);
}

HRESULT CN3RenderStateMgr::CreateDepthWriteDisabledState()
{
    return CreateDepthStencilState("NoDepthWrite", true, false);
}

void CN3RenderStateMgr::ReleaseState(const std::string& stateName)
{
    auto it = s_RenderStates.find(stateName);
    if (it != s_RenderStates.end())
        s_RenderStates.erase(it);
}

void CN3RenderStateMgr::ReleaseAllStates()
{
    s_RenderStates.clear();
}

CN3RenderStateMgr::RenderStateData* CN3RenderStateMgr::GetState(const std::string& stateName)
{
    auto it = s_RenderStates.find(stateName);
    if (it != s_RenderStates.end())
        return &(it->second);
    return nullptr;
}

void CN3RenderStateMgr::SetRasterizerState(const std::string& stateName)
{
    if (!CN3Base::s_pd3dDeviceContext)
        return;

    auto* state = GetState(stateName);
    if (!state || !state->RasterizerState)
        return;

    s_lpD3DDevContext->RSSetState(state->RasterizerState.Get());
}

void CN3RenderStateMgr::SetBlendState(const std::string& stateName, const float blendFactor[4], UINT sampleMask)
{
    if (!CN3Base::s_pd3dDeviceContext)
        return;

    auto* state = GetState(stateName);
    if (!state || !state->BlendState)
        return;

    CN3Base::s_pd3dDeviceContext->OMSetBlendState(state->BlendState.Get(), blendFactor, sampleMask);
}

void CN3RenderStateMgr::SetDepthStencilState(const std::string& stateName, UINT stencilRef)
{
    if (!CN3Base::s_pd3dDeviceContext)
        return;

    auto* state = GetState(stateName);
    if (!state || !state->DepthStencilState)
        return;

    CN3Base::s_pd3dDeviceContext->OMSetDepthStencilState(state->DepthStencilState.Get(), stencilRef);
}

void CN3RenderStateMgr::SetWorldMatrix(const XMFLOAT4X4& mtx)
{
}

void CN3RenderStateMgr::SetViewMatrix(const XMFLOAT4X4& mtx)
{
}

void CN3RenderStateMgr::SetProjectionMatrix(const XMFLOAT4X4& mtx)
{
}

void CN3RenderStateMgr::GetTransform(int type, XMFLOAT4X4* pMtx)
{
    if (pMtx)
    {
        *pMtx = XMFLOAT4X4(1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1);
    }
}

void CN3RenderStateMgr::SetTransform(int type, const XMFLOAT4X4& mtx)
{
}

void CN3RenderStateMgr::SetFogEnabled(bool enabled)
{
}

void CN3RenderStateMgr::SetFogColor(uint32_t color)
{
}

void CN3RenderStateMgr::SetFogStart(float start)
{
}

void CN3RenderStateMgr::SetFogEnd(float end)
{
}

void CN3RenderStateMgr::SetFogDensity(float density)
{
}

void CN3RenderStateMgr::SetLighting(bool enabled)
{
}

void CN3RenderStateMgr::SetFillMode(D3D11_FILL_MODE fillMode)
{
    if (fillMode == D3D11_FILL_WIREFRAME)
        SetRasterizerState("Wireframe");
    else
        SetRasterizerState("Default");
}

void CN3RenderStateMgr::SetTexture(int slot, ID3D11ShaderResourceView* pSRV)
{
    if (CN3Base::s_pd3dDeviceContext)
        CN3Base::s_pd3dDeviceContext->PSSetShaderResources(slot, 1, &pSRV);
}

static D3D11_CULL_MODE s_CurrentCullMode = D3D11_CULL_BACK;
static bool s_bLightingEnabled = true;
static bool s_bAlphaBlendEnabled = false;
static bool s_bFogEnabled = false;
static __Material s_CurrentMaterial;

D3D11_CULL_MODE CN3RenderStateMgr::GetCullMode()
{
    return s_CurrentCullMode;
}

void CN3RenderStateMgr::SetCullMode(D3D11_CULL_MODE mode)
{
    s_CurrentCullMode = mode;
    
    if (!CN3Base::s_pd3dDeviceContext)
        return;

    std::string stateName = "Default";
    if (mode == D3D11_CULL_NONE)
        stateName = "NoCull";
    else if (mode == D3D11_CULL_FRONT)
        stateName = "CullFront";
    
    auto* state = GetState(stateName);
    if (state && state->RasterizerState)
        CN3Base::s_pd3dDeviceContext->RSSetState(state->RasterizerState.Get());
    else
        SetRasterizerState("Default");
}

bool CN3RenderStateMgr::GetLighting()
{
    return s_bLightingEnabled;
}

bool CN3RenderStateMgr::GetAlphaBlendEnable()
{
    return s_bAlphaBlendEnabled;
}

void CN3RenderStateMgr::SetAlphaBlendEnable(bool enabled)
{
    s_bAlphaBlendEnabled = enabled;
    
    if (enabled)
        SetBlendState("AlphaBlend");
    else
        SetBlendState("Default");
}

bool CN3RenderStateMgr::GetFogEnable()
{
    return s_bFogEnabled;
}

void CN3RenderStateMgr::SetFogEnable(bool enabled)
{
    s_bFogEnabled = enabled;
}

void CN3RenderStateMgr::SetMaterial(const __Material& mtl)
{
    s_CurrentMaterial = mtl;
}

static ID3D11Buffer* s_pDynamicVertexBuffer = nullptr;
static ID3D11Buffer* s_pDynamicIndexBuffer = nullptr;
static const UINT DYNAMIC_BUFFER_SIZE = 65536;

static void EnsureDynamicBuffers()
{
    if (!s_pDynamicVertexBuffer && CN3Base::s_pd3dDevice)
    {
        D3D11_BUFFER_DESC desc = {};
        desc.ByteWidth = DYNAMIC_BUFFER_SIZE;
        desc.Usage = D3D11_USAGE_DYNAMIC;
        desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        CN3Base::s_pd3dDevice->CreateBuffer(&desc, nullptr, &s_pDynamicVertexBuffer);
    }
    
    if (!s_pDynamicIndexBuffer && CN3Base::s_pd3dDevice)
    {
        D3D11_BUFFER_DESC desc = {};
        desc.ByteWidth = DYNAMIC_BUFFER_SIZE;
        desc.Usage = D3D11_USAGE_DYNAMIC;
        desc.BindFlags = D3D11_BIND_INDEX_BUFFER;
        desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        CN3Base::s_pd3dDevice->CreateBuffer(&desc, nullptr, &s_pDynamicIndexBuffer);
    }
}

void CN3RenderStateMgr::DrawIndexedPrimitiveUP(
    D3D11_PRIMITIVE_TOPOLOGY topology,
    UINT vertexStart,
    UINT vertexCount,
    UINT indexCount,
    const void* pIndexData,
    DXGI_FORMAT indexFormat,
    const void* pVertexData,
    UINT vertexStride)
{
    if (!CN3Base::s_pd3dDeviceContext || !pVertexData || !pIndexData)
        return;

    EnsureDynamicBuffers();
    
    UINT vertexDataSize = vertexCount * vertexStride;
    UINT indexDataSize = indexCount * ((indexFormat == DXGI_FORMAT_R32_UINT) ? 4 : 2);
    
    if (vertexDataSize > DYNAMIC_BUFFER_SIZE || indexDataSize > DYNAMIC_BUFFER_SIZE)
        return;

    D3D11_MAPPED_SUBRESOURCE mappedResource;
    
    if (SUCCEEDED(CN3Base::s_pd3dDeviceContext->Map(s_pDynamicVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource)))
    {
        memcpy(mappedResource.pData, pVertexData, vertexDataSize);
        CN3Base::s_pd3dDeviceContext->Unmap(s_pDynamicVertexBuffer, 0);
    }
    
    if (SUCCEEDED(CN3Base::s_pd3dDeviceContext->Map(s_pDynamicIndexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource)))
    {
        memcpy(mappedResource.pData, pIndexData, indexDataSize);
        CN3Base::s_pd3dDeviceContext->Unmap(s_pDynamicIndexBuffer, 0);
    }
    
    CN3Base::s_pd3dDeviceContext->IASetPrimitiveTopology(topology);
    UINT offset = 0;
    CN3Base::s_pd3dDeviceContext->IASetVertexBuffers(0, 1, &s_pDynamicVertexBuffer, &vertexStride, &offset);
    CN3Base::s_pd3dDeviceContext->IASetIndexBuffer(s_pDynamicIndexBuffer, indexFormat, 0);
    CN3Base::s_pd3dDeviceContext->DrawIndexed(indexCount, 0, vertexStart);
}

void CN3RenderStateMgr::DrawPrimitiveUP(
    D3D11_PRIMITIVE_TOPOLOGY topology,
    UINT primitiveCount,
    const void* pVertexData,
    UINT vertexStride)
{
    if (!CN3Base::s_pd3dDeviceContext || !pVertexData)
        return;

    EnsureDynamicBuffers();
    
    UINT vertexCount = 0;
    switch (topology)
    {
    case D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST:
        vertexCount = primitiveCount * 3;
        break;
    case D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP:
        vertexCount = primitiveCount + 2;
        break;
    case D3D11_PRIMITIVE_TOPOLOGY_LINELIST:
        vertexCount = primitiveCount * 2;
        break;
    case D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP:
        vertexCount = primitiveCount + 1;
        break;
    case D3D11_PRIMITIVE_TOPOLOGY_POINTLIST:
        vertexCount = primitiveCount;
        break;
    default:
        vertexCount = primitiveCount * 3;
        break;
    }
    
    UINT vertexDataSize = vertexCount * vertexStride;
    
    if (vertexDataSize > DYNAMIC_BUFFER_SIZE)
        return;

    D3D11_MAPPED_SUBRESOURCE mappedResource;
    
    if (SUCCEEDED(CN3Base::s_pd3dDeviceContext->Map(s_pDynamicVertexBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource)))
    {
        memcpy(mappedResource.pData, pVertexData, vertexDataSize);
        CN3Base::s_pd3dDeviceContext->Unmap(s_pDynamicVertexBuffer, 0);
    }
    
    CN3Base::s_pd3dDeviceContext->IASetPrimitiveTopology(topology);
    UINT offset = 0;
    CN3Base::s_pd3dDeviceContext->IASetVertexBuffers(0, 1, &s_pDynamicVertexBuffer, &vertexStride, &offset);
    CN3Base::s_pd3dDeviceContext->Draw(vertexCount, 0);
}
