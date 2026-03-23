#pragma once

#include "N3UIBase.h"

const int MAX_HELP_PAGE = 4;

class CUIHelp : public CN3UIBase  
{
public:
	CN3UIBase* m_pPages[MAX_HELP_PAGE];

	CN3UIBase* m_pBtn_Prev;
	CN3UIBase* m_pBtn_Next;
	CN3UIBase* m_pBtn_Close;

public:
	void SetVisible(bool bVisible) override;
	bool	OnKeyPress(int iKey) override;
	void	Release() override;
	bool	Load(HANDLE hFile) override;
	bool	ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;

	CUIHelp();
	virtual ~CUIHelp();
};
