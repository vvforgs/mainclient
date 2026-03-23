#pragma once

#include "N3UIBase.h"
#include "N3UIButton.h"

#define TRADE_BBS_SELL		1
#define TRADE_BBS_BUY		2
#define TRADE_BBS_CANCEL	3

class CUITradeBBSSelector : public CN3UIBase 
{
protected:
	CN3UIButton*	m_pBtn_BBSSell;
	CN3UIButton*	m_pBtn_BBSBuy;
	CN3UIButton*	m_pBtn_BBSCancel;

public:
	void SetVisible(bool bVisible) override;
	bool OnKeyPress(int iChar) override;
	void MsgSend_OpenTradeBuyBBS();
	void MsgSend_OpenTradeSellBBS();
	bool Load(HANDLE hFile) override;
	bool ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;

	CUITradeBBSSelector();
	virtual ~CUITradeBBSSelector();
};
