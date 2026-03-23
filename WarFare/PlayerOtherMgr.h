#pragma once

#include <map>
#include <vector>

#include "PlayerOther.h"
#include "GameBase.h"
#include "GameProcedure.h"

typedef std::map<int, CPlayerOther*>::iterator it_UPC;
typedef std::map<int, CPlayerNPC*>::iterator it_NPC;
typedef std::map<int, CPlayerBase*>::iterator it_BPC;

typedef std::map<int, CPlayerOther*>::value_type val_UPC;
typedef std::map<int, CPlayerNPC*>::value_type val_NPC;
typedef std::map<int, CPlayerBase*>::value_type val_BPC;

class CPlayerOtherMgr : public CGameBase
{
public:
    std::map<int, CPlayerNPC*>     m_NPCs;
    std::map<int, CPlayerOther*>   m_UPCs;
    std::map<int, CPlayerNPC*>     m_Corpses;
    int                            m_iChrCountToRender;

public:
    bool             IsValidCharacter(CPlayerBase* pCharacter);
    void             Tick(const __Vector3& vPosPlayer);
    void             Render(float fSunAngle);

    void             NPCAdd(CPlayerNPC* pNPC);
    bool             NPCDelete(int iID);
    void             UPCAdd(CPlayerOther* pPlayer);
    bool             UPCDelete(int iID);

    CPlayerOther*    UPCGetByID(int iID, bool bFromAliveOnly);
    CPlayerNPC*      NPCGetByID(int iID, bool bFromAliveOnly);
    CPlayerNPC*      NPCGetByPos(const __Vector3& vPos);
    CPlayerNPC*      CharacterGetByID(int iID, bool bFromAliveOnly);
    CPlayerNPC*      CharacterGetByNearstEnemy(e_Nation eNation, const __Vector3& vPosPlayer);
    bool             CharacterDelete(int iID);

    CPlayerBase*     CorpseGetByID(int iID);
    void             CorpseRemove(CPlayerNPC* pCorpse, bool bRemoveImmediately = false);
    void             CorpseAdd(CPlayerNPC* pNPC);
    void             CorpseAdd(int iID);
    CPlayerNPC*      CorpseGetNearstNPC(bool bMustHaveItem, e_Nation eNation, const __Vector3& vPosPlayer);
    void             MoveToCorpsesForcely(CPlayerNPC* pNPC, bool bErase);

    CPlayerNPC*      Pick(int ixScreen, int iyScreen, int& iIDResult, __Vector3* pvPick = nullptr);
    CPlayerNPC*      PickNPC(int ixScreen, int iyScreen, int& iIDResult, __Vector3* pvPick = nullptr);
    CPlayerOther*    PickUPC(int ixScreen, int iyScreen, int& iIDResult, __Vector3* pvPick = nullptr);
    CPlayerNPC*      PickPrecisely(int ixScreen, int iyScreen, int& iIDResult, __Vector3* pvPick = nullptr);
    CPlayerNPC*      PickNPCPrecisely(int ixScreen, int iyScreen, int& iIDResult, __Vector3* pvPick = nullptr);
    CPlayerOther*    PickUPCPrecisely(int ixScreen, int iyScreen, int& iIDResult, __Vector3* pvPick = nullptr);
    CPlayerNPC*      PickAllPrecisely(int ixScreen, int iyScreen, int& iIDResult, __Vector3* pvPick);
    CPlayerNPC*      PickCorpse(int ixScreen, int iyScreen, int& iIDResult);
    static int       SortByCameraDistance(const void* pArg1, const void* pArg2);

    void             ReleaseUPCs();
    void             ReleaseNPCs();
    void             ReleaseCorpses();
    void             Release();

    CPlayerOtherMgr();
    virtual ~CPlayerOtherMgr();
};

inline CPlayerOther* CPlayerOtherMgr::UPCGetByID(int iID, bool bFromAliveOnly)
{
    it_UPC it = m_UPCs.find(iID);
    if(it != m_UPCs.end())
    {
        CPlayerOther* pUPC = it->second;
        if(bFromAliveOnly)
        {
            if(PSA_DEATH != pUPC->m_eState) return pUPC;
            else return nullptr;
        }
        else return pUPC;
    }
    else return nullptr;
}

inline CPlayerNPC* CPlayerOtherMgr::NPCGetByID(int iID, bool bFromAliveOnly)
{
    it_NPC it = m_NPCs.find(iID);
    if(it != m_NPCs.end())
    {
        CPlayerNPC* pNPC = it->second;
        if(bFromAliveOnly)
        {
            if(PSA_DEATH != pNPC->m_eState) return pNPC;
            else return nullptr;
        }
        else return pNPC;
    }
    else return nullptr;
}

inline CPlayerBase* CPlayerOtherMgr::CorpseGetByID(int iID)
{
    it_NPC it = m_Corpses.find(iID);
    if(it != m_Corpses.end()) return it->second;
    else return nullptr;
}

inline CPlayerNPC* CPlayerOtherMgr::CharacterGetByID(int iID, bool bFromAliveOnly)
{
    if(iID < 0) return nullptr;

    CPlayerNPC* pBPC = this->NPCGetByID(iID, bFromAliveOnly);
    if(nullptr == pBPC) pBPC = this->UPCGetByID(iID, bFromAliveOnly);

    return pBPC;
}

inline void CPlayerOtherMgr::UPCAdd(CPlayerOther* pUPC)
{
    it_UPC it = m_UPCs.find(pUPC->IDNumber());
    if(it == m_UPCs.end())
    {
        m_UPCs.insert(val_UPC(pUPC->IDNumber(), pUPC));
    }
    else
    {
        T_Delete(it->second);
        it->second = pUPC;
    }
}

inline bool CPlayerOtherMgr::UPCDelete(int iID)
{
    it_UPC it = m_UPCs.find(iID);
    if(it == m_UPCs.end()) return false;

    T_Delete(it->second);
    m_UPCs.erase(it);
    return true;
}

inline void CPlayerOtherMgr::NPCAdd(CPlayerNPC* pNPC)
{
    it_NPC it = m_NPCs.find(pNPC->IDNumber());
    if(it == m_NPCs.end())
    {
        m_NPCs.insert(val_NPC(pNPC->IDNumber(), pNPC));
    }
    else
    {
        T_Delete(it->second);
        it->second = pNPC;
    }
}

inline bool CPlayerOtherMgr::NPCDelete(int iID)
{
    it_NPC it = m_NPCs.find(iID);
    if(it == m_NPCs.end()) return false;

    T_Delete(it->second);
    m_NPCs.erase(it);
    return true;
}
