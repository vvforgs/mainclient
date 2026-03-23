#pragma once

#include "GameDef.h"
#include "PacketDef.h"
#include "N3UIBase.h"
#include <list>

typedef std::list<__InfoPartyBBS>::iterator it_PartyBBS;

class CUIPartyBBS : public CN3UIBase
{
protected:
	class CN3UIButton*		m_pBtn_PageUp;
	class CN3UIButton*		m_pBtn_PageDown;
	class CN3UIButton*		m_pBtn_Refresh;

	class CN3UIButton*		m_pBtn_Close;
	class CN3UIButton*		m_pBtn_Register;
	class CN3UIButton*		m_pBtn_RegisterCancel;
	class CN3UIButton*		m_pBtn_Whisper;
	class CN3UIButton*		m_pBtn_Party;

	class CN3UIString*		m_pText_Page;
	class CN3UIString*		m_pText[69];

	std::list<__InfoPartyBBS>	m_Datas;
	int			m_iCurPage;
	int			m_iMaxPage;
	int			m_iCurIndex;
	bool		m_bProcessing;
	float		m_fTime;

public:
	bool OnKeyPress(int iKey) override;
	void SetVisible(bool bVisible) override;
	void RequestParty();
	void RequestWhisper();
	void SetStringColor(int iIndex, uint32_t dwColor);
	void RenderSelectContent();
	void Render() override;
	void SetContentString(int iIndex, std::string szID, int iLevel, std::string szClass);
	void ResetContent();
	void MsgSend_Register();
	void MsgSend_RegisterCancel();
	void MsgSend_RefreshData(int iCurPage);

	void MsgRecv_RefreshData(Packet& pkt);

	void PartyStringSet(uint8_t byType);
	void RefreshPage();
	bool Load(HANDLE hFile) override;
	bool ReceiveMessage(class CN3UIBase* pSender, uint32_t dwMsg) override;
	bool SelectedString(CN3UIBase* pSender, int& iID);


	CUIPartyBBS();
	virtual ~CUIPartyBBS();
};
