#pragma once

#include "N3UIBase.h"

class CUINationSelectDlg : public CN3UIBase  
{
public:
	CN3UIBase* m_pBtnKarus;
	CN3UIBase* m_pBtnElmorad;
	CN3UIBase* m_pBtnBack;
	class CGameProcNationSelect* m_pProcNationSelectRef;

public:
	bool	Load(HANDLE hFile) override;
	bool	ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;

	CUINationSelectDlg();
	virtual ~CUINationSelectDlg();
};
