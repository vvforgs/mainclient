#pragma once

#include <list>
#include "PlayerBase.h"

class CPlayerMySelf : public CPlayerBase
{
protected:
    bool        m_bRunning;
    float       m_fAttackTimeRecent;

    __Vector3   m_vCollisionOffsets[3];

public:    
    __InfoPlayerMySelf    m_InfoExt;
    CN3Chr                m_ChrInv;
    bool                  m_bMoveContinous;
    bool                  m_bAttackContinous;
    bool                  m_bSitDown;
    bool                  m_bRecruitParty;

    bool      m_bStun;
    float     m_fStunTime;

    int       m_iSendRegeneration;
    bool      m_bTempMoveTurbo;

    uint32_t  m_dwMagicID;
    float     m_fCastingTime;
    
    class CN3Shape*   m_pObjectTarget;

    bool      m_bTargetOrPosMove;
    int       m_iMoveTarget;
    __Vector3 m_vTargetPos;
    void      SetMoveTargetID(int iID);
    void      SetMoveTargetPos(__Vector3 vPos);

public:    
    void    TargetOrPosMove();
    void    Stun(float fTime);
    void    StunRelease();

    float   MoveSpeedCalculationAndCheckCollision();

    void    InitFace() override;
    void    InitHair() override;
    void    KnightsInfoSet(int iID, const std::string& szName, int iGrade, int iRank) override;
    void    SetSoundAndInitFont(uint32_t dwFontFlag = 0UL) override;

    float   AttackableDistance(CPlayerBase* pTarget);
    float   DistanceExceptRadius(CPlayerBase* pTarget);
    bool    IsAttackableTarget(CPlayerBase* pTarget, bool bMesureAngle = true);
    bool    IsRunning() { return m_bRunning; }
    bool    CheckCollision();
    
    bool          InitChr(__TABLE_PLAYER_LOOKS* pTblUPC) override;
    CN3CPart*     PartSet(e_PartPosition ePos, const std::string& szFN, __TABLE_ITEM_BASIC* pItemBasic, __TABLE_ITEM_EXT* pItemExt) override;
    CN3CPlugBase* PlugSet(e_PlugPosition ePos, const std::string& szFN, __TABLE_ITEM_BASIC* pItemBasic, __TABLE_ITEM_EXT* pItemExt) override;

    void    Tick() override;
    void    Render(float fSunAngle) override;

    __Vector3 NextPos(float fTimeAfter);
    void      RotAdd(const float fRotRadianPerSec);
    
    bool    ToggleAttackContinous();
    bool    ToggleRunMode();
    void    ToggleMoveMode();

    void    InventoryChrRender(const RECT& Rect);
    void    ChrCreateChrRender(const RECT& Rect);
    void    InventoryChrTick();
    void    InventoryChrAnimationInitialize();

    void    Release() override;
    CPlayerMySelf();
    virtual ~CPlayerMySelf();
};
