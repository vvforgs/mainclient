#pragma once

#include "N3UIBase.h"
#include <deque>

struct __ChatInfo
{
	std::string szChat;
	D3DCOLOR	color;

	__ChatInfo() {};
	__ChatInfo(const std::string& szChat_Arg, D3DCOLOR color_Arg) { szChat = szChat_Arg; color = color_Arg; }
};

typedef std::deque<__ChatInfo*>		ChatList;
typedef ChatList::iterator			ChatListItor;
typedef ChatList::reverse_iterator	ChatListReverseItor;
const int MAX_CHAT_LINES = 100;

class CUIChat : public CN3UIBase  
{
protected:
	ChatList		m_ChatBuffer;
	ChatList		m_LineBuffer;
	ChatList		m_ContinueMsg;
	int				m_iCurContinueMsg;

	CN3UIString*	m_pNoticeTitle;
	CN3UIString*	m_pChatOut;
	CN3UIScrollBar* m_pScrollbar;
	int				m_iChatLineCount;
	RECT			m_rcChatOutRegion;
	CN3UIString**	m_ppUILines;

	CN3UIEdit*		m_pEdit;
	std::string		m_szString;

	CN3UIBase*		m_pBtn_Normal;
	CN3UIBase*		m_pBtn_Private;
	CN3UIBase*		m_pBtn_PartyOrForce;
	CN3UIBase*		m_pBtn_KnightsOrGuild;
	CN3UIBase*		m_pBtn_Shout;
	CN3UIBase*		m_pBtn_Check;
	CN3UIBase*		m_pBtn_Fold;

	enum e_ChatMode	m_eChatMode;

	bool			m_bChatNormal;
	bool			m_bChatPrivate;
	bool			m_bChatClan;
	bool			m_bChatShout;
	bool			m_bChatParty;

	bool			m_bKillFocus;

protected:
	void			SetTopLine(int iTopLine);
	void			AddLineBuffer(const std::string& szString, D3DCOLOR color);
	void			RecalcLineBuffers();
	void			CreateLines();

public:
	void			SetNoticeTitle(const std::string& szString, D3DCOLOR color);
	void			ShowContinueMsg();
	void			DeleteContinueMsg();
	bool			OnKeyPress(int iKey) override;
	bool			GetEnableKillFocus() { return m_bKillFocus; }
	void			SetEnableKillFocus(bool bKillFocus) { m_bKillFocus = bKillFocus; }
	void			ChatListenEnable();
	void			ChangeChattingMode(e_ChatMode eCM);
	BOOL			MoveOffset(int iOffsetX, int iOffsetY) override;
	bool			ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
	void			Release() override;
	bool			Load(HANDLE hFile) override;
	void			SetRegion(const RECT& Rect) override;

	void				SetString(const std::string& szChat);
	void				SetCaretPos(int iPos);
	const std::string&	GetString() const {return m_szString;}
	void				AddChatMsg(e_ChatMode eCM, const std::string& szString, D3DCOLOR color = 0xffffffff);
	void				AddContinueMsg(e_ChatMode eCM, const std::string& szString, D3DCOLOR color = 0xffffffff);
	void				AdjustScroll();

	BOOL			IsChatMode();
	void			SetFocus();
	void			KillFocus();

	CUIChat();
	virtual ~CUIChat();
};


class CUIChat2 : public CN3UIBase
{
protected:
	CN3UIBase*		m_pBtn_Fold;

protected:
public:
	bool			ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
	void			Release() override;
	bool			Load(HANDLE hFile) override;

	CUIChat2();
};
