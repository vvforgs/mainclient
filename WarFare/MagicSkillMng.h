#pragma once

#include "GameDef.h"
#include "GameBase.h"
#include <map>

typedef std::map<int, uint32_t>::value_type stlmapVAL_INT_DWORD;
typedef std::multimap<int, uint32_t>::value_type stlmultimapVAL_INT_DWORD;

class CMagicSkillMng : public CGameBase
{
public:
	class CGameProcMain* m_pGameProcMain;
	
	CN3TableBase<struct __TABLE_UPC_SKILL_TYPE_1>*	m_pTbl_Type_1;
	CN3TableBase<struct __TABLE_UPC_SKILL_TYPE_2>*	m_pTbl_Type_2;
	CN3TableBase<struct __TABLE_UPC_SKILL_TYPE_3>*	m_pTbl_Type_3;
	CN3TableBase<struct __TABLE_UPC_SKILL_TYPE_4>*	m_pTbl_Type_4;

	std::map<int, uint32_t>	m_MySelf;

	int						m_iTarget;
	__Vector3				m_vTargetPos;

	std::map<int, uint32_t>	m_MobList;
	
	std::multimap<int, uint32_t>	m_ListBuffTypeID;

	int						m_iBuffType;

	float					m_fAttackSpeed;
	float					m_fSpeed;

	int						m_iAC;
	int						m_iAttack;
	int						m_iMaxHP;
	int						m_iStr;
	int						m_iSta;
	int						m_iDex;
	int						m_iInt;
	int						m_iMAP;

	int						m_iFireR;
	int						m_iColdR;
	int						m_iLightningR;
	int						m_iMagicR;
	int						m_iDeseaseR;
	int						m_iPoisonR;

	int						m_iComboSkillID;
	int						m_iCurrStep;
	int						m_iNumStep;
	float					m_fComboTime;
		
	float					m_fRecastTime;
	float					m_fDelay;
		
	uint32_t				m_dwRegionMagicState;
	__TABLE_UPC_SKILL		m_dwRegionSkill;

	uint32_t				m_dwCastingStateNonAction;
	float					m_fCastTimeNonAction;
	uint32_t				m_dwNonActionMagicID;
	int						m_iNonActionMagicTarget;
	float					m_fRecastTimeNonAction;

	int						m_iMyRegionTargetFXID;

protected:
	bool	CheckValidCondition(int iTargetID, __TABLE_UPC_SKILL* pSkill);
	bool	CheckValidDistance(__TABLE_UPC_SKILL* pSkill, __Vector3 vTargetPos, float fTargetRadius);
	
	void	InitType4();

	void	StartSkillMagicAtTargetPacket(__TABLE_UPC_SKILL* pSkill, int16_t TargetID);
	void	StartSkillMagicAtPosPacket(__TABLE_UPC_SKILL* pSkill, __Vector3 vPos);
	
	void	ProcessCasting();
	void	ProcessCombo();

	void	MobCasting(__TABLE_UPC_SKILL* pSkill, int iSourceID);

	void	FlyingType2(__TABLE_UPC_SKILL* pSkill, int iSourceID, int iTargetID, int16_t* pData);

	void	EffectingType4(uint32_t dwMagicID);
	void	EffectingType3(uint32_t dwMagicID);
	bool	EffectingType1(uint32_t dwMagicID, int iSourceID, int iTargetID, int16_t* pData);

	int		AddIdx(uint32_t dwMagicID, int iNum=1);
	void	RemoveIdx(int idx);

	void	SuccessCast(__TABLE_UPC_SKILL* pSkill, CPlayerBase* pTarget);
	void	FailCast(__TABLE_UPC_SKILL* pSkill);
	
public:
	bool	CheckValidSkillMagic(__TABLE_UPC_SKILL* pSkill);
	void	StunMySelf(__TABLE_UPC_SKILL_TYPE_3* pType3);
	void	StopCastingByRatio();
	void	ClearDurationalMagic();
	D3DCOLOR	TraceColorGet(__TABLE_UPC_SKILL* pSkill);

	bool	IsPositiveMagic(uint32_t dwMagicID);
	bool	IsCasting();
	uint32_t	GetMagicID(int idx);
		
	bool	MsgSend_MagicProcess(int iTargetID, __TABLE_UPC_SKILL* pSkill);
	void	MsgRecv_Casting(Packet& pkt);
	void	MsgRecv_Flying(Packet& pkt);
	void	MsgRecv_Effecting(Packet& pkt);
	void	MsgRecv_Fail(Packet& pkt);
	void	MsgRecv_BuffType(Packet& pkt);
	
	void	Init();
	void	Tick();	

	CMagicSkillMng();
	CMagicSkillMng(CGameProcMain* pGameProcMain);
	virtual ~CMagicSkillMng();
};
