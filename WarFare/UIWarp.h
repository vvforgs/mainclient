#pragma once

#include <string>
#include <list>
#include "N3UIBase.h"

struct __WarpInfo
{
	int iID;
	std::string szName;
	std::string szAgreement;
	int iZone;
	int iMaxUser;
	int iGold;
	__Vector3 vPos;
};

typedef std::list<__WarpInfo>::iterator it_WI;

class CUIWarp : public CN3UIBase  
{
protected:
	class CN3UIButton*		m_pBtn_Ok;
	class CN3UIButton*		m_pBtn_Cancel;
	
	class CN3UIList*		m_pList_Infos;
	class CN3UIString*		m_pText_Agreement;

	std::list<__WarpInfo> m_ListInfos;

public:
	bool OnKeyPress(int iKey) override;
	void SetVisible(bool bVisible) override;
	void Reset();
	CUIWarp();
	~CUIWarp() override;

	void	InfoAdd(const __WarpInfo& ZW);
	bool	InfoGetCur(__WarpInfo& ZW);
	void	UpdateList();
	void	UpdateAgreement();

	bool Load(HANDLE hFile) override;
	bool ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
};
