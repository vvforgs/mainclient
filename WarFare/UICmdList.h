#pragma once

#include "N3UIBase.h"
#include "N3UIButton.h"
#include "N3UIList.h"
#include "N3UIEdit.h"

class CUICmdList : public CN3UIBase
{
protected:
	class CUICmdEdit*	m_pUICmdEdit;

	CN3UIButton*	m_pBtn_cancel;
	CN3UIList*		m_pList_CmdCat;
	CN3UIList*		m_pList_Cmds;

	bool		m_bOpenningNow;
	bool		m_bClosingNow;
	float		m_fMoveDelta;

	int			m_iRBtnDownOffs;

	enum iCmd
	{
		CMD_LIST_PRIVATE,	
		CMD_LIST_TRADE,	
		CMD_LIST_PARTY,
		CMD_LIST_CLAN,
		CMD_LIST_KNIGHTS,
		CMD_LIST_GUARDIAN,
		CMD_LIST_KING,
		CMD_LIST_GM
	};

	std::map<uint16_t, std::string> m_mapCmds;

public:
	bool OnKeyPress(int iKey) override;
	void Open();
	void OpenEdit();
	void Close();
	void SetVisible(bool bVisible);
	bool CreateCategoryList();
	bool UpdateCommandList(uint8_t cmd);
	bool ExecuteCommand(uint8_t cmdSel);

	bool ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
	void Tick() override;
	void Render() override;
	bool Load(HANDLE hFile) override;
	void Release() override;

	CUICmdList();
	virtual ~CUICmdList();
};
