#pragma once

#include "GameDef.h"
#include "N3UIBase.h"
#include "N3UIButton.h"

#define WANT_PARTY			0
#define WANT_PARTY_MEMBER	1

class CUIPartyBBSSelector : public CN3UIBase  
{
protected:
	CN3UIButton*	m_pBtn_WantPartyMember;
	CN3UIButton*	m_pBtn_WantParty;

public:
	void MsgSend_PartyBBSKind(uint8_t byKind);
	bool Load(HANDLE hFile) override;
	bool ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;

	
	CUIPartyBBSSelector();
	virtual ~CUIPartyBBSSelector();
};
