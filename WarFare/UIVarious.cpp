#include "stdafx.h"
#include "resource.h"
#include "UIVarious.h"
#include "GameProcMain.h"
#include "PlayerMySelf.h"
#include "PlayerOtherMgr.h"
#include "PacketDef.h"
#include "APISocket.h"

#include "N3UIString.h"
#include "N3UIImage.h"
#include "N3UIButton.h"
#include "N3UIList.h"
#include "N3SndObj.h"

#include "UIManager.h"
#include "UIInventory.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CUIState::CUIState()
{
	m_pText_ID = nullptr;
	m_pText_Level = nullptr;
	m_pText_RealmPoint = nullptr;

	m_pText_Class = nullptr;
	m_pText_Race = nullptr;
	m_pText_Nation = nullptr;

	m_pText_HP = nullptr;
	m_pText_MP = nullptr;
	m_pText_Exp = nullptr;
	m_pText_AP = nullptr;
	m_pText_GP = nullptr;
	m_pText_Weight = nullptr;

	
	m_pText_BonusPoint = nullptr;

	m_pBtn_Strength = nullptr;
	m_pBtn_Stamina = nullptr;
	m_pBtn_Dexterity = nullptr;
	m_pBtn_MagicAttak = nullptr;
	m_pBtn_Intelligence = nullptr;

	m_pText_Strength = nullptr;
	m_pText_Stamina = nullptr;
	m_pText_Dexterity = nullptr;
	m_pText_MagicAttak = nullptr;
	m_pText_Intelligence = nullptr;

	m_pText_RegistFire = nullptr;
	m_pText_RegistMagic = nullptr;
	m_pText_RegistIce = nullptr;
	m_pText_RegistCurse = nullptr;
	m_pText_RegistLight = nullptr;
	m_pText_RegistPoison = nullptr;

	m_pImg_Str = nullptr;
	m_pImg_Sta = nullptr;
	m_pImg_Dex = nullptr;
	m_pImg_Int = nullptr;
	m_pImg_MAP = nullptr;
}

CUIState::~CUIState()
{
}

void CUIState::Release()
{
	CN3UIBase::Release();

	m_pText_ID = nullptr;
	m_pText_Level = nullptr;
	m_pText_RealmPoint = nullptr;

	m_pText_Class = nullptr;
	m_pText_Race = nullptr;
	m_pText_Nation = nullptr;

	m_pText_HP = nullptr;
	m_pText_MP = nullptr;
	m_pText_Exp = nullptr;
	m_pText_AP = nullptr;
	m_pText_GP = nullptr;
	m_pText_Weight = nullptr;

	
	m_pText_BonusPoint = nullptr;

	m_pBtn_Strength = nullptr;
	m_pBtn_Stamina = nullptr;
	m_pBtn_Dexterity = nullptr;
	m_pBtn_MagicAttak = nullptr;
	m_pBtn_Intelligence = nullptr;

	m_pText_Strength = nullptr;
	m_pText_Stamina = nullptr;
	m_pText_Dexterity = nullptr;
	m_pText_MagicAttak = nullptr;
	m_pText_Intelligence = nullptr;

	m_pText_RegistFire = nullptr;
	m_pText_RegistMagic = nullptr;
	m_pText_RegistIce = nullptr;
	m_pText_RegistCurse = nullptr;
	m_pText_RegistLight = nullptr;
	m_pText_RegistPoison = nullptr;

	m_pImg_Str = nullptr;
	m_pImg_Sta = nullptr;
	m_pImg_Dex = nullptr;
	m_pImg_Int = nullptr;
	m_pImg_MAP = nullptr;
}

bool CUIState::Load(HANDLE hFile)
{
	if(CN3UIBase::Load(hFile)==false) return false;

	m_pText_ID			= (CN3UIString*)GetChildByID("Text_ID");			__ASSERT(m_pText_ID	, "NULL UI Component!!");
	m_pText_Level		= (CN3UIString*)GetChildByID("Text_Level");			__ASSERT(m_pText_Level	, "NULL UI Component!!");
	m_pText_RealmPoint	= (CN3UIString*)GetChildByID("Text_RealmPoint");	__ASSERT(m_pText_RealmPoint, "NULL UI Component!!");

	m_pText_Class		= (CN3UIString*)GetChildByID("Text_Class");		__ASSERT(m_pText_Class	, "NULL UI Component!!");
	m_pText_Race		= (CN3UIString*)GetChildByID("Text_Race");		__ASSERT(m_pText_Race		, "NULL UI Component!!");
	m_pText_Nation		= (CN3UIString*)GetChildByID("Text_Nation");	__ASSERT(m_pText_Nation	, "NULL UI Component!!");

	m_pText_HP			= (CN3UIString*)GetChildByID("Text_HP");		__ASSERT(m_pText_HP		, "NULL UI Component!!");
	m_pText_MP			= (CN3UIString*)GetChildByID("Text_MP");		__ASSERT(m_pText_MP		, "NULL UI Component!!");
	m_pText_Exp			= (CN3UIString*)GetChildByID("Text_Exp");		__ASSERT(m_pText_Exp		, "NULL UI Component!!");
	m_pText_AP			= (CN3UIString*)GetChildByID("Text_AP");		__ASSERT(m_pText_AP		, "NULL UI Component!!");
	m_pText_GP			= (CN3UIString*)GetChildByID("Text_GP");		__ASSERT(m_pText_GP		, "NULL UI Component!!");
	m_pText_Weight		= (CN3UIString*)GetChildByID("Text_Weight");	__ASSERT(m_pText_Weight	, "NULL UI Component!!");

	m_pText_BonusPoint		= (CN3UIString*)GetChildByID("Text_BonusPoint"); __ASSERT(m_pText_BonusPoint	, "NULL UI Component!!");

	m_pBtn_Strength		= (CN3UIButton*)GetChildByID("Btn_Strength");		__ASSERT(m_pBtn_Strength	, "NULL UI Component!!");
	m_pBtn_Stamina		= (CN3UIButton*)GetChildByID("Btn_Stamina");		__ASSERT(m_pBtn_Stamina	, "NULL UI Component!!");
	m_pBtn_Dexterity	= (CN3UIButton*)GetChildByID("Btn_Dexterity");		__ASSERT(m_pBtn_Dexterity	, "NULL UI Component!!");
	m_pBtn_MagicAttak	= (CN3UIButton*)GetChildByID("Btn_MagicAttack");	__ASSERT(m_pBtn_MagicAttak	, "NULL UI Component!!");
	m_pBtn_Intelligence	= (CN3UIButton*)GetChildByID("Btn_Intelligence");	__ASSERT(m_pBtn_Intelligence, "NULL UI Component!!");

	m_pText_Strength	= (CN3UIString*)GetChildByID("Text_Strength");		__ASSERT(m_pText_Strength	, "NULL UI Component!!");
	m_pText_Stamina		= (CN3UIString*)GetChildByID("Text_Stamina");		__ASSERT(m_pText_Stamina	, "NULL UI Component!!");
	m_pText_Dexterity	= (CN3UIString*)GetChildByID("Text_Dexterity");		__ASSERT(m_pText_Dexterity, "NULL UI Component!!");
	m_pText_MagicAttak	= (CN3UIString*)GetChildByID("Text_MagicAttack");	__ASSERT(m_pText_MagicAttak, "NULL UI Component!!");
	m_pText_Intelligence = (CN3UIString*)GetChildByID("Text_Intelligence");	__ASSERT(m_pText_Intelligence, "NULL UI Component!!");

	m_pText_RegistFire	= (CN3UIString*)GetChildByID("Text_RegistFire");	__ASSERT(m_pText_RegistFire, "NULL UI Component!!");
	m_pText_RegistMagic	= (CN3UIString*)GetChildByID("Text_RegistMagic");	__ASSERT(m_pText_RegistMagic, "NULL UI Component!!");
	m_pText_RegistIce	= (CN3UIString*)GetChildByID("Text_RegistIce");		__ASSERT(m_pText_RegistIce, "NULL UI Component!!");
	m_pText_RegistCurse	= (CN3UIString*)GetChildByID("Text_RegistCurse");	__ASSERT(m_pText_RegistCurse, "NULL UI Component!!");
	m_pText_RegistLight  = (CN3UIString*)GetChildByID("Text_RegistLightR");	__ASSERT(m_pText_RegistLight , "NULL UI Component!!");
	m_pText_RegistPoison = (CN3UIString*)GetChildByID("Text_RegistPoison");	__ASSERT(m_pText_RegistPoison, "NULL UI Component!!");

	m_pImg_Str  = GetChildByID("img_str");	__ASSERT(m_pImg_Str, "NULL UI Component!!");
	m_pImg_Sta	= GetChildByID("img_sta");	__ASSERT(m_pImg_Sta, "NULL UI Component!!");
	m_pImg_Dex  = GetChildByID("img_dex");	__ASSERT(m_pImg_Dex , "NULL UI Component!!");
	m_pImg_Int	= GetChildByID("img_int");	__ASSERT(m_pImg_Int, "NULL UI Component!!");
	m_pImg_MAP	= GetChildByID("img_map");	__ASSERT(m_pImg_MAP, "NULL UI Component!!");

	return true;
}

void CUIState::UpdateBonusPointAndButtons(int iBonusPointRemain)
{
	bool bEnable = false;
	if(iBonusPointRemain > 0) bEnable = true;
	else bEnable = false;

	if(m_pText_BonusPoint) m_pText_BonusPoint->SetStringAsInt(iBonusPointRemain);

	if(m_pBtn_Strength)		m_pBtn_Strength->SetVisible(bEnable);
	if(m_pBtn_Stamina)		m_pBtn_Stamina->SetVisible(bEnable);
	if(m_pBtn_Dexterity)	m_pBtn_Dexterity->SetVisible(bEnable);
	if(m_pBtn_Intelligence)	m_pBtn_Intelligence->SetVisible(bEnable);
	if(m_pBtn_MagicAttak)	m_pBtn_MagicAttak->SetVisible(bEnable);
}

void CUIState::UpdateID(const std::string& szID)
{
	if(nullptr == m_pText_ID) return;
	m_pText_ID->SetString(szID);
}

void CUIState::UpdateLevel(int iVal)
{
	if(nullptr == m_pText_Level) return;
	m_pText_Level->SetStringAsInt(iVal);
}

void CUIState::UpdateRealmPoint(int iLoyalty, int iLoyaltyMonthly)
{
	if(nullptr == m_pText_RealmPoint) return;

	char szBuf[32];
	sprintf(szBuf, "%d / %d", iLoyalty, iLoyaltyMonthly);
	m_pText_RealmPoint->SetString(szBuf);
}

void CUIState::UpdateHP(int iVal, int iValMax)
{
	__ASSERT(iVal >= 0 && iVal < 10000 && iValMax >= 0 && iValMax < 10000, "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!");
	if(nullptr == m_pText_HP) return;

	char szVal[64] = "0 / 0";
	sprintf(szVal, "%d / %d", iVal, iValMax);
	m_pText_HP->SetString(szVal);
}

void CUIState::UpdateMSP(int iVal, int iValMax)
{
	__ASSERT(iVal >= 0 && iValMax > 0, "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!");
	if(nullptr == m_pText_MP) return;

	char szVal[64] = "0 / 0";
	sprintf(szVal, "%d / %d", iVal, iValMax);
	m_pText_MP->SetString(szVal);
}

void CUIState::UpdateExp(uint64_t iVal, uint64_t iValMax)
{
	__ASSERT(iVal >= 0 && iValMax > 0, "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!");
	if(nullptr == m_pText_Exp) return;

	char szVal[64] = "0 / 0";
	sprintf(szVal, I64FMTD " / " I64FMTD, iVal, iValMax);
	m_pText_Exp->SetString(szVal);
}

void CUIState::UpdateAttackPoint(int iVal, int iDelta)
{
	if(nullptr == m_pText_AP) return;
	if(iDelta)
	{
		char szBuff[64] = "";
		if(iDelta > 0) sprintf(szBuff, "%d(+%d)", iVal, iDelta);
		else sprintf(szBuff, "%d(%d)", iVal, iDelta);
		m_pText_AP->SetString(szBuff);
	}
	else
	{
		m_pText_AP->SetStringAsInt(iVal);
	}
}

void CUIState::UpdateGuardPoint(int iVal, int iDelta)
{
	if(nullptr == m_pText_GP) return;
	if(iDelta)
	{
		char szBuff[64] = "";
		if(iDelta > 0) sprintf(szBuff, "%d(+%d)", iVal, iDelta);
		else sprintf(szBuff, "%d(%d)", iVal, iDelta);
		m_pText_GP->SetString(szBuff);
	}
	else
	{
		m_pText_GP->SetStringAsInt(iVal);
	}
}

void CUIState::UpdateWeight(int iVal, int iValMax)
{
	if(nullptr == m_pText_Weight) return;

	char szVal[64] = "0 / 0";
	sprintf(szVal, "%.1f/%.1f", (iVal * 0.1f), (iValMax * 0.1f));
	m_pText_Weight->SetString(szVal);

	char szBuf[64] = "";
	std::string szMsg;
	::_LoadStringFromResource(IDS_INVEN_WEIGHT, szMsg);
	std::string str = szMsg;	str += szVal;

	CUIInventory* pInv = CGameProcedure::s_pProcMain->m_pUIInventory;
	if (pInv)
		pInv->UpdateWeight(str);
}

void CUIState::UpdateStrength(int iVal, int iDelta)
{
	if(nullptr == m_pText_Strength) return;

	if(iDelta)
	{
		char szBuff[64] = "";
		if(iDelta > 0) sprintf(szBuff, "%d(+%d)", iVal, iDelta);
		else sprintf(szBuff, "%d(%d)", iVal, iDelta);
		m_pText_Strength->SetString(szBuff);
	}
	else
	{
		m_pText_Strength->SetStringAsInt(iVal);
	}
}

void CUIState::UpdateStamina(int iVal, int iDelta)
{
	if(nullptr == m_pText_Stamina) return;

	if(iDelta)
	{
		char szBuff[64] = "";
		if(iDelta > 0) sprintf(szBuff, "%d(+%d)", iVal, iDelta);
		else sprintf(szBuff, "%d(%d)", iVal, iDelta);
		m_pText_Stamina->SetString(szBuff);
	}
	else
	{
		m_pText_Stamina->SetStringAsInt(iVal);
	}
}

void CUIState::UpdateDexterity(int iVal, int iDelta)
{
	if(nullptr == m_pText_Dexterity) return;

	if(iDelta)
	{
		char szBuff[64] = "";
		if(iDelta > 0) sprintf(szBuff, "%d(+%d)", iVal, iDelta);
		else sprintf(szBuff, "%d(%d)", iVal, iDelta);
		m_pText_Dexterity->SetString(szBuff);
	}
	else
	{
		m_pText_Dexterity->SetStringAsInt(iVal);
	}
}

void CUIState::UpdateIntelligence(int iVal, int iDelta)
{
	if(nullptr == m_pText_Intelligence) return;

	if(iDelta)
	{
		char szBuff[64] = "";
		if(iDelta > 0) sprintf(szBuff, "%d(+%d)", iVal, iDelta);
		else sprintf(szBuff, "%d(%d)", iVal, iDelta);
		m_pText_Intelligence->SetString(szBuff);
	}
	else
	{
		m_pText_Intelligence->SetStringAsInt(iVal);
	}
}

void CUIState::UpdateMagicAttak(int iVal, int iDelta)
{
	if(nullptr == m_pText_MagicAttak) return;

	if(iDelta)
	{
		char szBuff[64] = "";
		if(iDelta > 0) sprintf(szBuff, "%d(+%d)", iVal, iDelta);
		else sprintf(szBuff, "%d(%d)", iVal, iDelta);
		m_pText_MagicAttak->SetString(szBuff);
	}
	else
	{
		m_pText_MagicAttak->SetStringAsInt(iVal);
	}
}

void CUIState::UpdateRegistFire(int iVal, int iDelta)
{
	if(nullptr == m_pText_RegistFire) return;

	if(iDelta)
	{
		char szBuff[64] = "";
		if(iDelta > 0) sprintf(szBuff, "%d(+%d)", iVal, iDelta);
		else sprintf(szBuff, "%d(%d)", iVal, iDelta);
		m_pText_RegistFire->SetString(szBuff);
	}
	else
	{
		m_pText_RegistFire->SetStringAsInt(iVal);
	}
}

void CUIState::UpdateRegistCold(int iVal, int iDelta)
{
	if(nullptr == m_pText_RegistIce) return;

	if(iDelta)
	{
		char szBuff[64] = "";
		if(iDelta > 0) sprintf(szBuff, "%d(+%d)", iVal, iDelta);
		else sprintf(szBuff, "%d(%d)", iVal, iDelta);
		m_pText_RegistIce->SetString(szBuff);
	}
	else
	{
		m_pText_RegistIce->SetStringAsInt(iVal);
	}
}

void CUIState::UpdateRegistLight(int iVal, int iDelta)
{
	if(nullptr == m_pText_RegistLight) return;

	if(iDelta)
	{
		char szBuff[64] = "";
		if(iDelta > 0) sprintf(szBuff, "%d(+%d)", iVal, iDelta);
		else sprintf(szBuff, "%d(%d)", iVal, iDelta);
		m_pText_RegistLight->SetString(szBuff);
	}
	else
	{
		m_pText_RegistLight->SetStringAsInt(iVal);
	}
}

void CUIState::UpdateRegistMagic(int iVal, int iDelta)
{
	if(nullptr == m_pText_RegistMagic) return;

	if(iDelta)
	{
		char szBuff[64] = "";
		if(iDelta > 0) sprintf(szBuff, "%d(+%d)", iVal, iDelta);
		else sprintf(szBuff, "%d(%d)", iVal, iDelta);
		m_pText_RegistMagic->SetString(szBuff);
	}
	else
	{
		m_pText_RegistMagic->SetStringAsInt(iVal);
	}
}

void CUIState::UpdateRegistCurse(int iVal, int iDelta)
{
	if(nullptr == m_pText_RegistCurse) return;

	if(iDelta)
	{
		char szBuff[64] = "";
		if(iDelta > 0) sprintf(szBuff, "%d(+%d)", iVal, iDelta);
		else sprintf(szBuff, "%d(%d)", iVal, iDelta);
		m_pText_RegistCurse->SetString(szBuff);
	}
	else
	{
		m_pText_RegistCurse->SetStringAsInt(iVal);
	}
}

void CUIState::UpdateRegistPoison(int iVal, int iDelta)
{
	if(nullptr == m_pText_RegistPoison) return;

	if(iDelta)
	{
		char szBuff[64] = "";
		if(iDelta > 0) sprintf(szBuff, "%d(+%d)", iVal, iDelta);
		else sprintf(szBuff, "%d(%d)", iVal, iDelta);
		m_pText_RegistPoison->SetString(szBuff);
	}
	else
	{
		m_pText_RegistPoison->SetStringAsInt(iVal);
	}
}


bool CUIState::ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg)
{
	if (dwMsg == UIMSG_BUTTON_CLICK)					
	{
		if(pSender == m_pBtn_Strength)
			this->MsgSendAblityPointChange(0x01, +1);
		else if(pSender == m_pBtn_Stamina)
			this->MsgSendAblityPointChange(0x02, +1);
		else if(pSender == m_pBtn_Dexterity)
			this->MsgSendAblityPointChange(0x03, +1);
		else if(pSender == m_pBtn_Intelligence)
			this->MsgSendAblityPointChange(0x04, +1);
		else if(pSender == m_pBtn_MagicAttak)
			this->MsgSendAblityPointChange(0x05, +1);
	}

	return true;
}

void CUIState::MsgSendAblityPointChange(uint8_t byType, int16_t siValueDelta)
{
	uint8_t byBuff[4];
	int iOffset = 0;
	CAPISocket::MP_AddByte(byBuff, iOffset, WIZ_POINT_CHANGE);
	CAPISocket::MP_AddByte(byBuff, iOffset, byType);
	CAPISocket::MP_AddShort(byBuff, iOffset, siValueDelta);

	CGameProcedure::s_pSocket->Send(byBuff, iOffset);
}

#pragma region CUIKnights

CUIKnights::CUIKnights()
{
	m_iPageCur = 1;

	m_pText_Name = nullptr;
	m_pText_Duty = nullptr;
	m_pText_Page = nullptr;
	m_pText_MemberCount = nullptr;

	m_pList_CharGrades = nullptr;
	m_pList_CharIDs = nullptr;
	m_pList_CharLevels = nullptr;
	m_pList_CharJobs = nullptr;

	m_pBtn_Admit = nullptr;
	m_pBtn_Appoint = nullptr;
	m_pBtn_Remove = nullptr;
	m_pBtn_Refresh = nullptr;

	m_fTimeLimit_Refresh = 0.0f;
	m_fTimeLimit_Appoint = 0.0f;
	m_fTimeLimit_Remove = 0.0f;
	m_fTimeLimit_Admit = 0.0f;
}

CUIKnights::~CUIKnights()
{
}

void CUIKnights::Release()
{
	CN3UIBase::Release();

	m_iPageCur = 1;

	m_pText_Name = nullptr;
	m_pText_Duty = nullptr;
	m_pText_Page = nullptr;
	m_pText_MemberCount = nullptr;

	m_pList_CharGrades = nullptr;
	m_pList_CharIDs = nullptr;
	m_pList_CharLevels = nullptr;
	m_pList_CharJobs = nullptr;

	m_pBtn_Admit = nullptr;
	m_pBtn_Appoint = nullptr;
	m_pBtn_Remove = nullptr;
	m_pBtn_Refresh = nullptr;
}

void CUIKnights::Clear()
{
	m_MemberList.clear();

	ClearLists();
	UpdatePageNumber(1);
	UpdateMemberCount(0);

	m_pText_Name->SetString("");
	m_pText_Duty->SetString("");
	m_pText_MemberCount->SetString("0");

	this->ChangeUIByDuty(CGameProcedure::s_pPlayer->m_InfoExt.eKnightsDuty);
}

void CUIKnights::SetVisible(bool bVisible)
{
	if (bVisible == this->IsVisible()) return;

	if (bVisible)
		RefreshButtonHandler(true);

	CN3UIBase::SetVisible(bVisible);
}

bool CUIKnights::Load(HANDLE hFile)
{
	if (false == CN3UIBase::Load(hFile)) return false;

	m_pText_Name = (CN3UIString*)this->GetChildByID("Text_ClansName");			__ASSERT(m_pText_Name, "NULL UI Component!!");
	m_pText_Duty = (CN3UIString*)this->GetChildByID("Text_clan_Duty");			__ASSERT(m_pText_Duty, "NULL UI Component!!");
	m_pText_Page = (CN3UIString*)this->GetChildByID("Text_clan_Page");			__ASSERT(m_pText_Page, "NULL UI Component!!");
	m_pText_MemberCount = (CN3UIString*)this->GetChildByID("Text_clan_MemberCount");	__ASSERT(m_pText_MemberCount, "NULL UI Component!!");

	m_pList_CharGrades = (CN3UIList*)this->GetChildByID("List_clan_Grade");		__ASSERT(m_pList_CharGrades, "NULL UI Component!!");
	m_pList_CharIDs = (CN3UIList*)this->GetChildByID("List_clan_ChrID");		__ASSERT(m_pList_CharIDs, "NULL UI Component!!");
	m_pList_CharLevels = (CN3UIList*)this->GetChildByID("List_clan_Level");		__ASSERT(m_pList_CharLevels, "NULL UI Component!!");
	m_pList_CharJobs = (CN3UIList*)this->GetChildByID("List_clan_Job");		__ASSERT(m_pList_CharJobs, "NULL UI Component!!");

	m_pBtn_Admit = (CN3UIButton*)(this->GetChildByID("btn_clan_admit"));		__ASSERT(m_pBtn_Admit, "NULL UI Component!!");
	m_pBtn_Appoint = (CN3UIButton*)(this->GetChildByID("btn_clan_Appoint"));		__ASSERT(m_pBtn_Appoint, "NULL UI Component!!");
	m_pBtn_Remove = (CN3UIButton*)(this->GetChildByID("btn_clan_Remove"));		__ASSERT(m_pBtn_Remove, "NULL UI Component!!");
	m_pBtn_Refresh = (CN3UIButton*)(this->GetChildByID("btn_clan_refresh"));		__ASSERT(m_pBtn_Refresh, "NULL UI Component!!");

	char szBuf[128];
	for (int i = 0; i < MAX_CLAN_GRADE; i++)
	{
		sprintf(szBuf, "image_grade%.2d", i);
		m_pImage_Grade[i] = (CN3UIImage*)(this->GetChildByID(szBuf));			__ASSERT(m_pImage_Grade[i], "NULL UI Component!!");;
		if (m_pImage_Grade[i]) m_pImage_Grade[i]->SetVisible(false);
	}

	UpdatePageNumber(1);

	m_pList_CharGrades->SetState(UI_STATE_LIST_DISABLE);
	m_pList_CharLevels->SetState(UI_STATE_LIST_DISABLE);
	m_pList_CharJobs->SetState(UI_STATE_LIST_DISABLE);
	return true;
}

void CUIKnights::UpdatePageNumber(int nNewPageNr)
{
	if (nNewPageNr != -1)
		m_iPageCur = nNewPageNr;

	char tmp[4];
	sprintf(tmp, "%d", m_iPageCur);
	m_pText_Page->SetString(tmp);
}

void CUIKnights::UpdateMemberCount(int nMemberCount)
{
	char tmp[4];
	sprintf(tmp, "%d", nMemberCount);
	m_pText_MemberCount->SetString(tmp);
}

bool CUIKnights::ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg)
{
	if (dwMsg != UIMSG_BUTTON_CLICK)
		return false;

	if (pSender->m_szID == "btn_clan_up")
		PreviousPageButtonHandler();
	else if (pSender->m_szID == "btn_clan_down")
		NextPageButtonHandler();
	else if (pSender->m_szID == "btn_clan_refresh")
		RefreshButtonHandler();
	else if (pSender->m_szID == "btn_clan_whisper")
		WhisperButtonHandler();
	else if (pSender->m_szID == "btn_clan_admit")
		AdmitButtonHandler();
	else if (pSender->m_szID == "Btn_clan_Remove")
		RemoveButtonHandler();
	else if (pSender->m_szID == "Btn_clan_Appoint")
		AppointButtonHandler();
	else
		return false;

	return true;
}

void CUIKnights::PreviousPageButtonHandler()
{
	m_iPageCur--;
	if (m_iPageCur < 1)
		m_iPageCur = 1;

	RefreshList();
}

void CUIKnights::NextPageButtonHandler()
{
	m_iPageCur++;
	int MaxPage = m_MemberList.size() / 10 + 1;
	if (m_iPageCur > MaxPage)
		m_iPageCur = MaxPage;

	UpdatePageNumber();
	RefreshList();
}

void CUIKnights::RefreshButtonHandler(bool blBypassTime)
{
	if (m_fTimeLimit_Refresh < 5.0f && !blBypassTime)
		return;

	m_fTimeLimit_Refresh = 0.0f;

	Clear();
	UpdateExceptList();

	MsgSend_MemberInfoAll();
}

void CUIKnights::WhisperButtonHandler()
{
	int index = m_pList_CharIDs->GetCurSel();

	if (index == -1)
		return;

	std::string szName;
	m_pList_CharIDs->GetString(index, szName);
	CGameProcedure::s_pProcMain->MsgSend_ChatSelectTarget(szName);
}

void CUIKnights::AdmitButtonHandler()
{
	if (m_fTimeLimit_Admit < 3.0f)
		return;

	m_fTimeLimit_Admit = 0.0f;

	CGameProcedure::s_pProcMain->MsgSend_KnightsJoin(CGameProcedure::s_pPlayer->m_iIDTarget);
	m_fTimeLimit_Admit = 0.0f;
}

void CUIKnights::RemoveButtonHandler()
{
	if (m_fTimeLimit_Remove < 3.0f)
		return;

	m_fTimeLimit_Remove = 0.0f;

	int index = m_pList_CharIDs->GetCurSel();
	if (index == -1)
		return;

	std::string szName;
	m_pList_CharIDs->GetString(index, szName);
	CGameProcedure::s_pProcMain->MsgSend_KnightsLeave(szName);
}

void CUIKnights::AppointButtonHandler()
{
	if (m_fTimeLimit_Appoint < 3.0f)
		return;

	m_fTimeLimit_Appoint = 0.0f;

	int index = m_pList_CharIDs->GetCurSel();
	if (index == -1)
		return;

	std::string szName;
	m_pList_CharIDs->GetString(index, szName);
	CGameProcedure::s_pProcMain->MsgSend_KnightsAppointViceChief(szName);
}

void CUIKnights::ClearLists()
{
	m_pList_CharGrades->ResetContent();
	m_pList_CharIDs->ResetContent();
	m_pList_CharLevels->ResetContent();
	m_pList_CharJobs->ResetContent();
}

void CUIKnights::RefreshList()
{
	ClearLists();

	it_KMI it = m_MemberList.begin();

	size_t i = 10;
	size_t e = m_iPageCur * 10;

	for (; i < e; i++)
	{
		if (it == m_MemberList.end()) break;
		it++;
	}

	for (i = 0; i < 10; i++)
	{
		if (it == m_MemberList.end()) break;

		__KnightsMemberInfo KMI = (*it);

		if (KMI.iConnected)
		{
			std::string szClass, szDuty;
			CGameProcedure::GetTextByKnightsDuty(KMI.eDuty, szDuty);
			CGameProcedure::GetTextByClass(KMI.eClass, szClass);

			char lvl[4];
			sprintf(lvl, "%d", KMI.iLevel);

			int index = m_pList_CharGrades->AddString(szDuty.c_str());
			m_pList_CharIDs->AddString(KMI.szName.c_str());
			m_pList_CharLevels->AddString(lvl);
			m_pList_CharJobs->AddString(szClass.c_str());

			m_pList_CharGrades->SetFontColor(index, 0xff00ff00);
			m_pList_CharIDs->SetFontColor(index, 0xff00ff00);
			m_pList_CharLevels->SetFontColor(index, 0xff00ff00);
			m_pList_CharJobs->SetFontColor(index, 0xff00ff00);
		}
		else
		{
			int index = m_pList_CharGrades->AddString("....");
			m_pList_CharIDs->AddString(KMI.szName.c_str());
			m_pList_CharLevels->AddString("....");
			m_pList_CharJobs->AddString("....");

			m_pList_CharGrades->SetFontColor(index, 0xff808080);
			m_pList_CharIDs->SetFontColor(index, 0xff808080);
			m_pList_CharLevels->SetFontColor(index, 0xff808080);
			m_pList_CharJobs->SetFontColor(index, 0xff808080);
		}
		it++;
	}

	m_pList_CharGrades->SetCurSel(-1);
	m_pList_CharLevels->SetCurSel(-1);
	m_pList_CharJobs->SetCurSel(-1);
}

void CUIKnights::MemberListSort()
{
	it_KMI it = m_MemberList.begin(), itEnd = m_MemberList.end();

	__KnightsMemberInfo Chief; Chief.eDuty = KNIGHTS_DUTY_UNKNOWN;
	__KnightsMemberInfo ViceChief[3];
	ViceChief[0].eDuty = KNIGHTS_DUTY_UNKNOWN;
	ViceChief[1].eDuty = KNIGHTS_DUTY_UNKNOWN;
	ViceChief[2].eDuty = KNIGHTS_DUTY_UNKNOWN;

	int iViceChiefCount = 0;
	while (it != itEnd)
	{
		__KnightsMemberInfo kmi = (*it);

		if (kmi.eDuty == KNIGHTS_DUTY_CHIEF)
		{
			Chief = kmi;
			it = m_MemberList.erase(it);
			continue;
		}

		if (kmi.eDuty == KNIGHTS_DUTY_VICECHIEF)
		{
			ViceChief[iViceChiefCount] = kmi;
			it = m_MemberList.erase(it);
			iViceChiefCount++;
			continue;
		}
		it++;
	}

	for (int i = 0; i<3; i++)
		if (ViceChief[i].eDuty != KNIGHTS_DUTY_UNKNOWN) m_MemberList.push_front(ViceChief[i]);

	if (Chief.eDuty != KNIGHTS_DUTY_UNKNOWN) m_MemberList.push_front(Chief);
}

void CUIKnights::MemberListUpdate()
{
	MemberListSort();
	RefreshList();
}

void CUIKnights::MsgSend_MemberInfoAll()
{
	int iOffset = 0;
	uint8_t byBuff[32];
	
	CAPISocket::MP_AddByte(byBuff, iOffset, WIZ_KNIGHTS_PROCESS);
	CAPISocket::MP_AddByte(byBuff, iOffset, N3_SP_KNIGHTS_MEMBER_INFO_ALL);
	
	CGameProcedure::s_pSocket->Send(byBuff, iOffset);
}

bool CUIKnights::MsgRecv_MemberInfo(Packet& pkt)
{
	pkt.read<int16_t>();
	pkt.read<int16_t>();
	pkt.read<int16_t>();

	int iMemberCount = pkt.read<int16_t>();

	UpdateMemberCount(iMemberCount);

	for (int i = 0; i < iMemberCount; i++)
	{
		int iNameLength = pkt.read<int16_t>();
		__ASSERT(iNameLength > 0, "iNameLength was below 0!");

		__KnightsMemberInfo KMI;

		pkt.readString(KMI.szName, iNameLength);
		KMI.eDuty = (e_KnightsDuty)pkt.read<uint8_t>();
		KMI.iLevel = pkt.read<uint8_t>();
		KMI.eClass = (e_Class)pkt.read<int16_t>();
		KMI.iConnected = pkt.read<uint8_t>();

		m_MemberList.push_back(KMI);
	}

	UpdatePageNumber(1);

	this->MemberListUpdate();
	
	return true;
}

void CUIKnights::UpdateKnightsName(const std::string& szName)
{
	if(nullptr == m_pText_Name) return;
	m_pText_Name->SetString(szName);
}

void CUIKnights::UpdateKnightsDuty(e_KnightsDuty eDuty)
{
	if(nullptr == m_pText_Duty) return;
	std::string szDuty;
	switch(eDuty)
	{
		case KNIGHTS_DUTY_CHIEF:		::_LoadStringFromResource(IDS_KNIGHTS_DUTY_CHIEF, szDuty); break;
		case KNIGHTS_DUTY_VICECHIEF:	::_LoadStringFromResource(IDS_KNIGHTS_DUTY_VICECHIEF, szDuty); break;
		case KNIGHTS_DUTY_OFFICER:		::_LoadStringFromResource(IDS_KNIGHTS_DUTY_OFFICER, szDuty); break;
		case KNIGHTS_DUTY_KNIGHT:		::_LoadStringFromResource(IDS_KNIGHTS_DUTY_KNIGHT, szDuty); break;
		case KNIGHTS_DUTY_TRAINEE:		::_LoadStringFromResource(IDS_KNIGHTS_DUTY_TRAINEE, szDuty); break;
		case KNIGHTS_DUTY_PUNISH:		::_LoadStringFromResource(IDS_KNIGHTS_DUTY_PUNISH, szDuty); break;
		case KNIGHTS_DUTY_UNKNOWN:		::_LoadStringFromResource(IDS_KNIGHTS_DUTY_UNKNOWN, szDuty); break;
		default: __ASSERT(0, "Invalid Knights Duty"); break;
	}	
	m_pText_Duty->SetString(szDuty);	
}

void CUIKnights::UpdateKnightsGrade(int iVal)
{
	for(int i = 0; i < MAX_CLAN_GRADE; i++)
		if(m_pImage_Grade[i])
			m_pImage_Grade[i]->SetVisible(false);

	if(iVal <= MAX_CLAN_GRADE && iVal > 0)
		if(m_pImage_Grade[iVal - 1]) 
			m_pImage_Grade[iVal - 1]->SetVisible(true);
}

void CUIKnights::UpdateKnightsRank(int iVal)
{
}

void CUIKnights::ChangeUIByDuty(e_KnightsDuty eDuty)
{
	if (KNIGHTS_DUTY_CHIEF == eDuty)
	{
		m_pBtn_Admit->SetVisible(true);
		m_pBtn_Appoint->SetVisible(true);
		m_pBtn_Remove->SetVisible(true);
	}
	else if (KNIGHTS_DUTY_VICECHIEF == eDuty)
	{
		m_pBtn_Admit->SetVisible(true);
		m_pBtn_Appoint->SetVisible(false);
		m_pBtn_Remove->SetVisible(false);
	}
	else
	{
		m_pBtn_Admit->SetVisible(false);
		m_pBtn_Appoint->SetVisible(false);
		m_pBtn_Remove->SetVisible(false);
	}
}

void CUIKnights::UpdateExceptList()
{
	UpdateKnightsDuty(CGameProcedure::s_pPlayer->m_InfoExt.eKnightsDuty);
	UpdateKnightsName(CGameProcedure::s_pPlayer->m_InfoExt.szKnights);
	UpdateKnightsGrade(CGameProcedure::s_pPlayer->m_InfoExt.iKnightsGrade);
	UpdateKnightsRank(CGameProcedure::s_pPlayer->m_InfoExt.iKnightsRank);
	ChangeUIByDuty(CGameProcedure::s_pPlayer->m_InfoExt.eKnightsDuty);
}
#pragma endregion


CUIFriends::CUIFriends()
{
	m_iPageCur = 0;

	m_pList_Friends = nullptr;
	m_pText_Page = nullptr;

	m_pBtn_NextPage = nullptr;
	m_pBtn_PrevPage = nullptr;
	
	m_pBtn_Refresh = nullptr;
	m_pBtn_Party = nullptr;
	m_pBtn_Whisper = nullptr;
	m_pBtn_Add = nullptr;
	m_pBtn_Delete = nullptr;
}

CUIFriends::~CUIFriends()
{
	this->SaveListToTextFile("");
}

bool CUIFriends::Load(HANDLE hFile)
{
	if(false == CN3UIBase::Load(hFile)) return false;

	m_pList_Friends		= (CN3UIList*)this->GetChildByID("List_Friends");		__ASSERT(m_pList_Friends, "NULL UI Component!!");
	m_pText_Page		= (CN3UIString*)this->GetChildByID("String_Page");		__ASSERT(m_pText_Page, "NULL UI Component!!");

	m_pBtn_NextPage		= (CN3UIButton*)(this->GetChildByID("Btn_Page_Down"));	__ASSERT(m_pBtn_NextPage, "NULL UI Component!!");
	m_pBtn_PrevPage		= (CN3UIButton*)(this->GetChildByID("Btn_Page_Up"));	__ASSERT(m_pBtn_PrevPage, "NULL UI Component!!");
	
	m_pBtn_Refresh		= (CN3UIButton*)this->GetChildByID("Btn_Refresh");	__ASSERT(m_pBtn_Refresh, "NULL UI Component!!");
	m_pBtn_Party		= (CN3UIButton*)this->GetChildByID("Btn_Party");	__ASSERT(m_pBtn_Party, "NULL UI Component!!");
	m_pBtn_Whisper		= (CN3UIButton*)this->GetChildByID("Btn_Whisper");	__ASSERT(m_pBtn_Whisper, "NULL UI Component!!");
	m_pBtn_Add			= (CN3UIButton*)this->GetChildByID("Btn_Add");		__ASSERT(m_pBtn_Add, "NULL UI Component!!");
	m_pBtn_Delete		= (CN3UIButton*)this->GetChildByID("Btn_Delete");	__ASSERT(m_pBtn_Delete, "NULL UI Component!!");

	std::string szFN = CGameProcedure::s_szAccount + "_" + CGameProcedure::s_szServer + ".txt";
	FILE* pFile = fopen(szFN.c_str(), "r");
	if (pFile)
	{
		char szLine[256] = "";
		char* pszResult = fgets(szLine, 256, pFile);
		while(pszResult)
		{
			int iLen = lstrlen(szLine);
			if(iLen > 3 && iLen <= 22)
			{
				std::string szTmp = szLine;
				int iTmp = szTmp.find("\r");
				if(iTmp >= 0) szTmp = szTmp.substr(0, iTmp);
				iTmp = szTmp.find("\n");
				if(iTmp >= 0) szTmp = szTmp.substr(0, iTmp);

				if(!szTmp.empty())
					this->MemberAdd(szTmp, -1, false, false);
			}
			pszResult = fgets(szLine, 256, pFile);
		}
		fclose(pFile);

		this->UpdateList();
	}

	return true;
}

void CUIFriends::SaveListToTextFile(const std::string& szID)
{
	return;

	std::string szFN = CGameProcedure::s_szAccount + "_" + CGameProcedure::s_szServer + ".txt";
	char szFlags[4] = "w";
	if(!szID.empty()) lstrcpy(szFlags, "a");
	FILE* pFile = fopen(szFN.c_str(), szFlags);
	if (nullptr == pFile) return;

	std::string szIDTmp;
	if(szID.empty())
	{
		it_FI it = m_MapFriends.begin(), itEnd = m_MapFriends.end();
		for(; it != itEnd; it++)
		{
			szIDTmp = it->second.szName + "\r\n";
			fputs(szIDTmp.c_str(), pFile);
		}
	}
	else
	{
		szIDTmp = szID + "\r\n";
		fputs(szIDTmp.c_str(), pFile);
	}

	fclose(pFile);
}

bool CUIFriends::ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg)
{
	CGameProcMain* pProcMain = CGameProcedure::s_pProcMain;

	if (dwMsg == UIMSG_BUTTON_CLICK)					
	{
		if(pSender == m_pBtn_PrevPage || pSender == m_pBtn_NextPage)
		{
			size_t iPagePrev = m_iPageCur;

			if(pSender == m_pBtn_PrevPage) m_iPageCur--;
			else m_iPageCur++;

			if(m_iPageCur < 0) m_iPageCur = 0;
			else
			{
				size_t iLinePerPage = 0;
				if(m_pList_Friends)
				{
					iLinePerPage = 10;
				}

				size_t iPageMax = 0;
				if(iLinePerPage > 0) iPageMax = (m_MapFriends.size() / iLinePerPage) + 1;
				
				if(m_iPageCur >= iPageMax) m_iPageCur = iPageMax - 1;
			}
			
			if(iPagePrev != m_iPageCur)
			{
				this->UpdateList();
				this->MsgSend_MemberInfo(false);
			}
		}
		else if(pSender == m_pBtn_Refresh)
		{
			this->MsgSend_MemberInfo(true);
		}
		else if(pSender == m_pBtn_Add)
		{
			CPlayerOther* pUPC = CGameProcedure::s_pOPMgr->UPCGetByID(CGameProcedure::s_pPlayer->m_iIDTarget, false);
			if(pUPC)
			{
				if(this->MemberAdd(pUPC->IDString(), pUPC->IDNumber(), true, false))
				{
					this->SaveListToTextFile(pUPC->IDString());
					this->MsgSend_MemberInfo(pUPC->IDString());
				}
			}
		}
		else if(pSender == m_pBtn_Delete)
		{
			if(m_pList_Friends)
			{
				int iSel = m_pList_Friends->GetCurSel();
				std::string szID;
				m_pList_Friends->GetString(iSel, szID);

				if(this->MemberDelete(szID))
					this->UpdateList();
			}
		}
		else if(pSender == m_pBtn_Whisper)
		{
			if(m_pList_Friends)
			{
				int iSel = m_pList_Friends->GetCurSel();
				std::string szID;
				m_pList_Friends->GetString(iSel, szID);
				pProcMain->MsgSend_ChatSelectTarget(szID);
			}
		}
		else if(pSender == m_pBtn_Party)
		{
			int iSel = m_pList_Friends->GetCurSel();
			std::string szID;
			m_pList_Friends->GetString(iSel, szID);
			it_FI it = m_MapFriends.find(szID);
			if(it != m_MapFriends.end())
			{
				std::string szMsg;
				if (pProcMain->MsgSend_PartyOrForceCreate(0, szID)) ::_LoadStringFromResource(IDS_PARTY_INVITE, szMsg);
				else  ::_LoadStringFromResource(IDS_PARTY_INVITE_FAILED, szMsg);
				pProcMain->MsgOutput(it->second.szName + szMsg, 0xffffff00);
			}
		}
	}

	return false;
}

bool CUIFriends::MemberAdd(const std::string &szID, int iID, bool bOnLine, bool bIsParty)
{
	if(szID.empty()) return false;
	if(m_MapFriends.find(szID) != m_MapFriends.end()) return false;

	__FriendsInfo FI;
	FI.szName = szID;
	FI.iID = iID;
	FI.bOnLine = bOnLine;
	FI.bIsParty = bIsParty;
	m_MapFriends.insert(val_FI(FI.szName, FI));

	return true;
}

bool CUIFriends::MemberDelete(const std::string &szID)
{
	it_FI it = m_MapFriends.find(szID);
	if(it == m_MapFriends.end()) return false;

	m_MapFriends.erase(it);

	return true;
}

void CUIFriends::UpdateList()
{
	if(nullptr == m_pList_Friends) return;
	int iSelPrev = m_pList_Friends->GetCurSel();

	m_pList_Friends->ResetContent();
	if(m_MapFriends.empty()) return;

	size_t iLinePerPage = 10;

	size_t iPageMax = m_MapFriends.size() / iLinePerPage;
	if(m_iPageCur > iPageMax) return;

	size_t iSkip = m_iPageCur * iLinePerPage;
	if(iSkip >= m_MapFriends.size()) return;

	if(m_pText_Page) m_pText_Page->SetStringAsInt(m_iPageCur+1);

	auto it = m_MapFriends.begin();
	std::advance(it, iSkip);

	for (size_t i = 0; i < iLinePerPage && it != m_MapFriends.end(); i++, it++)
	{
		__FriendsInfo& FI = it->second;
		int iIndex = m_pList_Friends->AddString(FI.szName);
		
		D3DCOLOR crStatus;
		if(FI.bOnLine)
		{
			if(FI.bIsParty) crStatus = 0xffff0000;
			else crStatus = 0xff00ff00;
		}
		else crStatus = 0xff808080;

		m_pList_Friends->SetFontColor(iIndex, crStatus);		
	}

	m_pList_Friends->SetCurSel(iSelPrev);
}

void CUIFriends::MsgSend_MemberInfo(bool bDisableInterval)
{
	float fTime = CN3Base::TimeGet();
	static float fTimePrev = 0;
	if(bDisableInterval) if(fTime < fTimePrev + 3.0f) return;
	fTimePrev = fTime;


	if(m_MapFriends.empty()) return;
	if(nullptr == m_pList_Friends) return;

	int iFC = m_pList_Friends->GetCount();
	if(iFC <= 0) return;

	int iOffset = 0;
	std::vector<uint8_t> buffers(iFC * 32, 0);

	CAPISocket::MP_AddByte(&(buffers[0]), iOffset, WIZ_FRIEND_PROCESS);
	CAPISocket::MP_AddShort(&(buffers[0]), iOffset, iFC);
	for(int i = 0; i < iFC; i++)
	{
		std::string szID;
		m_pList_Friends->GetString(i, szID);
		CAPISocket::MP_AddShort(&(buffers[0]), iOffset, (int16_t)szID.size());
		CAPISocket::MP_AddString(&(buffers[0]), iOffset, szID);
	}

	CGameProcedure::s_pSocket->Send(&(buffers[0]), iOffset);	
}

void CUIFriends::MsgSend_MemberInfo(const std::string& szID)
{
	if(szID.empty() || szID.size() > 20) return;
	int iFC = 1;

	int iOffset = 0;
	uint8_t byBuff[32];

	CAPISocket::MP_AddByte(byBuff, iOffset, WIZ_FRIEND_PROCESS);
	CAPISocket::MP_AddShort(byBuff, iOffset, iFC);

	CAPISocket::MP_AddShort(byBuff, iOffset, (int16_t)szID.size());
	CAPISocket::MP_AddString(byBuff, iOffset, szID);

	CGameProcedure::s_pSocket->Send(byBuff, iOffset);
}

void CUIFriends::MsgRecv_MemberInfo(Packet& pkt)
{
	std::string szID;
	int iLen = 0;
	int iID = 0;
	uint8_t bStatus = 0;

	int iFC = pkt.read<int16_t>(); 
	for(int i = 0; i < iFC; i++)
	{
		iLen = pkt.read<int16_t>();
		pkt.readString(szID, iLen);
		iID = pkt.read<int16_t>(); 
		bStatus = pkt.read<uint8_t>();

		it_FI it = m_MapFriends.find(szID);
		if(it == m_MapFriends.end()) continue;

		__FriendsInfo& FI = it->second;
		FI.iID = iID;
		(bStatus & 0x01) ? FI.bOnLine = true : FI.bOnLine = false;
		(bStatus & 0x02) ? FI.bIsParty = true : FI.bIsParty = false;
	}
	this->UpdateList();
}



bool CUIQuest::Load(HANDLE hFile)
{
	if (!CN3UIBase::Load(hFile))
		return false;

	return true;
}

CUIQuest::CUIQuest()
{
}


CUIQuest::~CUIQuest()
{
}



CUIVarious::CUIVarious()
{
	m_pBtn_Knights = nullptr;
	m_pBtn_State = nullptr;
	m_pBtn_Quest = nullptr;
	m_pBtn_Friends = nullptr;
	m_pBtn_Close = nullptr;

	m_pPageState = nullptr;
	m_pPageKnights = nullptr;
	m_pPageQuest = nullptr;
	m_pPageFriends = nullptr;

	m_bOpenningNow = false;
	m_bClosingNow = false;
	m_fMoveDelta = 0;
}

CUIVarious::~CUIVarious()
{
}

void CUIVarious::Release()
{
	CN3UIBase::Release();
	
	m_pBtn_Knights = nullptr;
	m_pBtn_State = nullptr;
	m_pBtn_Quest = nullptr;
	m_pBtn_Friends = nullptr;
	m_pBtn_Close = nullptr;

	m_pPageState = nullptr;
	m_pPageKnights = nullptr;
	m_pPageQuest = nullptr;
	m_pPageFriends = nullptr;

	m_bOpenningNow = false;
	m_bClosingNow = false;
	m_fMoveDelta = 0;
}

bool CUIVarious::Load(HANDLE hFile)
{
	if(CN3UIBase::Load(hFile)==false) return false;

	m_pBtn_Knights = (CN3UIButton*)(this->GetChildByID("btn_clan"));		__ASSERT(m_pBtn_Knights, "NULL UI Component!!");
	m_pBtn_State =	(CN3UIButton*)(this->GetChildByID("Btn_State"));		__ASSERT(m_pBtn_State, "NULL UI Component!!");
	m_pBtn_Quest =	(CN3UIButton*)(this->GetChildByID("Btn_Quest"));		__ASSERT(m_pBtn_Quest, "NULL UI Component!!");
	m_pBtn_Friends = (CN3UIButton*)(this->GetChildByID("Btn_Friends"));		__ASSERT(m_pBtn_Friends, "NULL UI Component!!");
	m_pBtn_Close =	(CN3UIButton*)(this->GetChildByID("Btn_Close"));		__ASSERT(m_pBtn_Close, "NULL UI Component!!");

	if(m_pBtn_Quest) m_pBtn_Quest->SetState(UI_STATE_BUTTON_DISABLE);
	if(m_pBtn_Friends) m_pBtn_Friends->SetState(UI_STATE_BUTTON_DISABLE);

	if(nullptr == m_pPageState) m_pPageState = new CUIState();
	else m_pPageState->Release();
	m_pPageState->Init(this);

	if(nullptr == m_pPageKnights) m_pPageKnights = new CUIKnights();
	else m_pPageKnights->Release();
	m_pPageKnights->Init(this);
	
	m_pPageQuest = nullptr;
	if(nullptr == m_pPageQuest) m_pPageQuest = new CUIQuest();
	else m_pPageQuest->Release();
	m_pPageQuest->Init(this);
	
	m_pPageFriends = nullptr;
	if(nullptr == m_pPageFriends) m_pPageFriends = new CUIFriends();
	else m_pPageFriends->Release();
	m_pPageFriends->Init(this);
	
	this->UpdatePageButtons(m_pBtn_State);

	return true;
}

bool CUIVarious::ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg)
{
	if (dwMsg == UIMSG_BUTTON_CLICK)					
	{
		if(pSender == m_pBtn_Close)			this->Close();
		else if(pSender == m_pBtn_State)	this->UpdatePageButtons(m_pBtn_State);
		else if(pSender == m_pBtn_Quest)	this->UpdatePageButtons(m_pBtn_Quest);
		else if(pSender == m_pBtn_Knights)	this->UpdatePageButtons(m_pBtn_Knights);
		else if(pSender == m_pBtn_Friends)	this->UpdatePageButtons(m_pBtn_Friends);
	}

	return true;
}

void CUIVarious::UpdatePageButtons(CN3UIButton* pButtonToActive)
{
	static CN3UIButton* pButtonPrev = nullptr;
	if(nullptr == pButtonToActive || pButtonToActive == pButtonPrev) return;
	pButtonPrev = pButtonToActive;

	CN3UIButton*	pBtns[4] = { m_pBtn_Knights, m_pBtn_State, m_pBtn_Quest, m_pBtn_Friends };
	CN3UIBase*		pPages[4] = { m_pPageKnights, m_pPageState, m_pPageQuest, m_pPageFriends };
	
	for(int i = 0; i < 4; i++)
	{
		if(nullptr == pBtns[i]) continue;

		if(pBtns[i] == pButtonToActive)
		{
			pBtns[i]->SetState(UI_STATE_BUTTON_DOWN);
			if(pPages[i]) pPages[i]->SetVisible(true);
		}
		else
		{
			pBtns[i]->SetState(UI_STATE_BUTTON_NORMAL);
			if(pPages[i]) pPages[i]->SetVisible(false);
		}
	}

	if(pButtonToActive == m_pBtn_Friends && m_pPageFriends)
		m_pPageFriends->MsgSend_MemberInfo(false);
}

void CUIVarious::Open()
{
	this->SetVisible(true);
	RECT rc = this->GetRegion();
	this->SetPos(-(rc.right - rc.left), 80);
	m_fMoveDelta = 0;
	m_bOpenningNow = true;
	m_bClosingNow = false;
}

void CUIVarious::Close()
{
	this->SetPos(0, 80);
	m_fMoveDelta = 0;
	m_bOpenningNow = false;
	m_bClosingNow = true;

	if(m_pSnd_CloseUI) m_pSnd_CloseUI->Play();
}

void CUIVarious::Tick()
{
	if(m_pPageKnights)
	{
		m_pPageKnights->m_fTimeLimit_Admit += CN3Base::s_fSecPerFrm;
		m_pPageKnights->m_fTimeLimit_Appoint += CN3Base::s_fSecPerFrm;
		m_pPageKnights->m_fTimeLimit_Refresh += CN3Base::s_fSecPerFrm;
		m_pPageKnights->m_fTimeLimit_Remove += CN3Base::s_fSecPerFrm;
	}

	if(m_bOpenningNow)
	{
		POINT ptCur = this->GetPos();
		RECT rc = this->GetRegion();
		float fWidth = (float)(rc.right - rc.left);

		float fDelta = 5000.0f * CN3Base::s_fSecPerFrm;
		fDelta *= (fWidth - m_fMoveDelta) / fWidth;
		if(fDelta < 2.0f) fDelta = 2.0f;
		m_fMoveDelta += fDelta;

		int iXLimit = 0;
		ptCur.x = (int)(m_fMoveDelta - fWidth);
		if(ptCur.x >= iXLimit)
		{
			ptCur.x = iXLimit;
			m_bOpenningNow = false;
		}

		this->SetPos(ptCur.x, ptCur.y);
	}
	else if(m_bClosingNow)
	{
		POINT ptCur = this->GetPos();
		RECT rc = this->GetRegion();
		float fWidth = (float)(rc.right - rc.left);

		float fDelta = 5000.0f * CN3Base::s_fSecPerFrm;
		fDelta *= (fWidth - m_fMoveDelta) / fWidth;
		if(fDelta < 2.0f) fDelta = 2.0f;
		m_fMoveDelta += fDelta;

		int iXLimit = (int)-fWidth;
		ptCur.x = (int)-m_fMoveDelta;
		if(ptCur.x <= iXLimit)
		{
			ptCur.x = iXLimit;
			m_bClosingNow = false;

			this->SetVisibleWithNoSound(false, false, true);
			CGameProcedure::s_pUIMgr->ReFocusUI();
		}

		this->SetPos(ptCur.x, ptCur.y);
	}

	CN3UIBase::Tick();
}

void CUIVarious::UpdateAllStates(const __InfoPlayerBase* pInfoBase, const __InfoPlayerMySelf* pInfoExt)
{
	if(nullptr == pInfoBase || nullptr == pInfoExt) return;
	
	std::string szVal;
	
	if(m_pPageState->m_pText_Class)
	{
		CGameProcedure::GetTextByClass(pInfoBase->eClass, szVal);
		m_pPageState->m_pText_Class->SetString(szVal);
	}

	if(m_pPageState->m_pText_Race) 
	{
		CGameProcedure::GetTextByRace(pInfoBase->eRace, szVal);
		m_pPageState->m_pText_Race->SetString(szVal);
	}
	
	if(m_pPageState->m_pText_Nation)
	{
		CGameProcedure::GetTextByNation(pInfoBase->eNation, szVal);
		m_pPageState->m_pText_Nation->SetString(szVal);
	}

	m_pPageState->UpdateLevel(pInfoBase->iLevel);
	m_pPageState->UpdateExp(pInfoExt->iExp, pInfoExt->iExpNext);
	m_pPageState->UpdateHP(pInfoBase->iHP, pInfoBase->iHPMax);
	m_pPageState->UpdateMSP(pInfoExt->iMSP, pInfoExt->iMSPMax);
	m_pPageState->UpdateWeight(pInfoExt->iWeight, pInfoExt->iWeightMax);
	
	m_pPageState->UpdateAttackPoint(pInfoExt->iAttack, pInfoExt->iAttack_Delta);
	m_pPageState->UpdateGuardPoint(pInfoExt->iGuard, pInfoExt->iGuard_Delta);
	m_pPageState->UpdateBonusPointAndButtons(pInfoExt->iBonusPointRemain);
	
	m_pPageState->UpdateStrength(pInfoExt->iStrength, pInfoExt->iStrength_Delta);
	m_pPageState->UpdateStamina(pInfoExt->iStamina, pInfoExt->iStamina_Delta);
	m_pPageState->UpdateDexterity(pInfoExt->iDexterity, pInfoExt->iDexterity_Delta);
	m_pPageState->UpdateIntelligence(pInfoExt->iIntelligence, pInfoExt->iIntelligence_Delta);
	m_pPageState->UpdateMagicAttak(pInfoExt->iMagicAttak, pInfoExt->iMagicAttak_Delta);
	
	m_pPageState->UpdateRegistFire(pInfoExt->iRegistFire, pInfoExt->iRegistFire_Delta);
	m_pPageState->UpdateRegistCold(pInfoExt->iRegistCold, pInfoExt->iRegistCold_Delta);
	m_pPageState->UpdateRegistMagic(pInfoExt->iRegistMagic, pInfoExt->iRegistMagic_Delta);
	m_pPageState->UpdateRegistCurse(pInfoExt->iRegistCurse, pInfoExt->iRegistCurse_Delta);
	m_pPageState->UpdateRegistLight(pInfoExt->iRegistLight, pInfoExt->iRegistLight_Delta);
	m_pPageState->UpdateRegistPoison(pInfoExt->iRegistPoison, pInfoExt->iRegistPoison_Delta);

	m_pPageState->UpdateRealmPoint(pInfoExt->iRealmPoint, pInfoExt->iRealmPointMonthly);

	if (m_pPageState->m_pImg_Str) m_pPageState->m_pImg_Str->SetVisible(false);
	if (m_pPageState->m_pImg_Sta) m_pPageState->m_pImg_Sta->SetVisible(false);
	if (m_pPageState->m_pImg_Dex) m_pPageState->m_pImg_Dex->SetVisible(false);
	if (m_pPageState->m_pImg_Int) m_pPageState->m_pImg_Int->SetVisible(false);
	if (m_pPageState->m_pImg_MAP) m_pPageState->m_pImg_MAP->SetVisible(false);

	switch ( pInfoBase->eClass )
	{
		case CLASS_KA_WARRIOR:
		case CLASS_KA_BERSERKER:
		case CLASS_EL_WARRIOR:
		case CLASS_EL_BLADE:
			if (m_pPageState->m_pImg_Str) m_pPageState->m_pImg_Str->SetVisible(true);
			if (m_pPageState->m_pImg_Sta) m_pPageState->m_pImg_Sta->SetVisible(true);
			break;

		case CLASS_KA_ROGUE:
		case CLASS_KA_HUNTER:
		case CLASS_EL_ROGUE:
		case CLASS_EL_RANGER:
			if (m_pPageState->m_pImg_Sta) m_pPageState->m_pImg_Sta->SetVisible(true);
			if (m_pPageState->m_pImg_Dex) m_pPageState->m_pImg_Dex->SetVisible(true);
			break;

		case CLASS_KA_WIZARD:
		case CLASS_KA_SORCERER:
		case CLASS_EL_WIZARD:
		case CLASS_EL_MAGE:
			if (m_pPageState->m_pImg_Int) m_pPageState->m_pImg_Int->SetVisible(true);
			if (m_pPageState->m_pImg_MAP) m_pPageState->m_pImg_MAP->SetVisible(true);
			break;

		case CLASS_KA_PRIEST:
		case CLASS_KA_SHAMAN:
		case CLASS_EL_PRIEST:
		case CLASS_EL_CLERIC:
			if (m_pPageState->m_pImg_Str) m_pPageState->m_pImg_Str->SetVisible(true);
			if (m_pPageState->m_pImg_Int) m_pPageState->m_pImg_Int->SetVisible(true);
			break;
	}
}

void CUIVarious::UpdateKnightsInfo()
{
	if(nullptr == m_pPageKnights) return;

	m_pPageKnights->UpdateExceptList();
}

bool CUIVarious::OnKeyPress(int iKey)
{
	if(DIK_ESCAPE == iKey)
	{
		if(!m_bClosingNow) this->Close();
		return true;
	}

	return CN3UIBase::OnKeyPress(iKey);
}

void CUIVarious::SetVisible(bool bVisible)
{
	CN3UIBase::SetVisible(bVisible);
	if(bVisible)
		CGameProcedure::s_pUIMgr->SetVisibleFocusedUI(this);
	else
		CGameProcedure::s_pUIMgr->ReFocusUI();
}

void CUIVarious::SetVisibleWithNoSound(bool bVisible, bool bWork, bool bReFocus)
{
	CN3UIBase::SetVisibleWithNoSound(bVisible, bWork, bReFocus);

	if(bReFocus)
	{
		if(bVisible)
			CGameProcedure::s_pUIMgr->SetVisibleFocusedUI(this);
		else
			CGameProcedure::s_pUIMgr->ReFocusUI();
	}
}
