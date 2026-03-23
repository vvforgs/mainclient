#pragma once

#include "N3UIBase.h"
#include <list>
#include <string>

typedef std::list<std::string>::iterator it_String;

class CUINotice : public CN3UIBase  
{
public:
	class CN3UIString*		m_pText_Notice;
	class CN3UIScrollBar*	m_pScrollBar;
	class CN3UIButton*		m_pBtn_OK;

	std::list<std::string>	m_Texts;

public:
	void RemoveNotice();
	void SetVisible(bool bVisible) override;
	bool OnKeyPress(int iKey);
	void GenerateText();
	void Release() override;

	bool Load(HANDLE hFile) override;
	bool ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;

	CUINotice();
	virtual ~CUINotice();
};
