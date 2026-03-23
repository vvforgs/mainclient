#pragma once

#include "GameBase.h"
#include "GameDef.h"
#include "Bitset.h"
#include "N3Chr.h"
#include <deque>
#include <string>

#define SHADOW_SIZE 32
#define SHADOW_PLANE_SIZE 4.6f
#define SHADOW_COLOR 0xa

const float TIME_CORPSE_REMAIN = 90.0f;
const float TIME_CORPSE_REMOVE = 10.0f;

class CDFont;
class CN3SndObj;

struct __InfoPlayerBase
{
    int         iID;
    std::string szID;
    D3DCOLOR    crID;
    e_Race      eRace;
    e_Nation    eNation;
    e_Class     eClass;
    int         iLevel;
    int         iHPMax;
    int         iHP;
    int         iAuthority;
    bool        bRenderID;

    void Init()
    {
        iID = 0;
        szID.clear();
        crID = 0;
        eRace = RACE_UNKNOWN;
        eNation = NATION_UNKNOWN;
        eClass = CLASS_UNKNOWN;
        iLevel = 0;
        iHPMax = 0;
        iHP = 0;
        iAuthority = 1;
        bRenderID = true;
    }
};

struct __InfoPlayerMySelf
{
    int         iZoneCur;
    int         iGold;
    int         iExp;
    int         iSP;
    int         iMPMax;
    int         iMP;
    int         iStr;
    int         iSta;
    int         iDex;
    int         iInt;
    int         iCha;
    int         iWeightMax;
    int         iWeightCur;
    int         iZoneTarget;
    int         iKnightsID;
    std::string szKnightsName;
    int         iKnightsGrade;
    int         iKnightsRank;
    int         iLoyalty;
    int         iLoyaltyMonthly;
    int         iBonus;
    int         iSkillPoint;
    int         iTotalHit;
    int         iTotalAc;
    int         iAttackRange;
    int         iSellingGroup;
    int         iContribution;
    int         iRank;
    int         iFace;
    int         iHair;
    int         iRankWeekly;
    int         iRankMonthly;
    int         iRankTotal;
    int         iRankClanWeekly;
    int         iRankClanMonthly;
    int         iRankClanTotal;

    void Init()
    {
        iZoneCur = 0;
        iGold = 0;
        iExp = 0;
        iSP = 0;
        iMPMax = 0;
        iMP = 0;
        iStr = 0;
        iSta = 0;
        iDex = 0;
        iInt = 0;
        iCha = 0;
        iWeightMax = 0;
        iWeightCur = 0;
        iZoneTarget = 0;
        iKnightsID = 0;
        szKnightsName.clear();
        iKnightsGrade = 0;
        iKnightsRank = 0;
        iLoyalty = 0;
        iLoyaltyMonthly = 0;
        iBonus = 0;
        iSkillPoint = 0;
        iTotalHit = 0;
        iTotalAc = 0;
        iAttackRange = 0;
        iSellingGroup = 0;
        iContribution = 0;
        iRank = 0;
        iFace = 0;
        iHair = 0;
        iRankWeekly = 0;
        iRankMonthly = 0;
        iRankTotal = 0;
        iRankClanWeekly = 0;
        iRankClanMonthly = 0;
        iRankClanTotal = 0;
    }
};

class CPlayerBase : public CGameBase
{
    friend class CPlayerBase;
    friend class CPlayerOtherMgr;

protected:
    e_PlayerType            m_ePlayerType;
    std::deque<e_Ani>       m_AnimationDeque;
    bool                    m_bAnimationChanged;

    CN3Chr                  m_Chr;
    __TABLE_PLAYER_LOOKS*   m_pLooksRef;
    __TABLE_ITEM_BASIC*     m_pItemPartBasics[PART_POS_COUNT];
    __TABLE_ITEM_EXT*       m_pItemPartExts[PART_POS_COUNT];
    __TABLE_ITEM_BASIC*     m_pItemPlugBasics[PLUG_POS_COUNT];
    __TABLE_ITEM_EXT*       m_pItemPlugExts[PLUG_POS_COUNT];

    CDFont*     m_pClanFont;
    CDFont*     m_pIDFont;
    CDFont*     m_pInfoFont;
    CDFont*     m_pBalloonFont;
    float       m_fTimeBalloon;

    e_StateAction   m_eState;
    e_StateAction   m_eStatePrev;
    e_StateAction   m_eStateNext;
    e_StateMove     m_eStateMove;
    e_StateDying    m_eStateDying;
    float           m_fTimeDying;

    D3DCOLORVALUE   m_cvDuration;
    float           m_fDurationColorTimeCur;
    float           m_fDurationColorTime;

    float   m_fFlickeringFactor;
    float   m_fFlickeringTime;

    float   m_fRotRadianPerSec;
    float   m_fMoveSpeedPerSec;

    float   m_fYawCur;
    float   m_fYawToReach;

    float   m_fYNext;
    float   m_fGravityCur;

    float   m_fScaleToSet;
    float   m_fScalePrev;

public:
    class CN3ShapeExtra*    m_pShapeExtraRef;

    int     m_iMagicAni;
    int     m_iIDTarget;
    int     m_iDroppedItemID;
    bool    m_bGuardSuccess;
    bool    m_bVisible;

    __InfoPlayerBase    m_InfoBase;
    __Vector3           m_vPosFromServer;

    float   m_fTimeAfterDeath;

    int     m_iSkillStep;
    float   m_fAttackDelta;
    float   m_fMoveDelta;
    __Vector3 m_vDirDying;

    bool        m_bSoundAllSet;
    CN3SndObj*  m_pSnd_Attack_0;
    CN3SndObj*  m_pSnd_Move;
    CN3SndObj*  m_pSnd_Struck_0;
    CN3SndObj*  m_pSnd_Breathe_0;
    CN3SndObj*  m_pSnd_Blow;

    float   m_fCastFreezeTime;

    CBitset     m_bitset[SHADOW_SIZE];
    __VertexT1  m_pvVertex[4];
    uint16_t    m_pIndex[6];
    __VertexT1  m_vTVertex[4];
    float       m_fShaScale;
    CN3Texture  m_N3Tex;
    static CN3SndObj* m_pSnd_MyMove;

    const __Matrix44 CalcShadowMtxBasicPlane(__Vector3 vOffs);
    void CalcPart(CN3CPart* pPart, int nLOD, __Vector3 vLP);
    void CalcPlug(CN3CPlugBase* pPlug, const __Matrix44* pmtxJoint, __Matrix44& mtxMV, __Vector3 vLP);

protected:
    void RenderShadow(float fSunAngle);

    virtual bool ProcessAttack(CPlayerBase* pTarget);

public:
    const __Matrix44* JointMatrixGet(int nJointIndex) { return m_Chr.MatrixGet(nJointIndex); }
    bool JointPosGet(int iJointIdx, __Vector3& vPos);

    e_PlayerType PlayerType() { return m_ePlayerType; }
    e_Race Race() { return m_InfoBase.eRace; }
    e_Nation Nation() { return m_InfoBase.eNation; }
    virtual void SetSoundAndInitFont(uint32_t dwFontFlag = 0UL);
    void SetSoundPlug(__TABLE_ITEM_BASIC* pItemBasic);
    void ReleaseSoundAndFont();
    void RegenerateCollisionMesh();
    e_StateAction State() { return m_eState; }
    e_StateMove StateMove() { return m_eStateMove; }

    e_ItemClass ItemClass_RightHand()
    {
        if(m_pItemPlugBasics[PLUG_POS_RIGHTHAND]) return (e_ItemClass)(m_pItemPlugBasics[PLUG_POS_RIGHTHAND]->byClass);
        else return ITEM_CLASS_UNKNOWN;
    }
    e_ItemClass ItemClass_LeftHand()
    {
        if(m_pItemPlugBasics[PLUG_POS_LEFTHAND]) return (e_ItemClass)(m_pItemPlugBasics[PLUG_POS_LEFTHAND]->byClass);
        else return ITEM_CLASS_UNKNOWN;
    }

    e_Ani JudgeAnimationBreath();
    e_Ani JudgeAnimationWalk();
    e_Ani JudgeAnimationRun();
    e_Ani JudgeAnimationWalkBackward();
    e_Ani JudgeAnimationAttack();
    e_Ani JudgeAnimationStruck();
    e_Ani JudgeAnimationGuard();
    e_Ani JudgeAnimationDying();
    e_Ani JudgetAnimationSpellMagic();

    bool IsDead() { return (PSA_DYING == m_eState || PSA_DEATH == m_eState); }
    bool IsAlive() { return !IsDead(); }
    bool IsMovingNow() { if(PSM_WALK == m_eStateMove || PSM_RUN == m_eStateMove || PSM_WALK_BACKWARD == m_eStateMove) return true; return false; }

    void AnimationAdd(e_Ani eAni, bool bImmediately);
    void AnimationClear() { m_AnimationDeque.clear(); }
    int AnimationCountRemain() { return m_AnimationDeque.size() + 1; }
    bool IsAnimationChange() { return m_bAnimationChanged; }

    bool Action(e_StateAction eState, bool bLooping, CPlayerBase* pTarget = nullptr, bool bForceSet = false);
    bool ActionMove(e_StateMove eMove);
    void ActionDying(e_StateDying eSD, const __Vector3& vDir);

    float Yaw() { return m_fYawCur; }
    float MoveSpeed() { return m_fMoveSpeedPerSec; }
    __Vector3 Position() const { return m_Chr.Pos(); }
    void PositionSet(const __Vector3& vPos, bool bForcely) { m_Chr.PosSet(vPos); if(bForcely) m_fYNext = vPos.y; }
    float Distance(const __Vector3& vPos) { return (m_Chr.Pos() - vPos).Magnitude(); }
    __Vector3 Scale() { return m_Chr.Scale(); }
    void ScaleSet(float fScale) { m_fScaleToSet = m_fScalePrev = fScale; m_Chr.ScaleSet(fScale, fScale, fScale); }
    void ScaleSetGradually(float fScale) { m_fScaleToSet = fScale; m_fScalePrev = m_Chr.Scale().y; }
    __Vector3 Direction();
    __Quaternion Rotation() { return m_Chr.Rot(); }
    void RotateTo(float fYaw, bool bImmediately);
    void RotateTo(CPlayerBase* pOther);
    float Height();
    float Radius();
    __Vector3 HeadPosition();
    __Vector3 RootPosition() { if(!m_Chr.m_MtxJoints.empty()) return m_Chr.m_MtxJoints[0].Pos(); return __Vector3(0,0,0); }
    int LODLevel() { return m_Chr.m_nLOD; }

    __Vector3 Max();
    __Vector3 Min();
    __Vector3 Center();

    void DurationColorSet(const _D3DCOLORVALUE& color, float fDurationTime);
    void FlickerFactorSet(float fAlpha);

    void InfoStringSet(const std::string& szInfo, D3DCOLOR crFont);
    void BalloonStringSet(const std::string& szBalloon, D3DCOLOR crFont);
    void IDSet(int iID, const std::string& szID, D3DCOLOR crID);
    virtual void KnightsInfoSet(int iID, const std::string& szName, int iGrade, int iRank);
    const std::string& IDString() { return m_InfoBase.szID; }
    int IDNumber() { return m_InfoBase.iID; }
    CPlayerBase* TargetPointerCheck(bool bMustAlive);

    bool CheckCollisionByBox(const __Vector3& v0, const __Vector3& v1, __Vector3* pVCol, __Vector3* pVNormal);
    bool CheckCollisionToTargetByPlug(CPlayerBase* pTarget, int nPlug, __Vector3* pVCol);

    virtual bool InitChr(__TABLE_PLAYER_LOOKS* pTbl);
    virtual void InitHair() {}
    virtual void InitFace() {}
    CN3CPart* Part(e_PartPosition ePos) { return m_Chr.Part(ePos); }
    CN3CPlugBase* Plug(e_PlugPosition ePos) { return m_Chr.Plug(ePos); }
    virtual CN3CPart* PartSet(e_PartPosition ePos, const std::string& szFN, __TABLE_ITEM_BASIC* pItemBasic, __TABLE_ITEM_EXT* pItemExt);
    virtual CN3CPlugBase* PlugSet(e_PlugPosition ePos, const std::string& szFN, __TABLE_ITEM_BASIC* pItemBasic, __TABLE_ITEM_EXT* pItemExt);
    virtual void DurabilitySet(e_ItemSlot eSlot, int iDurability);

    void TickYaw();
    void TickAnimation();
    void TickDurationColor();
    void TickSound();

    virtual void Tick();
    virtual void Render(float fSunAngle);
#ifdef _DEBUG
    virtual void RenderCollisionMesh() { m_Chr.RenderCollisionMesh(); }
#endif
    void RenderChrInRect(CN3Chr* pChr, const RECT& Rect);

    void Release();

    CPlayerBase();
    virtual ~CPlayerBase();

    int GetNPCOriginID() { if (m_pLooksRef) return m_pLooksRef->dwID; else return -1; }
};
