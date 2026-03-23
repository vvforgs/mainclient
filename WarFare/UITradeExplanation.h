#pragma once

#include "GameDef.h"
#include "PacketDef.h"
#include "N3UIBase.h"

class CUITradeExplanation : public CN3UIBase  
{
protected:
	class CN3UIButton*		m_pBtn_PageUp;
	class CN3UIButton*		m_pBtn_PageDown;
	class CN3UIButton*		m_pBtn_Close;
	class CN3UIString*		m_pText_Explanation;

	std::string m_szExplanation;
	int			m_iCurSel;
public:
	bool OnKeyPress(int iKey) override;
	bool Load(HANDLE hFile) override;
	bool ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
	void SetExplanation(int iCurSel, std::string szExplanation);

	CUITradeExplanation();
	virtual ~CUITradeExplanation();
};
