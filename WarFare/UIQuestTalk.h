#pragma once

#include "N3UIBase.h"
#include "PacketDef.h"

#define MAX_STRING_TALK		10

class CUIQuestTalk : public CN3UIBase
{
protected:
	class CN3UIString*		m_pTextTalk;
	class CN3UIButton*		m_pBtnOk;

	std::string				m_szTalk[MAX_STRING_TALK];
	int						m_iNumTalk;
	int						m_iCurTalk;

public:
	void SetVisible(bool bVisible) override;
	bool OnKeyPress(int iKey) override;
	bool Load(HANDLE hFile) override;
	bool ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
	void Open(Packet& pkt);
	CUIQuestTalk();
	virtual ~CUIQuestTalk();
};
