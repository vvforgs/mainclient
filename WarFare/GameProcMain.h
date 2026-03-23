#pragma once

#include "GameProcedure.h"
#include <set>

class Packet;

typedef std::set<int>::iterator it_ID;
typedef std::pair<it_ID, bool> pair_ID;

class CGameProcMain : public CGameProcedure
{
    friend class CGameProcedure;
protected:
    std::set<int> m_SetNPCID;
    std::set<int> m_SetUPCID;

public:
#ifdef _N3_64GRID_
    CServerMesh* m_pSMesh;
#endif
    class CUIInventory* m_pUIInventory;
    class CUIVarious* m_pUIVar;
    class CUIChat* m_pUIChatDlg;
    class CUIMessageWnd* m_pUIMsgDlg;
    class CUIChat2* m_pUIChatDlg2;
    class CUIMessageWnd2* m_pUIMsgDlg2;
    class CUIStateBar* m_pUIStateBarAndMiniMap;
    class CUICmd* m_pUICmd;
    class CUITargetBar* m_pUITargetBar;
    class CUICmdList* m_pUICmdListDlg;
    class CUICmdEdit* m_pUICmdEditDlg;
    class CUITransactionDlg* m_pUITransactionDlg;
    class CUIDroppedItemDlg* m_pUIDroppedItemDlg;
    class CSubProcPerTrade* m_pSubProcPerTrade;
    class CUIHelp* m_pUIHelp;
    class CUIPartyOrForce* m_pUIPartyOrForce;
    class CUISkillTreeDlg* m_pUISkillTreeDlg;
    class CUIHotKeyDlg* m_pUIHotKeyDlg;
    class CUINotice* m_pUINotice;
    class CUIClassChange* m_pUIClassChange;
    class CUINPCEvent* m_pUINpcEvent;
    class CUIItemExchange* m_pUIItemREDlg;
    class CUIRepairTooltipDlg* m_pUIRepairTooltip;
    class CUIWareHouseDlg* m_pUIWareHouseDlg;
    class CUIInn* m_pUIInn;
    class CUICreateClanName* m_pUICreateClanName;
    class CUIExitMenu* m_pUIExitMenu;
    class CUIKnightsOperation* m_pUIKnightsOp;
    class CUIPartyBBS* m_pUIPartyBBS;
    class CUITradeSellBBS* m_pUITradeBBS;
    class CUIQuestMenu* m_pUIQuestMenu;
    class CUIQuestTalk* m_pUIQuestTalk;
    class CUIDead* m_pUIDead;
    class CUITradeBBSSelector* m_pUITradeBBSSelector;
    class CUITradeBBSEditDlg* m_pUITradeBBSEdit;
    class CUIUpgradeSelect* m_pUIUpgradeSelect;
    class CN3Shape* m_pTargetSymbol;
    class CN3SndObjStream* m_pSnd_Town;
    class CN3SndObjStream* m_pSnd_Battle;
    class CMagicSkillMng* m_pMagicSkillMng;
    class CUINpcTalk* m_pUINpcTalk;
    class CUINPCChangeEvent* m_pUINpcChange;
    class CUIWarp* m_pUIWarp;
    class CWarMessage* m_pWarMessage;
    class CLightMgr* m_pLightMgr;

    bool m_bLoadComplete;
    float m_fMsgSendTimeMove;
    float m_fMsgSendTimeRot;
    float m_fPlayerYawSended;
    float m_fRequestGameSave;
    __Vector3 m_vPlayerPosSended;
    __Vector3 m_vMouseLBClickedPos;
    __Vector3 m_vMouseSkillPos;
    float m_fExitTimer;
    float m_fLBClickTime;
    int m_iJoinReqClan;
    int m_iJoinReqClanRequierID;
    int KM_COUNT;
    bool m_bIsExitCanceled;
    e_ExitType m_eExitType;
    int m_iExitTimeRemaining;
    float m_fMBRotateTime;

protected:
    bool ProcessPacket(Packet& pkt) override;

    bool MsgRecv_CharacterSelect(Packet& pkt);
    int MsgRecv_VersionCheck(Packet& pkt);

    bool MsgRecv_MyInfo_All(Packet& pkt);
    void MsgRecv_MyInfo_HP(Packet& pkt);
    void MsgRecv_MyInfo_MSP(Packet& pkt);
    void MsgRecv_MyInfo_EXP(Packet& pkt);
    bool MsgRecv_MyInfo_LevelChange(Packet& pkt);
    void MsgRecv_MyInfo_RealmPoint(Packet& pkt);
    void MsgRecv_MyInfo_PointChange(Packet& pkt);

    bool MsgRecv_Chat(Packet& pkt);
    bool MsgRecv_UserMove(Packet& pkt);
    bool MsgRecv_Rotation(Packet& pkt);
    bool MsgRecv_Regen(Packet& pkt);
    void MsgRecv_Corpse(Packet& pkt);
    bool MsgRecv_Time(Packet& pkt);
    bool MsgRecv_Weather(Packet& pkt);

    bool MsgRecv_UserInAndRequest(Packet& pkt);
    bool MsgRecv_UserInRequested(Packet& pkt);
    bool MsgRecv_UserInOut(Packet& pkt);
    bool MsgRecv_UserIn(Packet& pkt, bool bWithFX = false);
    bool MsgRecv_UserOut(Packet& pkt);
    void MsgRecv_UserState(Packet& pkt);

    bool MsgRecv_NPCInAndRequest(Packet& pkt);
    bool MsgRecv_NPCInRequested(Packet& pkt);
    bool MsgRecv_NPCInOut(Packet& pkt);
    bool MsgRecv_NPCIn(Packet& pkt);
    bool MsgRecv_NPCOut(Packet& pkt);
    bool MsgRecv_NPCMove(Packet& pkt);

    bool MsgRecv_Attack(Packet& pkt);
    bool MsgRecv_Dead(Packet& pkt);

    bool MsgRecv_ItemMove(Packet& pkt);
    bool MsgRecv_ItemBundleDrop(Packet& pkt);
    bool MsgRecv_ItemBundleOpen(Packet& pkt);
    bool MsgRecv_ItemTradeStart(Packet& pkt);
    bool MsgRecv_ItemTradeResult(Packet& pkt);
    bool MsgRecv_ItemDroppedGetResult(Packet& pkt);
    bool MsgRecv_ItemWeightChange(Packet& pkt);

    bool MsgRecv_UserLookChange(Packet& pkt);

    void MsgRecv_TargetHP(Packet& pkt);

    void MsgRecv_ZoneChange(Packet& pkt);

    void MsgRecv_Notice(Packet& pkt);
    void MsgRecv_PartyOrForce(Packet& pkt);
    void MsgRecv_PerTrade(Packet& pkt);

    void MsgRecv_SkillChange(Packet& pkt);
    void MsgRecv_MagicProcess(Packet& pkt);
    void MsgRecv_ClassChange(Packet& pkt);
    void MsgRecv_ClassPromotion(Packet& pkt);

    void MsgRecv_ObjectEvent(Packet& pkt);

    void MsgRecv_DurabilityChange(Packet& pkt);
    void MsgRecv_NpcEvent(Packet& pkt);

    void MsgRecv_Knights(Packet& pkt);
    void MsgRecv_KnightsListBasic(Packet& pkt);

    void MsgRecv_CompressedPacket(Packet& pkt);
    void MsgRecv_ContinousPacket(Packet& pkt);

    void MsgRecv_ItemRepair(Packet& pkt);
    void MsgRecv_ItemCountChange(Packet& pkt);
    void MsgRecv_ItemDestroy(Packet& pkt);

    void MsgRecv_WareHouse(Packet& pkt);
    void MsgRecv_WareHouseOpen(Packet& pkt);

    void MsgRecv_NpcChangeOpen(Packet& pkt);
    void MsgRecv_AllPointInit(Packet& pkt);
    void MsgRecv_SkillPointInit(Packet& pkt);
    void MsgRecv_PointChangePriceQueryRequest(Packet& pkt);

    void MsgRecv_NoahChange(Packet& pkt);
    void MsgRecv_WarpList(Packet& pkt);

    void MsgRecv_Knights_Create(Packet& pkt);
    void MsgRecv_Knights_Withdraw(Packet& pkt);
    void MsgRecv_Knights_Join(Packet& pkt);
    void MsgRecv_Knights_Leave(Packet& pkt);
    void MsgRecv_Knights_AppointViceChief(Packet& pkt);
    void MsgRecv_Knights_MemberInfoAll(Packet& pkt);
    void MsgRecv_Knights_GradeChangeAll(Packet& pkt);
    void MsgRecv_Knights_Duty_Change(Packet& pkt);
    void MsgRecv_Knigts_Join_Req(Packet& pkt);
    void MsgRecv_ItemUpgrade(Packet& pkt);

public:
    void ProcessUIKeyInput(bool bEnable = true);
    bool OnMouseMove(POINT ptCur, POINT ptPrev);
    bool OnMouseLbtnDown(POINT ptCur, POINT ptPrev);
    bool OnMouseLBtnPressd(POINT ptCur, POINT ptPrev);
    bool OnMouseLBtnPress(POINT ptCur, POINT ptPrev);
    bool OnMouseLDBtnPress(POINT ptCur, POINT ptPrev);
    bool OnMouseRbtnDown(POINT ptCur, POINT ptPrev);
    bool OnMouseRBtnPressd(POINT ptCur, POINT ptPrev);
    bool OnMouseRBtnPress(POINT ptCur, POINT ptPrev);
    bool OnMouseRDBtnPress(POINT ptCur, POINT ptPrev);

    void ControlViewVDegree(int16_t sValue);
    void PlayBGM_Town();
    void PlayBGM_Battle();

    void DoCommercialTransaction(int iTradeID);

    const __InfoPartyOrForce* PartyOrForceConditionGet(bool& bIAmLeader, bool& bIAmMember, int& iMemberIndex, class CPlayerBase*& pTarget);
    void TargetSelect(int iID, bool bMustAlive);
    void TargetSelect(class CPlayerNPC* pTarget);

    void CommandToggleUIChat();
    void CommandToggleUIMsgWnd();

    bool CommandToggleUIInventory();
    bool CommandToggleUIState();
    bool CommandToggleAttackContinous();
    bool CommandToggleMoveContinous();
    bool CommandToggleWalkRun();
    bool CommandToggleUISkillTree();
    bool CommandToggleUIMiniMap();
    bool CommandToggleCmdList();
    bool OpenCmdEdit(std::string msg);

    void CommandMove(e_MoveDirection eMD, bool bStartOrEnd);
    void CommandEnableAttackContinous(bool bEnable, CPlayerBase* pTarget);
    void CommandCameraChange();
    void CommandSitDown(bool bLimitInterval, bool bSitDown, bool bImmediately = false);

    void CommandTargetSelect_NearstEnemy();
    void CommandTargetSelect_NearstOurForce();

    void CloseUIs();

    void NoahTrade(uint8_t bType, uint32_t dwGoldOffset, uint32_t dwGold);

    void MsgOutput(const std::string& szMsg, D3DCOLOR crMsg);

    void InitZone(int iZone, const __Vector3& vPosPlayer);
    void InitUI();
    void InitPlayerPosition(const __Vector3& vPos);

    void MsgSend_Continous();
    void MsgSend_Attack(int iTargetID, float fInterval, float fDistance);
    void MsgSend_Move(bool bMove, bool bContinous);
    void MsgSend_Rotation();
    void MsgSend_Chat(enum e_ChatMode eMode, const std::string& szChat);
    void MsgSend_ChatSelectTarget(const std::string& szTargetID);
    void MsgSend_Regen();
    bool MsgSend_RequestItemBundleOpen(CPlayerNPC* pCorpse);
    void MsgSend_RequestTargetHP(int16_t siIDTarget, uint8_t byUpdateImmediately);
    void MsgSend_GameStart();
    bool MsgSend_NPCEvent(int16_t siIDTarget);
    void MsgSend_NPCInRequest(int iID);
    void MsgSend_UserInRequest(int iID);
    void MsgSend_Warp();
    void MsgSend_StateChange(enum e_SubPacket_State eSP, int iState);
    void MsgSend_PerTradeReq(int iDestID, bool bNear = true);
    void MsgSend_SpeedCheck(bool bInit = false);

    void MsgSend_PartyOrForcePermit(int iPartyOrForce, bool bYesNo);
    void MsgSend_PartyOrForceLeave(int iPartyOrForce);
    bool MsgSend_PartyOrForceCreate(int iPartyOrForce, const std::string& szID);

    void MsgSend_ObjectEvent(int iEventID, int iNPCID);
    void MsgSend_Weather(int iWeather, int iPercent);
    void MsgSend_Time(int iHour, int iMin);
    void MsgSend_Administrator(enum e_SubPacket_Administrator eSP, const std::string& szID);

    void MsgSend_KnightsJoin(int iTargetID);
    void MsgSend_KnightsLeave(std::string& szName);
    void MsgSend_KnightsWithdraw();
    void MsgSend_KnightsAppointViceChief(std::string& szName);
    void MsgSend_KnightsJoinReq(bool bJoin);
    void MsgSend_PerTradeBBSReq(std::string szName, int iDestID);
    void MsgSend_CharacterSelect();

    void ProcessPlayerInclination();
    void ProcessLocalInput(uint32_t dwMouseFlags);

    void RequestExit();
    void ParseChattingCommand(const std::string& szCmd);

    void UpdateUI_PartyOrForceButtons();
    void UpdateUI_MiniMap();
    void UpdateUI_TargetBar();
    void UpdateBGM();
    void UpdateCameraAndLight();

    void RenderTarget();

    void Init();
    void Release();
    void ReleaseUIs();
    void ReleaseSound();

    void Tick();
    void Render();

    CGameProcMain();
    virtual ~CGameProcMain();
};
