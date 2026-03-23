#pragma once

#include "N3Base.h"

class CN3RenderState
{
public:
    static void InitStates(ID3D11Device* pd3dDevice);
    static void ReleaseStates();
    
    static void SetAlphaBlend(bool bEnable);
    static void SetAlphaBlendFactor(float fFactor);
    
    static void SetZWrite(bool bEnable);
    static void SetZBuffer(bool bEnable);
    
    static void SetCullMode(D3D11_CULL_MODE cullMode);
    static void SetFillMode(D3D11_FILL_MODE fillMode);
    
    static void SetTextureFilter(D3D11_FILTER filter);
    static void SetTextureAddress(D3D11_TEXTURE_ADDRESS_MODE addressMode);
    
protected:
    static ID3D11BlendState* m_pBlendStateAlpha;
    static ID3D11BlendState* m_pBlendStateOpaque;
    static ID3D11DepthStencilState* m_pDepthStencilStateZWriteOn;
    static ID3D11DepthStencilState* m_pDepthStencilStateZWriteOff;
    static ID3D11RasterizerState* m_pRasterizerStateCullBack;
    static ID3D11RasterizerState* m_pRasterizerStateCullNone;
    static ID3D11SamplerState* m_pSamplerStateLinear;
    static ID3D11SamplerState* m_pSamplerStatePoint;
};
