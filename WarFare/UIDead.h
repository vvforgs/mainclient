#pragma once

#include "GameDef.h"
#include "N3UIBase.h"
#include "UIMessageBox.h"

class CUIDead : public CN3UIBase  
{
protected:
	class CN3UIString*		m_pTextAlive;
	class CN3UIString*		m_pTextTown;
	CUIMessageBox			m_MsgBox;
	bool					m_bProcessing;

public:
	void SetVisibleWithNoSound(bool bVisible, bool bWork = false, bool bReFocus = false) override;
	void SetVisible(bool bVisible);
	void MsgRecv_Revival(Packet& pkt);
	void MsgSend_Revival(uint8_t byType);
	void CallBackProc(int iID, uint32_t dwFlag);
	uint32_t MouseProc(uint32_t dwFlags, const POINT &ptCur, const POINT &ptOld) override;
	bool ReceiveMessage(CN3UIBase *pSender, uint32_t dwMsg) override;
	bool Load(HANDLE hFile) override;

	CUIDead();
	virtual ~CUIDead();
};
