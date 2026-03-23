#pragma once

#include "N3UIBase.h"
#include "GameProcCharacterSelect.h"

class CGameProcedure;

class CUICharacterSelect : public CN3UIBase
{
protected:
	CN3UIBase* m_pBtnLeft;
	CN3UIBase* m_pBtnRight;
	CN3UIBase* m_pBtnExit;
	CN3UIBase* m_pBtnDelete;

public:
	uint32_t MouseProc(uint32_t dwFlags, const POINT& ptCur, const POINT& ptOld) override;
	bool OnKeyPress(int iKey) override;
	CUICharacterSelect();
	virtual ~CUICharacterSelect();

	void	Release() override;
	bool	Load(HANDLE hFile) override;
	void	Tick() override;
	bool	ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;

	void	DisplayChrInfo(__CharacterSelectInfo* pCSInfo);
	void	DontDisplayInfo();
};
