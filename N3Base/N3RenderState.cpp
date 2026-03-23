#include "StdAfxBase.h"
#include "N3RenderState.h"

ID3D11BlendState* CN3RenderState::m_pBlendStateAlpha = nullptr;
ID3D11BlendState* CN3RenderState::m_pBlendStateOpaque = nullptr;
ID3D11DepthStencilState* CN3RenderState::m_pDepthStencilStateZWriteOn = nullptr;
ID3D11DepthStencilState* CN3RenderState::m_pDepthStencilStateZWriteOff = nullptr;
ID3D11RasterizerState* CN3RenderState::m_pRasterizerStateCullBack = nullptr;
ID3D11RasterizerState* CN3RenderState::m_pRasterizerStateCullNone = nullptr;
ID3D11SamplerState* CN3RenderState::m_pSamplerStateLinear = nullptr;
ID3D11SamplerState* CN3RenderState::m_pSamplerStatePoint = nullptr;

void CN3RenderState::InitStates(ID3D11Device* pd3dDevice)
{
    D3D11_BLEND_DESC blendDesc = {};
    blendDesc.RenderTarget[0].BlendEnable = TRUE;
    blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
    blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
    blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
    blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
    blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    pd3dDevice->CreateBlendState(&blendDesc, &m_pBlendStateAlpha);

    blendDesc.RenderTarget[0].BlendEnable = FALSE;
    pd3dDevice->CreateBlendState(&blendDesc, &m_pBlendStateOpaque);

    D3D11_DEPTH_STENCIL_DESC depthStencilDesc = {};
    depthStencilDesc.DepthEnable = TRUE;
    depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    depthStencilDesc.DepthFunc = D3D11_COMPARISON_LESS;
    pd3dDevice->CreateDepthStencilState(&depthStencilDesc, &m_pDepthStencilStateZWriteOn);

    depthStencilDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    pd3dDevice->CreateDepthStencilState(&depthStencilDesc, &m_pDepthStencilStateZWriteOff);

    D3D11_RASTERIZER_DESC rasterizerDesc = {};
    rasterizerDesc.FillMode = D3D11_FILL_SOLID;
    rasterizerDesc.CullMode = D3D11_CULL_BACK;
    rasterizerDesc.FrontCounterClockwise = FALSE;
    rasterizerDesc.DepthClipEnable = TRUE;
    pd3dDevice->CreateRasterizerState(&rasterizerDesc, &m_pRasterizerStateCullBack);

    rasterizerDesc.CullMode = D3D11_CULL_NONE;
    pd3dDevice->CreateRasterizerState(&rasterizerDesc, &m_pRasterizerStateCullNone);

    D3D11_SAMPLER_DESC samplerDesc = {};
    samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
    samplerDesc.MinLOD = 0;
    samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
    pd3dDevice->CreateSamplerState(&samplerDesc, &m_pSamplerStateLinear);

    samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
    pd3dDevice->CreateSamplerState(&samplerDesc, &m_pSamplerStatePoint);
}

void CN3RenderState::ReleaseStates()
{
    if(m_pBlendStateAlpha) m_pBlendStateAlpha->Release();
    if(m_pBlendStateOpaque) m_pBlendStateOpaque->Release();
    if(m_pDepthStencilStateZWriteOn) m_pDepthStencilStateZWriteOn->Release();
    if(m_pDepthStencilStateZWriteOff) m_pDepthStencilStateZWriteOff->Release();
    if(m_pRasterizerStateCullBack) m_pRasterizerStateCullBack->Release();
    if(m_pRasterizerStateCullNone) m_pRasterizerStateCullNone->Release();
    if(m_pSamplerStateLinear) m_pSamplerStateLinear->Release();
    if(m_pSamplerStatePoint) m_pSamplerStatePoint->Release();
}

void CN3RenderState::SetAlphaBlend(bool bEnable)
{
    float blendFactor[4] = { 0.f, 0.f, 0.f, 0.f };
    CN3Base::s_lpD3DDevContext->OMSetBlendState(bEnable ? m_pBlendStateAlpha : m_pBlendStateOpaque, blendFactor, 0xffffffff);
}

void CN3RenderState::SetAlphaBlendFactor(float fFactor)
{
    float blendFactor[4] = { fFactor, fFactor, fFactor, fFactor };
    CN3Base::s_lpD3DDevContext->OMSetBlendState(m_pBlendStateAlpha, blendFactor, 0xffffffff);
}

void CN3RenderState::SetZWrite(bool bEnable)
{
    CN3Base::s_lpD3DDevContext->OMSetDepthStencilState(bEnable ? m_pDepthStencilStateZWriteOn : m_pDepthStencilStateZWriteOff, 0);
}

void CN3RenderState::SetZBuffer(bool bEnable)
{
}

void CN3RenderState::SetCullMode(D3D11_CULL_MODE cullMode)
{
    CN3Base::s_lpD3DDevContext->RSSetState(cullMode == D3D11_CULL_NONE ? m_pRasterizerStateCullNone : m_pRasterizerStateCullBack);
}

void CN3RenderState::SetFillMode(D3D11_FILL_MODE fillMode)
{
}

void CN3RenderState::SetTextureFilter(D3D11_FILTER filter)
{
    CN3Base::s_lpD3DDevContext->PSSetSamplers(0, 1, filter == D3D11_FILTER_MIN_MAG_MIP_POINT ? &m_pSamplerStatePoint : &m_pSamplerStateLinear);
}

void CN3RenderState::SetTextureAddress(D3D11_TEXTURE_ADDRESS_MODE addressMode)
{
}
