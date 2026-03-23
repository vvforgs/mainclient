#pragma once

#include "GameDef.h"
#include "N3UIBase.h"
#include <string>
#include <list>
#include <map>

class CUIState : public CN3UIBase  
{
public:
	CN3UIString*	m_pText_ID;
	CN3UIString*	m_pText_Level;
	CN3UIString*	m_pText_RealmPoint;

	CN3UIString*	m_pText_Class;
	CN3UIString*	m_pText_Race;
	CN3UIString*	m_pText_Nation;

	CN3UIString*	m_pText_HP;
	CN3UIString*	m_pText_MP;
	CN3UIString*	m_pText_Exp;
	CN3UIString*	m_pText_AP;
	CN3UIString*	m_pText_GP;
	CN3UIString*	m_pText_Weight;

	CN3UIString*	m_pText_BonusPoint;

	CN3UIButton*	m_pBtn_Strength;
	CN3UIButton*	m_pBtn_Stamina;
	CN3UIButton*	m_pBtn_Dexterity;
	CN3UIButton*	m_pBtn_MagicAttak;
	CN3UIButton*	m_pBtn_Intelligence;

	CN3UIString*	m_pText_Strength;
	CN3UIString*	m_pText_Stamina;
	CN3UIString*	m_pText_Dexterity;
	CN3UIString*	m_pText_MagicAttak;
	CN3UIString*	m_pText_Intelligence;

	CN3UIString*	m_pText_RegistFire;
	CN3UIString*	m_pText_RegistMagic;
	CN3UIString*	m_pText_RegistIce;
	CN3UIString*	m_pText_RegistCurse;
	CN3UIString*	m_pText_RegistLight;
	CN3UIString*	m_pText_RegistPoison;

	CN3UIBase*		m_pImg_MAP;
	CN3UIBase*		m_pImg_Sta;
	CN3UIBase*		m_pImg_Int;
	CN3UIBase*		m_pImg_Dex;
	CN3UIBase*		m_pImg_Str;

public:
	void	UpdateBonusPointAndButtons(int iBonusPointRemain);

	void	UpdateID(const std::string& szID);
	void	UpdateLevel(int iVal);
	void	UpdateRealmPoint(int iLoyalty, int iLoyaltyMonthly);

	void	UpdateHP(int iVal, int iValMax);
	void	UpdateMSP(int iVal, int iValMax);
	void	UpdateExp(uint64_t iVal, uint64_t iValMax);
	void	UpdateAttackPoint(int iVal, int iDelta);
	void	UpdateGuardPoint(int iVal, int iDelta);
	void	UpdateWeight(int iVal, int iValMax);
	void	UpdateStrength(int iVal, int iDelta);
	void	UpdateStamina(int iVal, int iDelta);
	void	UpdateDexterity(int iVal, int iDelta);
	void	UpdateIntelligence(int iVal, int iDelta);
	void	UpdateMagicAttak(int iVal, int iDelta);

	void	UpdateRegistFire(int iVal, int iDelta);
	void	UpdateRegistCold(int iVal, int iDelta);
	void	UpdateRegistLight(int iVal, int iDelta);
	void	UpdateRegistMagic(int iVal, int iDelta);
	void	UpdateRegistCurse(int iVal, int iDelta);
	void	UpdateRegistPoison(int iVal, int iDelta);

	void			MsgSendAblityPointChange(uint8_t byType, int16_t siValueDelta);

	bool	ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
	bool	Load(HANDLE hFile) override;

	void	Release() override;
	CUIState();
	~CUIState() override;
};


struct __KnightsMemberInfo
{
	std::string		szName;
	e_KnightsDuty	eDuty;
	int				iLevel;
	e_Class			eClass;
	int				iConnected;
};

typedef std::list<__KnightsMemberInfo>::iterator it_KMI;
#define MAX_CLAN_GRADE	5

class CUIKnights : public CN3UIBase  
{
protected:
	int								m_iPageCur;
	std::list<__KnightsMemberInfo>	m_MemberList;

	CN3UIString*	m_pText_Name;
	CN3UIString*	m_pText_Duty;
	CN3UIString*	m_pText_Page;
	CN3UIString*	m_pText_MemberCount;

	CN3UIImage*		m_pImage_Grade[MAX_CLAN_GRADE];

	CN3UIList*		m_pList_CharGrades;
	CN3UIList*		m_pList_CharIDs;
	CN3UIList*		m_pList_CharLevels;
	CN3UIList*		m_pList_CharJobs;

	CN3UIButton*	m_pBtn_Admit;
	CN3UIButton*	m_pBtn_Appoint;
	CN3UIButton*	m_pBtn_Remove;
	CN3UIButton*	m_pBtn_Refresh;

public:	
	float			m_fTimeLimit_Refresh;
	float			m_fTimeLimit_Appoint;
	float			m_fTimeLimit_Remove;
	float			m_fTimeLimit_Admit;
	
public:
	void	Clear();
	void	UpdateKnightsName(const std::string& szName);
	void	UpdateKnightsDuty(e_KnightsDuty eDuty);
	void	UpdateKnightsGrade(int iVal);
	void	UpdateKnightsRank(int iVal);
	void	UpdateExceptList();

	void	MemberListUpdate();
	void	MemberListSort();

	void	RefreshList(); 

	void	MsgSend_MemberInfoAll();

	void	SetVisible(bool bVisible) override;		
	bool ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
	bool Load(HANDLE hFile) override;

	void ClearLists();

	void UpdatePageNumber(int nNewPageNr = -1);
	void UpdateMemberCount(int nMemberCount);

	void PreviousPageButtonHandler();
	void NextPageButtonHandler();
	void RefreshButtonHandler(bool blBypassTime = false);
	void WhisperButtonHandler();
	void AdmitButtonHandler();
	void RemoveButtonHandler();
	void AppointButtonHandler();

	void Release() override;
	CUIKnights();
	~CUIKnights() override;

	bool	NeedMemberListRequest() { if(m_MemberList.empty()) return true; else return false; }
	
	void	ChangeUIByDuty(e_KnightsDuty eDuty);
	
	bool	MsgRecv_MemberInfo(Packet& pkt);
};

struct __FriendsInfo
{
	std::string	szName;
	int			iID;
	bool		bOnLine;
	bool		bIsParty;

	void Init()
	{
		szName = "";
		iID = -1;
		bOnLine = false;
		bIsParty = false;
	}

	bool operator () (const __FriendsInfo& x, const __FriendsInfo& y) const
	{
		return (x.szName >= y.szName);
	}

	__FriendsInfo()
	{
		Init();
	}
};

typedef std::map<std::string, __FriendsInfo>::iterator it_FI;
typedef std::map<std::string, __FriendsInfo>::value_type val_FI;

class CUIFriends : public CN3UIBase  
{
protected:
	size_t m_iPageCur;
	std::map<std::string, __FriendsInfo> m_MapFriends;

	CN3UIList* m_pList_Friends;
	CN3UIString* m_pText_Page;

	CN3UIButton* m_pBtn_NextPage;
	CN3UIButton* m_pBtn_PrevPage;
	
	CN3UIButton* m_pBtn_Refresh;
	CN3UIButton* m_pBtn_Party;
	CN3UIButton* m_pBtn_Whisper;
	CN3UIButton* m_pBtn_Add;
	CN3UIButton* m_pBtn_Delete;

public:
	void		SaveListToTextFile(const std::string& szID);
	void		MsgSend_MemberInfo(bool bDisableInterval);
	void		MsgSend_MemberInfo(const std::string& szID);
	void		MsgRecv_MemberInfo(Packet& pkt);
	void		UpdateList();
	bool		MemberDelete(const std::string& szID);
	bool		MemberAdd(const std::string& szID, int iID, bool bOnLine, bool bIsParty);

	bool ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
	bool Load(HANDLE hFile) override;
	
	CUIFriends();
	~CUIFriends() override;
};



class CUIQuest : public CN3UIBase
{
protected:


public:
	bool Load(HANDLE hFile) override;

	CUIQuest();
	~CUIQuest() override;
};



class CUIVarious : public CN3UIBase
{
public:
	CUIState*		m_pPageState;
	CUIKnights*		m_pPageKnights;
	CUIQuest*		m_pPageQuest;
	CUIFriends*		m_pPageFriends;
	
protected:
	CN3UIButton*	m_pBtn_Knights;
	CN3UIButton*	m_pBtn_State;
	CN3UIButton*	m_pBtn_Quest;
	CN3UIButton*	m_pBtn_Friends;
	CN3UIButton*	m_pBtn_Close;

	bool		m_bOpenningNow;
	bool		m_bClosingNow;
	float		m_fMoveDelta;

public:
	void		SetVisibleWithNoSound(bool bVisible, bool bWork = false, bool bReFocus = false) override;
	void		SetVisible(bool bVisible) override;
	bool		OnKeyPress(int iKey) override;
	void		UpdatePageButtons(CN3UIButton* pButtonToActive);
	void		UpdateAllStates(const struct __InfoPlayerBase* pInfoBase, const struct __InfoPlayerMySelf* pInfoExt);
	void		UpdateKnightsInfo();
	void		Open();
	void		Close();
	
	void	Tick() override;
	bool	ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
	bool	Load(HANDLE hFile) override;

	void Release() override;
	CUIVarious();
	~CUIVarious() override;
};
