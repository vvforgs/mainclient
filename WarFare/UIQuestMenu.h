#pragma once

#include "N3UIBase.h"
#include "PacketDef.h"

#define MAX_STRING_MENU	10

class CUIQuestMenu : public CN3UIBase
{
protected:
	class CN3UIString*		m_pTextTitle;
	class CN3UIString*		m_pTextSample;
	class CN3UIString*		m_pTextMenu[MAX_STRING_MENU];

	int m_iMenuCnt;

	CN3UIImage*  m_pTextMenuImg[MAX_STRING_MENU];
	CN3UIImage*  m_pTextMenuImgBk[MAX_STRING_MENU];
	CN3UIButton* m_pTextMenuBtn[MAX_STRING_MENU];

	CN3UIButton*    m_pBtnClose;
	CN3UIString*    m_pStrNpcName;
	CN3UIScrollBar* m_pScrollBar;
	CN3UIButton*    m_pBtnMenu;
	CN3UIImage*     m_pImageBtn;
	CN3UIImage*     m_pImageBottom;
	CN3UIImage*     m_pImageMenu;

public:
	void SetVisible(bool bVisible) override;
	bool OnKeyPress(int iKey) override;
	void MsgSend_SelectMenu(uint8_t index);
	bool ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
	void InitBase();
	bool Load(HANDLE hFile) override;
	void Open(Packet& pkt);

	CUIQuestMenu();
	virtual ~CUIQuestMenu();
};
