#pragma once

#include "GameDef.h"
#include "N3UIBase.h"
#include "UIPointInitDlg.h"

class CUINPCChangeEvent : public CN3UIBase  
{
	CN3UIButton*	m_pBtn_Change;
	CN3UIButton*	m_pBtn_Repoint0;
	CN3UIButton*	m_pBtn_Repoint1;
	CN3UIButton*	m_pBtn_Close;

	CUIPointInitDlg*	m_pDlg;
	bool			m_bSendedAllPoint;

	void ClassChange();
	void PointChangePriceQuery(bool bAllPoint);

public:
	void ReceivePriceFromServer(int iGold);
	void Open();
	void Close();
	void SetVisible(bool bVisible) override;
	bool OnKeyPress(int iKey);
	void Release() override;

	bool Load(HANDLE hFile) override;
	bool ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;

	CUINPCChangeEvent();
	virtual ~CUINPCChangeEvent();
};
