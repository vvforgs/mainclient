#if !defined(AFX_N3UISTRING_H__E3559B01_72AE_4651_804D_B96D22738ED8__INCLUDED_)
#define AFX_N3UISTRING_H__E3559B01_72AE_4651_804D_B96D22738ED8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <string>
#include <vector>
#include "N3UIBase.h"
#include "DFont.h"
#include <DirectXMath.h>

using namespace DirectX;

class CDFont;
class CN3UIString : public CN3UIBase  
{
	friend class CN3UIEdit;
#ifdef _N3TOOL
    friend class CPropertyView;
#endif

protected:
    CDFont*			m_pDFont;
    POINT			m_ptDrawPos;
    std::string 	m_szString;
    XMFLOAT4		m_Color;
    int				m_iLineCount;
    std::vector<int>	m_NewLineIndices;
    int				m_iStartLine;

public:
    CN3UIString();
    virtual ~CN3UIString();

public:
    void				SetColor(const XMFLOAT4& color) { m_Color = color; }
    void				SetColor(uint32_t color) { 
        m_Color.x = ((color >> 16) & 0xFF) / 255.0f;
        m_Color.y = ((color >> 8) & 0xFF) / 255.0f;
        m_Color.z = (color & 0xFF) / 255.0f;
        m_Color.w = ((color >> 24) & 0xFF) / 255.0f;
    }
    const XMFLOAT4&	GetColor() const { return m_Color; }
    const std::string&	GetString() { return m_szString; }
    int					GetLineCount() const {return m_iLineCount;}
    int					GetStartLine() const {return m_iStartLine;}
    int					GetStringRealWidth(int iNum);
    int					GetStringRealWidth(std::string& szText);

    virtual	uint32_t	MouseProc(uint32_t dwFlags, const POINT& ptCur, const POINT& ptOld);
    virtual void	Render();
    virtual void	Release();	
    virtual void	Init(CN3UIBase* pParent);
    virtual BOOL	MoveOffset(int iOffsetX, int iOffsetY);
    virtual bool	Load(HANDLE hFile);
    void			ClearOnlyStringBuffer() { m_szString = ""; }
    void			SetStartLine(int iLine);

    virtual void	operator = (const CN3UIString& other);

#ifdef _N3TOOL
    virtual bool	Save(HANDLE hFile);
    virtual void	ChangeFont(const std::string& szFont);
#endif
	
    virtual void	SetRegion(const RECT& Rect);
    virtual void	SetStyle(uint32_t dwStyle);
    virtual void	SetStyle(uint32_t dwType, uint32_t dwStyleEx);

    virtual void	SetString(const std::string& szString);
    virtual void	SetStringAsInt(int iVal);
    void			SetString_NoWordWrap(const std::string& szString);
    virtual void	SetFont(const std::string& szFontName, uint32_t dwHeight, BOOL bBold, BOOL bItalic);
    BOOL			GetTextExtent(const std::string& szString, int iStrLen, SIZE* pSize )
    {
        if (m_pDFont) return m_pDFont->GetTextExtent(szString, iStrLen, pSize);
        return FALSE;
    }
    const XMFLOAT4&	GetFontColor() const {if (m_pDFont) { static XMFLOAT4 color; uint32_t c = m_pDFont->GetFontColor(); color.x = ((c >> 16) & 0xFF) / 255.0f; color.y = ((c >> 8) & 0xFF) / 255.0f; color.z = (c & 0xFF) / 255.0f; color.w = ((c >> 24) & 0xFF) / 255.0f; return color; } return s_Color; }
    const std::string&	GetFontName() const {if (m_pDFont) return m_pDFont->GetFontName(); return s_szStringTmp;} 
    uint32_t			GetFontHeight() const {if (m_pDFont) return m_pDFont->GetFontHeight(); return 0;} 
    uint32_t			GetFontFlags() const { return 0; }
protected:
    void				WordWrap();

    static XMFLOAT4 s_Color;
    static std::string s_szStringTmp;
};

#endif
