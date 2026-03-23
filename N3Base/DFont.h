#pragma warning(disable:4786)

#if !defined(AFX_DFONT_H__B1A14901_0027_40BC_8A6C_7FC78DE38686__INCLUDED_)
#define AFX_DFONT_H__B1A14901_0027_40BC_8A6C_7FC78DE38686__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "N3Base.h"
#include <wrl/client.h>

#define D3DFONT_BOLD        0x0001
#define D3DFONT_ITALIC      0x0002
#define D3DFONT_3D		    0x0008

#define D3DFONT_CENTERED    0x0004

#define D3DFONT_TWOSIDED    0x0010
#define D3DFONT_FILTERED    0x0020

using Microsoft::WRL::ComPtr;

class CDFont : public CN3Base
{
public:
    CDFont(const std::string& szFontName, uint32_t dwHeight, uint32_t dwFlags=0L);
    virtual ~CDFont();

public:
    const std::string& GetFontName() { return m_szFontName; }
    uint32_t	GetFontHeight() const {return m_dwFontHeight;}
    int		GetFontHeightInLogicalUnit() const;
    SIZE	GetSize() const {return m_Size;}
    uint32_t	GetFontColor() const {return m_dwFontColor;}

protected:
    static HDC s_hDC;
    static int s_iInstanceCount;
    static HFONT s_hFontOld;

    std::string	m_szFontName;
    uint32_t		m_dwFontHeight;
    uint32_t		m_dwFontFlags;

    ComPtr<ID3D11Texture2D> m_pTexture;
    ComPtr<ID3D11ShaderResourceView> m_pTextureSRV;
    ComPtr<ID3D11Buffer> m_pVertexBuffer;
    ComPtr<ID3D11Buffer> m_pIndexBuffer;
    ComPtr<ID3D11InputLayout> m_pInputLayout;
    ComPtr<ID3D11VertexShader> m_pVertexShader;
    ComPtr<ID3D11PixelShader> m_pPixelShader;
    ComPtr<ID3D11BlendState> m_pBlendState;
    ComPtr<ID3D11SamplerState> m_pSamplerState;
    
    uint32_t		m_dwTexWidth;
    uint32_t		m_dwTexHeight;
    float		m_fTextScale;
    uint32_t		m_dwFontColor;
    uint32_t		m_dwVertexCount;
    uint32_t		m_dwIndexCount;
    SIZE		m_Size;
    POINT		m_PrevLeftTop;

public:
    virtual void Release();
    void Render2D(const int iFontHeight, const std::string& szText, const int iX, const int iY, const uint32_t dwColor, uint32_t dwFlags);
    void Render3D(const int iFontHeight, const std::string& szText, const uint32_t dwColor, float fDist, XMFLOAT4X4& mtxWorld, uint32_t dwFlags);
    HRESULT	SetFontColor(uint32_t dwColor);
    HRESULT InitDeviceObjects();
    HRESULT RestoreDeviceObjects();
    HRESULT InvalidateDeviceObjects();
    HRESULT DeleteDeviceObjects();

    HRESULT SetText(const std::string& szText, uint32_t dwFlags = 0L);
    HRESULT DrawText(FLOAT sx, FLOAT sy, uint32_t dwColor, uint32_t dwFlags, FLOAT fZ = 1.0f);
    HRESULT DrawText3D(uint32_t dwColor, uint32_t dwFlags);

    HRESULT	SetFont(const std::string& szFontName, uint32_t dwHeight, uint32_t dwFlags=0L);
    BOOL	GetTextExtent(const std::string& szString, int iStrLen, SIZE* pSize);

protected:
    void Make2DVertex(const int iFontHeight, const std::string& szText);
    void Make3DVertex(const int iFontHeight, const std::string& szText, uint32_t dwFlags);
    HRESULT CreateShaders();
    HRESULT CreateTexture();
};

#endif
