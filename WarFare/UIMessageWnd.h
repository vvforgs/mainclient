#pragma once

#include "N3UIBase.h"
#include "GameDef.h"
#include "UIChat.h"

class CUIMessageWnd : public CN3UIBase  
{
protected:
	CN3UIString*	m_pChatOut;
	CN3UIScrollBar* m_pScrollbar;
	CN3UIBase*		m_pBtn_Fold;

	ChatList		m_ChatBuffer;
	ChatList		m_LineBuffer;
	
	int				m_iChatLineCount;
	RECT			m_rcChatOutRegion;
	CN3UIString**	m_ppUILines;

protected:
	void			SetTopLine(int iTopLine);
	void			AddLineBuffer(const std::string& szString, D3DCOLOR color);
	void			RecalcLineBuffer();
	void			CreateLines();

public:
	bool OnKeyPress(int iKey);
	BOOL	MoveOffset(int iOffsetX, int iOffsetY);
	bool	ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
	void	Release() override;
	bool	Load(HANDLE hFile) override;
	void	SetRegion(const RECT& Rect) override;

	void	AddMsg(const std::string& szString, D3DCOLOR color = 0xffffffff);

	CUIMessageWnd();
	virtual ~CUIMessageWnd();
};

class CUIMessageWnd2 : public CN3UIBase
{
protected:
	CN3UIBase* m_pBtn_Fold;
public:
	bool	ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
	void	Release() override;
	bool	Load(HANDLE hFile) override;

	CUIMessageWnd2();
};
