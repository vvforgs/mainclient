#pragma once

#include <d3d11.h>
#include <DirectXMath.h>
#include "N3Base.h"

class CN3Eng : public CN3Base
{
protected:
    static CN3Eng* s_pEng;

    IDXGISwapChain* m_pSwapChain;
    ID3D11RenderTargetView* m_pRenderTargetView;
    ID3D11DepthStencilView* m_pDepthStencilView;

    HWND m_hWnd;
    RECT m_rcWindow;
    D3D11_VIEWPORT m_ViewPort;

    bool m_bFullScreen;
    DXGI_FORMAT m_BackBufferFormat;
    int m_nModeActive;
    bool m_bDeviceLost;

public:
    static CN3Eng* GetInstance() { return s_pEng; }

    ID3D11Device* GetDevice() { return s_pd3dDevice.Get(); }
    ID3D11DeviceContext* GetDeviceContext() { return s_pd3dDeviceContext.Get(); }
    IDXGISwapChain* GetSwapChain() { return m_pSwapChain; }
    ID3D11RenderTargetView* GetRenderTargetView() { return m_pRenderTargetView; }
    ID3D11DepthStencilView* GetDepthStencilView() { return m_pDepthStencilView; }

    bool Init(HWND hWnd, int nWidth, int nHeight, bool bFullScreen);
    void Release();
    void Present();
    bool Reset();
    bool RestoreDeviceObjects();
    bool InvalidateDeviceObjects();
    bool CreateDeviceAndSwapChain();
    bool CreateRenderTargetAndDepthStencil();
    void SetViewPort(const D3D11_VIEWPORT& viewport);

    bool IsDeviceLost() const { return m_bDeviceLost; }
    void SetDeviceLost(bool bLost) { m_bDeviceLost = bLost; }

    bool ResizeWindow(int nWidth, int nHeight);
    void SetDefaultRenderTarget();
    void Clear(bool bClearColor = true, bool bClearDepth = true, bool bClearStencil = true);

    void SetFullScreen(bool bFullScreen);
    bool GetFullScreen() const { return m_bFullScreen; }

    CN3Eng();
    virtual ~CN3Eng();
};
