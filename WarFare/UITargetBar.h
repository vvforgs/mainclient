#pragma once

#include "N3UIBase.h"

class CUITargetBar : public CN3UIBase
{
public:
	class CN3UIProgress*	m_pProgressHP;
	class CN3UIString*		m_pStringID;
	float m_fTimeSendPacketLast;

public:
	void	UpdateHP(int iHP, int iMaxHP, bool bUpdateImmediately);
	bool	SetIDString(const std::string& szID, D3DCOLOR crID);

	bool	Load(HANDLE hFile) override;
	void	Release() override;
	CUITargetBar();
	virtual ~CUITargetBar();
};
