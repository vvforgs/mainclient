#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

class CN3RenderTarget : public CN3Base
{
public:
    CN3RenderTarget();
    virtual ~CN3RenderTarget();

    bool Create(UINT width, UINT height, DXGI_FORMAT format = DXGI_FORMAT_R8G8B8A8_UNORM,
               bool useDepth = true, DXGI_FORMAT depthFormat = DXGI_FORMAT_D24_UNORM_S8_UINT);
    void Release();

    void Clear(const float color[4]);
    void ClearDepth(float depth = 1.0f, UINT8 stencil = 0);

    void SetRenderTarget();
    void RestoreRenderTarget();

    ID3D11ShaderResourceView* GetShaderResourceView() const { return m_ShaderResourceView.Get(); }
    ID3D11RenderTargetView* GetRenderTargetView() const { return m_RenderTargetView.Get(); }
    ID3D11DepthStencilView* GetDepthStencilView() const { return m_DepthStencilView.Get(); }

    UINT GetWidth() const { return m_Width; }
    UINT GetHeight() const { return m_Height; }

protected:
    bool CreateRenderTargetView(DXGI_FORMAT format);
    bool CreateDepthStencilView(DXGI_FORMAT format);
    bool CreateShaderResourceView(DXGI_FORMAT format);

protected:
    UINT m_Width;
    UINT m_Height;
    bool m_HasDepth;

    ComPtr<ID3D11Texture2D> m_RenderTargetTexture;
    ComPtr<ID3D11RenderTargetView> m_RenderTargetView;
    ComPtr<ID3D11ShaderResourceView> m_ShaderResourceView;

    ComPtr<ID3D11Texture2D> m_DepthStencilTexture;
    ComPtr<ID3D11DepthStencilView> m_DepthStencilView;

    ComPtr<ID3D11RenderTargetView> m_PrevRenderTargetView;
    ComPtr<ID3D11DepthStencilView> m_PrevDepthStencilView;
    D3D11_VIEWPORT m_PrevViewport;
};
