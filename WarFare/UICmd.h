#pragma once

#include "N3UIBase.h"

class CUICmd : public CN3UIBase  
{
public:
	CN3UIBase*	m_pBtn_Exit;
	CN3UIBase*	m_pBtn_Act;
	CN3UIBase*	m_pBtn_Act_Walk;
	CN3UIBase*	m_pBtn_Act_Run;
	CN3UIBase*	m_pBtn_Act_Stop;
	CN3UIBase*	m_pBtn_Act_Attack;
	
	CN3UIBase*	m_pBtn_Act_StandUp;
	CN3UIBase*	m_pBtn_Act_SitDown;

	CN3UIBase*	m_pBtn_Camera;
	CN3UIBase*	m_pBtn_Inventory;
	CN3UIBase*	m_pBtn_Party_Invite;
	CN3UIBase*	m_pBtn_Party_Disband;
	CN3UIBase*  m_pBtn_CmdList;
	CN3UIBase*	m_pBtn_Quest;
	CN3UIBase*	m_pBtn_Character;
	CN3UIBase*	m_pBtn_Skill;
	CN3UIBase*	m_pBtn_Belong;
	CN3UIBase*	m_pBtn_Map;

public:
	bool OnKeyPress(int iKey) override;

	bool	Load(HANDLE hFile) override;
	bool	ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
	void	UpdatePartyButtons(bool bIAmLeader, bool bIAmMemberOfParty, int iMemberIndex, const class CPlayerBase* pTarget);

	CUICmd();
	virtual ~CUICmd();
};
