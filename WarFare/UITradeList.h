#pragma once

#include "GameDef.h"

#include "N3UIBase.h"
#include "N3UIButton.h"

class CUITradeList : public CN3UIBase  
{
	CN3UIString*		m_pStr_List[9];
	std::string			m_sStr[40];
	CN3UIScrollBar*		m_pScrollbar;

public:
	CUITradeList();
	virtual ~CUITradeList();

	void Release() override;

	bool Load(HANDLE hFile) override;
	bool ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;

	void Open(int iIDTarget = -1);
	void Close();

	void SetTopLine(int iTopLine);
};
