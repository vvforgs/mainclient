#include "StdAfxBase.h"
#include "N3RenderTarget.h"

CN3RenderTarget::CN3RenderTarget()
    : m_Width(0)
    , m_Height(0)
    , m_HasDepth(false)
{
}

CN3RenderTarget::~CN3RenderTarget()
{
    Release();
}

void CN3RenderTarget::Release()
{
    m_RenderTargetTexture.Reset();
    m_RenderTargetView.Reset();
    m_ShaderResourceView.Reset();
    m_DepthStencilTexture.Reset();
    m_DepthStencilView.Reset();
    m_PrevRenderTargetView.Reset();
    m_PrevDepthStencilView.Reset();

    m_Width = 0;
    m_Height = 0;
    m_HasDepth = false;

    CN3Base::Release();
}

bool CN3RenderTarget::Create(UINT width, UINT height, DXGI_FORMAT format, bool useDepth, DXGI_FORMAT depthFormat)
{
    Release();

    m_Width = width;
    m_Height = height;
    m_HasDepth = useDepth;

    if (!CreateRenderTargetView(format))
        return false;

    if (!CreateShaderResourceView(format))
        return false;

    if (useDepth)
    {
        if (!CreateDepthStencilView(depthFormat))
            return false;
    }

    return true;
}

bool CN3RenderTarget::CreateRenderTargetView(DXGI_FORMAT format)
{
    D3D11_TEXTURE2D_DESC textureDesc;
    ZeroMemory(&textureDesc, sizeof(textureDesc));
    textureDesc.Width = m_Width;
    textureDesc.Height = m_Height;
    textureDesc.MipLevels = 1;
    textureDesc.ArraySize = 1;
    textureDesc.Format = format;
    textureDesc.SampleDesc.Count = 1;
    textureDesc.SampleDesc.Quality = 0;
    textureDesc.Usage = D3D11_USAGE_DEFAULT;
    textureDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    textureDesc.CPUAccessFlags = 0;
    textureDesc.MiscFlags = 0;

    HRESULT hr = s_lpD3DDev->CreateTexture2D(&textureDesc, nullptr, m_RenderTargetTexture.GetAddressOf());
    if (FAILED(hr))
        return false;

    D3D11_RENDER_TARGET_VIEW_DESC renderTargetViewDesc;
    ZeroMemory(&renderTargetViewDesc, sizeof(renderTargetViewDesc));
    renderTargetViewDesc.Format = format;
    renderTargetViewDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
    renderTargetViewDesc.Texture2D.MipSlice = 0;

    hr = s_lpD3DDev->CreateRenderTargetView(m_RenderTargetTexture.Get(), &renderTargetViewDesc,
                                          m_RenderTargetView.GetAddressOf());
    if (FAILED(hr))
        return false;

    return true;
}

bool CN3RenderTarget::CreateDepthStencilView(DXGI_FORMAT format)
{
    D3D11_TEXTURE2D_DESC depthStencilDesc;
    ZeroMemory(&depthStencilDesc, sizeof(depthStencilDesc));
    depthStencilDesc.Width = m_Width;
    depthStencilDesc.Height = m_Height;
    depthStencilDesc.MipLevels = 1;
    depthStencilDesc.ArraySize = 1;
    depthStencilDesc.Format = format;
    depthStencilDesc.SampleDesc.Count = 1;
    depthStencilDesc.SampleDesc.Quality = 0;
    depthStencilDesc.Usage = D3D11_USAGE_DEFAULT;
    depthStencilDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    depthStencilDesc.CPUAccessFlags = 0;
    depthStencilDesc.MiscFlags = 0;

    HRESULT hr = s_lpD3DDev->CreateTexture2D(&depthStencilDesc, nullptr, m_DepthStencilTexture.GetAddressOf());
    if (FAILED(hr))
        return false;

    D3D11_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc;
    ZeroMemory(&depthStencilViewDesc, sizeof(depthStencilViewDesc));
    depthStencilViewDesc.Format = format;
    depthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
    depthStencilViewDesc.Texture2D.MipSlice = 0;

    hr = s_lpD3DDev->CreateDepthStencilView(m_DepthStencilTexture.Get(), &depthStencilViewDesc,
                                          m_DepthStencilView.GetAddressOf());
    if (FAILED(hr))
        return false;

    return true;
}

bool CN3RenderTarget::CreateShaderResourceView(DXGI_FORMAT format)
{
    D3D11_SHADER_RESOURCE_VIEW_DESC shaderResourceViewDesc;
    ZeroMemory(&shaderResourceViewDesc, sizeof(shaderResourceViewDesc));
    shaderResourceViewDesc.Format = format;
    shaderResourceViewDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    shaderResourceViewDesc.Texture2D.MostDetailedMip = 0;
    shaderResourceViewDesc.Texture2D.MipLevels = 1;

    HRESULT hr = s_lpD3DDev->CreateShaderResourceView(m_RenderTargetTexture.Get(), &shaderResourceViewDesc,
                                                    m_ShaderResourceView.GetAddressOf());
    if (FAILED(hr))
        return false;

    return true;
}

void CN3RenderTarget::Clear(const float color[4])
{
    ID3D11DeviceContext* pContext = nullptr;
    s_lpD3DDev->GetImmediateContext(&pContext);
    if (pContext && m_RenderTargetView)
    {
        pContext->ClearRenderTargetView(m_RenderTargetView.Get(), color);
    }
}

void CN3RenderTarget::ClearDepth(float depth, UINT8 stencil)
{
    if (!m_HasDepth)
        return;

    ID3D11DeviceContext* pContext = nullptr;
    s_lpD3DDev->GetImmediateContext(&pContext);
    if (pContext && m_DepthStencilView)
    {
        pContext->ClearDepthStencilView(m_DepthStencilView.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL,
                                      depth, stencil);
    }
}

void CN3RenderTarget::SetRenderTarget()
{
    ID3D11DeviceContext* pContext = nullptr;
    s_lpD3DDev->GetImmediateContext(&pContext);
    if (!pContext)
        return;

    pContext->OMGetRenderTargets(1, m_PrevRenderTargetView.GetAddressOf(),
                                m_PrevDepthStencilView.GetAddressOf());

    UINT numViewports = 1;
    pContext->RSGetViewports(&numViewports, &m_PrevViewport);

    ID3D11DepthStencilView* pDSV = m_HasDepth ? m_DepthStencilView.Get() : nullptr;
    pContext->OMSetRenderTargets(1, m_RenderTargetView.GetAddressOf(), pDSV);

    D3D11_VIEWPORT viewport;
    viewport.Width = static_cast<float>(m_Width);
    viewport.Height = static_cast<float>(m_Height);
    viewport.MinDepth = 0.0f;
    viewport.MaxDepth = 1.0f;
    viewport.TopLeftX = 0.0f;
    viewport.TopLeftY = 0.0f;
    pContext->RSSetViewports(1, &viewport);
}

void CN3RenderTarget::RestoreRenderTarget()
{
    ID3D11DeviceContext* pContext = nullptr;
    s_lpD3DDev->GetImmediateContext(&pContext);
    if (!pContext)
        return;

    pContext->OMSetRenderTargets(1, m_PrevRenderTargetView.GetAddressOf(),
                                m_PrevDepthStencilView.Get());

    pContext->RSSetViewports(1, &m_PrevViewport);

    m_PrevRenderTargetView.Reset();
    m_PrevDepthStencilView.Reset();
}
