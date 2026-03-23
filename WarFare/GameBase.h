#pragma once

#include "N3Base.h"
#include "GameDef.h"
#include "GameTables.h"
#include "N3TableBase.h"

class CGameBase : public CN3Base
{
#define ACT_WORLD s_pWorldMgr->GetActiveWorld()

public:
    static CN3TableBase<__TABLE_TEXTS> s_pTbl_Texts;
    static CN3TableBase<__TABLE_ZONE> s_pTbl_Zones;
    static CN3TableBase<__TABLE_UI_RESRC> s_pTbl_UI;
    static CN3TableBase<__TABLE_ITEM_BASIC> s_pTbl_Items_Basic;
    static CN3TableBase<__TABLE_ITEM_EXT> s_pTbl_Items_Exts[MAX_ITEM_EXTENSION];
    static CN3TableBase<__TABLE_PLAYER_LOOKS> s_pTbl_UPC_Looks;
    static CN3TableBase<__TABLE_PLAYER_LOOKS> s_pTbl_NPC_Looks;
    static CN3TableBase<__TABLE_UPC_SKILL> s_pTbl_Skill;
    static CN3TableBase<__TABLE_EXCHANGE_QUEST> s_pTbl_Exchange_Quest;
    static CN3TableBase<__TABLE_FX> s_pTbl_FXSource;
    static CN3TableBase<__TABLE_QUEST_MENU> s_pTbl_QuestMenu;
    static CN3TableBase<__TABLE_QUEST_TALK> s_pTbl_QuestTalk;

    static class CN3WorldManager* s_pWorldMgr;
    static class CPlayerOtherMgr* s_pOPMgr;
    static class CPlayerMySelf* s_pPlayer;
    
protected:
    static void StaticMemberInit();
    static void StaticMemberRelease();

public:
    static bool GetTextByAttrib(e_ItemAttrib eAttrib, std::string& szAttrib);
    static bool GetTextByClass(e_Class eClass, std::string& szText);
    static bool GetTextByItemClass(e_ItemClass eItemClass, std::string& szText);
    static bool GetTextByKnightsDuty(e_KnightsDuty eDuty, std::string& szText);
    static bool GetTextByNation(e_Nation eNation, std::string& szText);
    static bool GetTextByRace(e_Race eRace, std::string& szText);
    static D3DCOLOR GetIDColorByLevelDifference(int iLevelDiff);
    static e_Class_Represent GetRepresentClass(e_Class eClass);
    static e_ItemType MakeResrcFileNameForUPC(__TABLE_ITEM_BASIC* pItem, std::string* szResrcFN, std::string* szIconFN, e_PartPosition& ePartPosition, e_PlugPosition& ePlugPosition, e_Race eRace = RACE_UNKNOWN);

    class CPlayerBase* CharacterGetByID(int iID, bool bFromAlive);
    bool IsValidCharacter(CPlayerBase* pCharacter);
    
    CGameBase();
    virtual ~CGameBase();
};
