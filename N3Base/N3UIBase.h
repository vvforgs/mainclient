#if !defined(AFX_N3UI_H__5F1578F8_8476_4647_8C53_E22A5F6184FE__INCLUDED_)
#define AFX_N3UI_H__5F1578F8_8476_4647_8C53_E22A5F6184FE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable : 4786)

#include "N3BaseFileAccess.h"
#include "N3UIDef.h"
#include <list>
#include <set>
#include <string>
#include <d3d11.h>
#include <wrl/client.h>
#include <DirectXMath.h>

using Microsoft::WRL::ComPtr;
using namespace DirectX;

#define N3_VERIFY_UI_COMPONENT(varName, lookupResult) \
	varName = lookupResult; \
	__ASSERT(varName != nullptr, "NULL UI Component!!!")

class CN3UIBase;

typedef std::list<CN3UIBase*>			UIList;
typedef UIList::iterator				UIListItor;
typedef UIList::const_iterator			UIListItorConst;
typedef UIList::reverse_iterator		UIListReverseItor;

class CN3UIImage;
class CN3UIString;
class CN3UIButton;
class CN3UIStatic;
class CN3UIProgress;
class CN3UITrackBar;
class CN3UIScrollBar;
class CN3UIEdit;
class CN3UITooltip;
class CN3UIArea;
class CN3SndObj;
class CN3UIList;

struct UIVertex
{
    XMFLOAT3 Position;
    XMFLOAT2 TexCoord;
    XMFLOAT4 Color;
};

class CN3UIBase : public CN3BaseFileAccess
{
#ifdef _N3TOOL
friend class CN3UIBase;
friend class CHierarchyView;
friend class CPropertyView;
friend class CUIEView;
#endif

protected:
    ComPtr<ID3D11Buffer> m_pVertexBuffer;
    ComPtr<ID3D11Buffer> m_pIndexBuffer;
    ComPtr<ID3D11Buffer> m_pConstantBuffer;
    ComPtr<ID3D11InputLayout> m_pInputLayout;
    ComPtr<ID3D11ShaderResourceView> m_pTextureRV;
    ComPtr<ID3D11SamplerState> m_pSamplerState;

    std::vector<UIVertex> m_Vertices;
    std::vector<uint16_t> m_Indices;
    bool m_bNeedUpdate;

    virtual bool CreateD3D11Resources();
    virtual void ReleaseD3D11Resources();
    virtual void UpdateBuffers();

public:
    CN3UIBase();
    virtual ~CN3UIBase();

    virtual bool CreateVertexBuffer();
    virtual bool CreateIndexBuffer();
    virtual bool CreateConstantBuffer();
    virtual bool CreateInputLayout();
    virtual bool CreateTextureResources();
    virtual bool CreateSamplerState();

public:
    void			PrintChildIDs(void);
    eUI_TYPE		UIType() const { return m_eType; }
    eUI_STATE 		GetState() const { return m_eState; }
    bool			IsVisible()	const { return m_bVisible; }
    RECT			GetRegion() const { return m_rcRegion; }
    void			SetMoveRect(const RECT& Rect) { m_rcMovable = Rect; }
    RECT			GetMoveRect() { return m_rcMovable; }
    void			SetReserved(uint32_t dwReserved) {m_dwReserved = dwReserved;}
    uint32_t		GetReserved() const {return m_dwReserved;}
    CN3UIBase*		GetParent() const {return m_pParent;}
    static CN3UIEdit*	GetFocusedEdit() {return s_pFocusedEdit;}
    static CN3UITooltip*	GetTooltipCtrl() {return s_pTooltipCtrl;}
    uint32_t		GetStyle()	{return m_dwStyle;}

    void			SetUIType(eUI_TYPE eUIType) { m_eType = eUIType; }

public:	
    bool			IsIn(int x, int y);
    void			AddChild(CN3UIBase* pChild) { m_Children.push_front(pChild); }
    void			RemoveChild(CN3UIBase* pChild);
    void			SetParent(CN3UIBase* pParent);
    int				GetWidth() { return m_rcRegion.right - m_rcRegion.left; }
    int				GetHeight() { return m_rcRegion.bottom - m_rcRegion.top; }
    POINT			GetPos() const;
    virtual void	SetPos(int x, int y);
    void			SetPosCenter();
    CN3UIBase*		GetChildByID(const std::string& szID);

    virtual void	SetRegion(const RECT& pRect) { m_rcRegion = pRect; }
    virtual BOOL	MoveOffset(int iOffsetX, int iOffsetY);
    virtual void	SetSize(int iWidth, int iHeight);
    virtual void	SetState(eUI_STATE eState) { m_eState = eState; }
    virtual void	SetStyle(uint32_t dwStyle) {m_dwStyle = dwStyle;}
    virtual void	SetVisible(bool bVisible);

    virtual void	SetVisibleWithNoSound(bool bVisible, bool bWork = false, bool bReFocus = false);

    virtual void	CallBackProc(int iID, uint32_t dwFlag);
    virtual void	ShowWindow(int iID = -1, CN3UIBase* pParent = NULL);
    virtual bool	Load(HANDLE hFile);
    virtual bool	ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg);
    virtual uint32_t	MouseProc(uint32_t dwFlags, const POINT& ptCur, const POINT& ptOld);
    virtual void	Tick();
    virtual void	Render();
    virtual void	Release();
    virtual void	Init(CN3UIBase* pParent);
    virtual bool	OnKeyPress(int iKey) { return false; }
    virtual bool	OnKeyPressed(int iKey) { return false; }
    virtual bool	OnMouseWheelEvent(short delta) { return false; }

    static	bool	EnableTooltip(const std::string& szFN);
    static	void	DestroyTooltip();

    int				GetChildrenCount() { return m_Children.size(); }
    CN3UIBase*		GetChildByIndex(size_t iIndex)
    {
        if (iIndex >= m_Children.size()) return NULL;
        auto it = m_Children.begin();
        std::advance(it, iIndex);
        return *it;
    }
    virtual void	operator = (const CN3UIBase& other);

protected:

#ifdef _N3TOOL
public:
    virtual bool	Save(HANDLE hFile);
    virtual void	ChangeImagePath(const std::string& szPathOld, const std::string& szPathNew);
    virtual void	ChangeFont(const std::string& szFont);
    virtual void	GatherImageFileName(std::set<std::string>& setImgFile);
    
    void			ResizeAutomaticalyByChild();
    int				IsMyChild(CN3UIBase* pUI);
    bool			SwapChild(CN3UIBase* pChild1, CN3UIBase* pChild2);
    
    bool			MoveToLower(CN3UIBase* pChild);
    bool			MoveToUpper(CN3UIBase* pChild);
    bool			MoveToLowest(CN3UIBase* pChild);
    bool			MoveToHighest(CN3UIBase* pChild);
    
    void			ArrangeZOrder();
    RECT			GetMoveRect() const {return m_rcMovable;}
    void			SetSndOpen(const std::string& strFileName);
    void			SetSndClose(const std::string& strFileName);
    std::string		GetSndFName_OpenUI() const;
    std::string		GetSndFName_CloseUI() const;

    virtual bool	ReplaceAllTextures(const std::string& strFind, const std::string& strReplace);
#endif

    static std::string	s_szStringTmp;
    int			m_iChildID;
    CN3UIBase*	m_pParent;
    UIList		m_Children;
    eUI_TYPE	m_eType;
    eUI_STATE	m_eState;
    uint32_t	m_dwStyle;
    uint32_t	m_dwReserved;
    RECT		m_rcRegion;
    RECT		m_rcMovable;
    bool		m_bVisible;
    CN3SndObj*	m_pSnd_OpenUI;
    CN3SndObj*	m_pSnd_CloseUI;
    static CN3UIEdit*	s_pFocusedEdit;

public:
    std::string m_szID;
    std::string	m_szToolTip;
    void		SetID(LPCTSTR pszID) { 
#ifdef UNICODE
        if(pszID) { int len = WideCharToMultiByte(CP_ACP, 0, pszID, -1, NULL, 0, NULL, NULL); std::string str(len-1, 0); WideCharToMultiByte(CP_ACP, 0, pszID, -1, &str[0], len, NULL, NULL); m_szID = str; }
#else
        m_szID = pszID; 
#endif
    }
    const std::string GetID() const {return m_szID;}
    void		SetTooltipText(LPCTSTR pszTT) { 
#ifdef UNICODE
        if(pszTT) { int len = WideCharToMultiByte(CP_ACP, 0, pszTT, -1, NULL, 0, NULL, NULL); std::string str(len-1, 0); WideCharToMultiByte(CP_ACP, 0, pszTT, -1, &str[0], len, NULL, NULL); m_szToolTip = str; }
#else
        m_szToolTip = pszTT; 
#endif
    }

    static CN3UITooltip*	s_pTooltipCtrl;
    
    CN3UIBase*	m_pChildUI;
    CN3UIBase*	m_pParentUI;
};

#endif
