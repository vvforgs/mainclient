#pragma once

#include "GameDef.h"

#include "N3UIBase.h"
#include "N3UIButton.h"
#include "N3UIString.h"

enum e_NpcEvent	{ NPC_EVENT_ITEM_TRADE = 0, NPC_EVENT_TRADE_REPAIR = 1, NPC_EVENT_KNIGHTS = 2 };

class CUINPCEvent   : public CN3UIBase  
{
	int					m_iTradeID;
	int					m_iIDTarget;
	CN3UIButton*		m_pBtn_Repair;
	CN3UIString*		m_pText_Repair;
	CN3UIString*		m_pText_Title;

public:
	void SetVisible(bool bVisible) override;
	bool OnKeyPress(int iKey);
	void Release() override;

	CUINPCEvent();
	virtual ~CUINPCEvent();

	bool Load(HANDLE hFile) override;
	bool ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;

	void Open(e_NpcEvent eNpcEvent, int iTradeId = -1, int iIDTarget = -1);
	void Close();
};
