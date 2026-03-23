#include "stdafx.h"
#include "UITargetBar.h"

#include "N3UIProgress.h"
#include "N3UIString.h"

#include "resource.h"

CUITargetBar::CUITargetBar()
{
	m_pProgressHP = nullptr;
	m_pStringID = nullptr;
	m_fTimeSendPacketLast = 0;
}

CUITargetBar::~CUITargetBar()
{
}

void CUITargetBar::Release()
{
	CN3UIBase::Release();

	m_pProgressHP = nullptr;
	m_pStringID = nullptr;
	m_fTimeSendPacketLast = 0;
}

void CUITargetBar::UpdateHP(int iHP, int iHPMax, bool bUpdateImmediately)
{
	__ASSERT(iHPMax > 0, "Invalid Max HP");
	if(iHP < 0 || iHPMax <= 0) return;
	if(nullptr == m_pProgressHP) return;

	int iPercentage = iHP * 100 / iHPMax;

	if(bUpdateImmediately) m_pProgressHP->SetCurValue(iPercentage);
	else m_pProgressHP->SetCurValue(iPercentage, 0.5f, 50.0f);
}

bool CUITargetBar::SetIDString(const std::string& szID, D3DCOLOR crID)
{
	if(nullptr == m_pStringID) return false;

	m_pStringID->SetString(szID);
	m_pStringID->SetColor(crID);
	return true;
}

bool CUITargetBar::Load(HANDLE hFile)
{
	if(CN3UIBase::Load(hFile)==false) return false;

	CN3UIString* amountStr = new CN3UIString();
	amountStr->Init(this);

	m_pProgressHP = (CN3UIProgress*)GetChildByID("pro_target");	__ASSERT(m_pProgressHP, "NULL UI Component!!");
	m_pStringID = (CN3UIString*)GetChildByID("text_target");	__ASSERT(m_pStringID, "NULL UI Component!!");

	if(m_pProgressHP) m_pProgressHP->SetRange(0, 100);
	if(m_pStringID)
	{
		std::string szFontID; ::_LoadStringFromResource(IDS_FONT_ID, szFontID);

		uint32_t dwH = m_pStringID->GetFontHeight();
		m_pStringID->SetFont(szFontID, dwH, false, false);
	}

	CN3UIProgress* m_pProgressHP_poison = (CN3UIProgress*)GetChildByID("Progress_HP_slow");
	__ASSERT(m_pProgressHP_poison, "NULL UI Component!!");
	if (m_pProgressHP_poison) {
		m_pProgressHP_poison->SetRange(0, 100);
		m_pProgressHP_poison->SetVisible(false);
	}

	CN3UIProgress* m_pProgressHP_curse = (CN3UIProgress*)GetChildByID("Progress_HP_drop");
	__ASSERT(m_pProgressHP_curse, "NULL UI Component!!");
	if (m_pProgressHP_curse) {
		m_pProgressHP_curse->SetRange(0, 100);
		m_pProgressHP_curse->SetVisible(false);
	}

	CN3UIProgress* m_pProgressHP_lasting = (CN3UIProgress*)GetChildByID("Progress_HP_lasting");
	__ASSERT(m_pProgressHP_lasting, "NULL UI Component!!");
	if (m_pProgressHP_lasting) {
		m_pProgressHP_lasting->SetRange(0, 100);
		m_pProgressHP_lasting->SetVisible(false);
	}

	return true;
}
