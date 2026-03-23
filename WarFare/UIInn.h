#pragma once

#include "GameDef.h"
#include "N3UIBase.h"

class CUIInn : public CN3UIBase  
{	
public:
	bool OnKeyPress(int iChar) override;
	void SetVisible(bool bVisible) override;
	void Message(int iMessageID);

	void MsgSend_OpenWareHouse();

	CUIInn();
	virtual ~CUIInn();

	bool ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
};
