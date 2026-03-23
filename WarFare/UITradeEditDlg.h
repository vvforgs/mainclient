#pragma once

#include "N3UIBase.h"
#include "N3UIArea.h"
#include "N3UIImage.h"
#include "GameProcedure.h"

#include "GameDef.h"

class CGameProcMain;

class CUITradeEditDlg : public CN3UIBase  
{
public:
	CSubProcPerTrade*	m_pSubProcPerTrade;
	CN3UIArea*			m_pArea;
	CN3UIImage*			m_pImageOfIcon;

public:
	CUITradeEditDlg();
	virtual ~CUITradeEditDlg();

	int					GetQuantity();
	void				SetQuantity(int iQuantity);

	void				Release() override;
	bool				ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;

	void				Open(bool bCountGold);
	void				Close();
};
