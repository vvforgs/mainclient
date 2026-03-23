#pragma once

#include "GameDef.h"

#include "N3UIBase.h"
#include "N3UIButton.h"
#include "N3UIString.h"

class CUIPointInitDlg : public CN3UIBase
{
	CN3UIButton*		m_pBtn_Ok;
	CN3UIButton*		m_pBtn_Cancel;

	CN3UIString*		m_pText_NeedGold;
	bool				m_bAllpoint;

public:
	void	InitDlg(bool bAllpoint, int iGold);
	bool	OnKeyPress(int iKey) override;
	void	Release();
	bool	Load(HANDLE hFile) override;
	bool	ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
	void	Close();

	void	PushOkButton();

	CUIPointInitDlg();
	virtual ~CUIPointInitDlg();
};
