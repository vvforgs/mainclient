#pragma once

#include "GameProcedure.h"

enum e_ChrPos {	POS_CENTER = 1, POS_LEFT, POS_RIGHT };
enum e_DoProcProcess { PROCESS_ROTATEING = 1, PROCESS_PRESELECT, PROCESS_SELECTED, PROCESS_COMPLETE };
enum e_ChrClass { CLASS_WAR = 1, CLASS_ROG, CLASS_PRIST, CLASS_WIZARD };
const int CS_El_rf_wa = 65500;

const int	SELECT_ANIM_PRE_SELECT = 0;
const int	SELECT_ANIM_SELECTED = 1;
const int	SELECT_ANIM_DUMMY = 2;

const float	KARUS_THETA_MAX = 0.5f;
const float	ELMORAD_THERA_MAX = 0.38f;
const float KARUS_INCRESE_OFFSET = 0.02f;
const float ELMORAD_INCRESE_OFFSET = 0.015f;

class CUIManager;
class CUICharacterSelect;

struct __CharacterSelectInfo
{
	std::string szID;
	e_Race		eRace;
	e_Class		eClass;
	int			iLevel;
	int			iFace;
	int			iHair;
	int			iZone;
	uint32_t		dwItemUpper;
	int			iItemUpperDurability;
	uint32_t		dwItemLower;
	int			iItemLowerDurability;
	uint32_t		dwItemHelmet;
	int			iItemHelmetDurability;
	uint32_t		dwItemCloak;
	int			iItemCloakDurability;
	uint32_t		dwItemGloves;
	int			iItemGlovesDurability;
	uint32_t		dwItemShoes;
	int			iItemShoesDurability;

	void clear()
	{
		szID			= "";
		eRace			= RACE_UNKNOWN;
		eClass			= CLASS_UNKNOWN;
		iLevel			= 0;
		iFace			= 0;
		iHair			= 0;
		iZone			= 0;
		dwItemUpper		= 0;
		dwItemLower		= 0;
		dwItemHelmet	= 0;
		dwItemCloak		= 0;
		dwItemGloves		= 0;
		dwItemShoes		= 0;
	}

	__CharacterSelectInfo() { clear(); }
	~__CharacterSelectInfo() { }
};

class CGameProcCharacterSelect : public CGameProcedure  
{
	CN3SndObj*				m_pSnd_Rotate;

public:
	class CN3Shape*			m_pActiveBg;

	class CN3Chr*			m_pChrs[MAX_AVAILABLE_CHARACTER];
	__CharacterSelectInfo	m_InfoChrs[MAX_AVAILABLE_CHARACTER];

	class CN3Camera*		m_pCamera;
	class CN3Light*			m_pLights[8];
	__Vector3				m_vEye;
	__Vector3				m_vEyeBackup;
	__Vector3				m_vAt;
	__Vector3				m_vUp;
	D3DLIGHT9				m_lgt[3];

	CUICharacterSelect*		m_pUICharacterSelect;

	e_ChrPos				m_eCurPos;	
	e_ChrPos				m_eDestPos;	

	e_DoProcProcess			m_eCurProcess;
	float					m_fCurTheta;
	float					m_fFadeOut;
	bool					m_bFadeOutRender;

	bool					m_bReceivedCharacterSelect;
public:
	void	CharacterSelectOrCreate();
	void	MsgSend_RequestAllCharacterInfo();
	void	MsgSend_DeleteChr(const std::string& szKey);
	void	MsgSend_CharacterSelect();

	int		MsgRecv_VersionCheck(Packet& pkt);
	int		MsgRecv_GameServerLogIn(Packet& pDataPack) override;
	bool	MsgRecv_CharacterSelect(Packet& pkt);
	void	MsgRecv_AllCharacterInfo(Packet& pkt);
	void	MsgRecv_DeleteChr(Packet& pkt);

	void	Release();
	void	Init();
	void	Tick();
	void	Render();

	CGameProcCharacterSelect();
	virtual ~CGameProcCharacterSelect();

	void	RotateLeft();
	void	RotateRight();

	void	AddChr(e_ChrPos eCP, __CharacterSelectInfo* pInfo);
	void	AddChrPart(int iPosIndex, const __TABLE_PLAYER_LOOKS* pItemBasic, e_PartPosition ePartPos, uint32_t dwItemID, int iItemDurability);

	void	DoJobLeft();
	void	DojobRight();
	void	CheckJobState();
	bool	CheckRotateLeft();
	bool	CheckRotateCenterToRight();
	bool	CheckRotateCenterToLeft();
	bool	CheckRotateRight();
	
	void	CharacterSelect();
	void	CharacterSelectFailed();

	void	DoSelectedChrProc();
	void	DoProcPreselect();
	void	IncreseLightFactor();
	void	DecreseLightFactor();
	void	ProcessOnReturn();
	void	FadeOutProcess();
	void	FadeOutRender();
protected:
	virtual bool ProcessPacket(Packet& pkt);
};
