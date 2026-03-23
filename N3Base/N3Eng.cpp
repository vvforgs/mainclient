#include "StdAfxBase.h"
#include "N3Eng.h"
#include "N3DebugSystem.h"

CN3Eng* CN3Eng::s_lpEngine = nullptr;

void CN3Eng::s_InitEngine(HWND hWnd, int nWidth, int nHeight, bool bFullScreen)
{
    if (s_lpEngine == nullptr)
    {
        s_lpEngine = new CN3Eng();
        if (!s_lpEngine->Init(hWnd, nWidth, nHeight, bFullScreen))
        {
            delete s_lpEngine;
            s_lpEngine = nullptr;
            MessageBox(hWnd, "Failed to initialize DirectX 11", "Error", MB_OK);
            PostQuitMessage(0);
        }
    }
}

void CN3Eng::s_ReleaseEngine()
{
    if (s_lpEngine)
    {
        delete s_lpEngine;
        s_lpEngine = nullptr;
    }
}

bool CN3Eng::Init(HWND hWnd, int nWidth, int nHeight, bool bFullScreen)
{
    Release();

    m_hWnd = hWnd;
    m_nWidth = nWidth;
    m_nHeight = nHeight;
    m_bFullScreen = bFullScreen;

    ComPtr<IDXGIFactory> pFactory;
    HRESULT hr = CreateDXGIFactory(__uuidof(IDXGIFactory), (void**)&pFactory);
    if (FAILED(hr))
        return false;

    ComPtr<IDXGIAdapter> pAdapter;
    hr = pFactory->EnumAdapters(0, &pAdapter);
    if (FAILED(hr))
        return false;

    DXGI_SWAP_CHAIN_DESC swapChainDesc = {};
    swapChainDesc.BufferCount = 1;
    swapChainDesc.BufferDesc.Width = nWidth;
    swapChainDesc.BufferDesc.Height = nHeight;
    swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    swapChainDesc.BufferDesc.RefreshRate.Numerator = 60;
    swapChainDesc.BufferDesc.RefreshRate.Denominator = 1;
    swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swapChainDesc.OutputWindow = hWnd;
    swapChainDesc.SampleDesc.Count = 1;
    swapChainDesc.SampleDesc.Quality = 0;
    swapChainDesc.Windowed = !bFullScreen;

    D3D_FEATURE_LEVEL featureLevels[] = { D3D_FEATURE_LEVEL_11_0 };
    D3D_FEATURE_LEVEL featureLevel;

    UINT createDeviceFlags = 0;
#ifdef _DEBUG
    createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

    hr = D3D11CreateDeviceAndSwapChain(
        pAdapter.Get(),
        D3D_DRIVER_TYPE_UNKNOWN,
        nullptr,
        createDeviceFlags,
        featureLevels,
        1,
        D3D11_SDK_VERSION,
        &swapChainDesc,
        &m_pSwapChain,
        &s_pd3dDevice,
        &featureLevel,
        &s_pd3dDeviceContext);

    if (FAILED(hr))
        return false;

    s_lpD3DDev = s_pd3dDevice.Get();
    s_lpD3DDevContext = s_pd3dDeviceContext.Get();
    s_lpD3DDevCtx = s_pd3dDeviceContext.Get();

    ComPtr<ID3D11Texture2D> pBackBuffer;
    hr = m_pSwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&pBackBuffer);
    if (FAILED(hr))
        return false;

    hr = s_pd3dDevice->CreateRenderTargetView(pBackBuffer.Get(), nullptr, &m_pRenderTargetView);
    if (FAILED(hr))
        return false;

    D3D11_TEXTURE2D_DESC depthStencilDesc = {};
    depthStencilDesc.Width = nWidth;
    depthStencilDesc.Height = nHeight;
    depthStencilDesc.MipLevels = 1;
    depthStencilDesc.ArraySize = 1;
    depthStencilDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    depthStencilDesc.SampleDesc.Count = 1;
    depthStencilDesc.SampleDesc.Quality = 0;
    depthStencilDesc.Usage = D3D11_USAGE_DEFAULT;
    depthStencilDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;

    ComPtr<ID3D11Texture2D> pDepthStencil;
    hr = s_pd3dDevice->CreateTexture2D(&depthStencilDesc, nullptr, &pDepthStencil);
    if (FAILED(hr))
        return false;

    D3D11_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc = {};
    depthStencilViewDesc.Format = depthStencilDesc.Format;
    depthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;

    hr = s_pd3dDevice->CreateDepthStencilView(pDepthStencil.Get(), &depthStencilViewDesc, &m_pDepthStencilView);
    if (FAILED(hr))
        return false;

    s_pd3dDeviceContext->OMSetRenderTargets(1, m_pRenderTargetView.GetAddressOf(), m_pDepthStencilView.Get());

    m_ViewPort.Width = (float)nWidth;
    m_ViewPort.Height = (float)nHeight;
    m_ViewPort.MinDepth = 0.0f;
    m_ViewPort.MaxDepth = 1.0f;
    m_ViewPort.TopLeftX = 0.0f;
    m_ViewPort.TopLeftY = 0.0f;
    s_pd3dDeviceContext->RSSetViewports(1, &m_ViewPort);

    m_pShaderSystem = std::make_unique<CN3ShaderSystem>();
    if (!m_pShaderSystem->Init())
        return false;

    m_pRenderState = std::make_unique<CN3RenderState>();
    if (!m_pRenderState->Init())
        return false;

    m_matView = XMMatrixIdentity();
    m_matProj = XMMatrixIdentity();

    return true;
}

void CN3Eng::Release()
{
    if (s_pd3dDeviceContext)
        s_pd3dDeviceContext->ClearState();

    m_pRenderState.reset();
    m_pShaderSystem.reset();
    m_pDepthStencilView.Reset();
    m_pRenderTargetView.Reset();
    m_pSwapChain.Reset();

    CN3Base::Release();
}

void CN3Eng::Clear(bool bClearColor, bool bClearDepth, bool bClearStencil)
{
    UINT clearFlags = 0;
    if (bClearColor) clearFlags |= D3D11_CLEAR_RENDER_TARGET;
    if (bClearDepth) clearFlags |= D3D11_CLEAR_DEPTH;
    if (bClearStencil) clearFlags |= D3D11_CLEAR_STENCIL;

    if (bClearColor)
        s_pd3dDeviceContext->ClearRenderTargetView(m_pRenderTargetView.Get(), DirectX::Colors::CornflowerBlue);
    if (bClearDepth || bClearStencil)
        s_pd3dDeviceContext->ClearDepthStencilView(m_pDepthStencilView.Get(), clearFlags, 1.0f, 0);
}

void CN3Eng::Present()
{
    m_pSwapChain->Present(1, 0);
}

void CN3Eng::SetViewPort(const D3D11_VIEWPORT& viewport)
{
    m_ViewPort = viewport;
    s_pd3dDeviceContext->RSSetViewports(1, &m_ViewPort);
}

void CN3Eng::SetWorldMatrix(const XMMATRIX& matrix)
{
    m_pShaderSystem->SetWorldMatrix(matrix);
}

void CN3Eng::SetViewMatrix(const XMMATRIX& matrix)
{
    m_matView = matrix;
    m_pShaderSystem->SetViewMatrix(matrix);
}

void CN3Eng::SetProjectionMatrix(const XMMATRIX& matrix)
{
    m_matProj = matrix;
    m_pShaderSystem->SetProjectionMatrix(matrix);
}
