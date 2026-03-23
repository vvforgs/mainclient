#include "StdAfx.h"
#include "GameProcMain.h"
#include "GameProcedure.h"
#include "PlayerMySelf.h"
#include "PlayerOther.h"
#include "PlayerNPC.h"
#include "PlayerOtherMgr.h"
#include "UIManager.h"
#include "UIChat.h"
#include "UIMessageWnd.h"
#include "UIStateBar.h"
#include "UITargetBar.h"
#include "UICmd.h"
#include "UIInventory.h"
#include "UISkillTreeDlg.h"
#include "UIHotKeyDlg.h"
#include "UIPartyOrForce.h"
#include "UIVar.h"
#include "UITransactionDlg.h"
#include "UIDroppedItemDlg.h"
#include "UIWareHouseDlg.h"
#include "UINpcEvent.h"
#include "UINpcTalk.h"
#include "UIWarp.h"
#include "UIExitMenu.h"
#include "UIHelp.h"
#include "UINotice.h"
#include "UIClassChange.h"
#include "UINPCChangeEvent.h"
#include "UIPartyBBS.h"
#include "UIDead.h"
#include "UITradeBBS.h"
#include "UITradeBBSSelector.h"
#include "UITradeBBSEditDlg.h"
#include "UIInn.h"
#include "UICreateClanName.h"
#include "UIQuestMenu.h"
#include "UIQuestTalk.h"
#include "UICmdList.h"
#include "UICmdEdit.h"
#include "UIRepairTooltipDlg.h"
#include "UIUpgradeSelect.h"
#include "SubProcPerTrade.h"
#include "LightMgr.h"
#include "MagicSkillMng.h"
#include "WarMessage.h"
#include "APISocket.h"
#include "Packet.h"
#include "N3WorldManager.h"
#include "N3Terrain.h"
#include "N3SkyMng.h"
#include "N3Shape.h"
#include "N3ShapeExtra.h"
#include "N3Camera.h"
#include "N3Light.h"
#include "N3SndObj.h"
#include "N3SndMgr.h"
#include "N3FXMgr.h"
#include "N3FXBundle.h"
#include "LocalInput.h"
#include "resource.h"
#include "ItemRepairMgr.h"

#include <ctime>
#include <cstdlib>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

extern CPlayerOtherMgr* s_pOPMgr;

CGameProcMain::CGameProcMain()
{
	m_bLoadComplete = false;
	
	m_pSnd_Town = nullptr;
	m_pSnd_Battle = nullptr;
	
	m_pUICmd = new CUICmd();
	m_pUIChatDlg = new CUIChat();
	m_pUIChatDlg2 = new CUIChat();
	m_pUIMsgDlg = new CUIMessageWnd();
	m_pUIMsgDlg2 = new CUIMessageWnd();
	m_pUIStateBarAndMiniMap = new CUIStateBar();
	m_pUITargetBar = new CUITargetBar();
	m_pUIVar = new CUIVarious();
	m_pUIInventory = new CUIInventory();
	m_pUISkillTreeDlg = new CUISkillTreeDlg();
	m_pUIHotKeyDlg = new CUIHotKeyDlg();
	m_pUIPartyOrForce = new CUIPartyOrForce();
	m_pUITransactionDlg = new CUITransactionDlg();
	m_pUIDroppedItemDlg = new CUIDroppedItemDlg();
	m_pUIWareHouseDlg = new CUIWareHouseDlg();
	m_pUINpcEvent = new CUINpcEvent();
	m_pUINpcTalk = new CUINpcTalk();
	m_pUIWarp = new CUIWarp();
	m_pUIExitMenu = new CUIExitMenu();
	m_pUIHelp = new CUIHelp();
	m_pUINotice = new CUINotice();
	m_pUIClassChange = new CUIClassChange();
	m_pUINpcChange = new CUINPCChangeEvent();
	m_pUIPartyBBS = new CUIPartyBBS();
	m_pUIDead = new CUIDead();
	m_pUITradeBBS = new CUITradeBBS();
	m_pUITradeBBSSelector = new CUITradeBBSSelector();
	m_pUITradeBBSEdit = new CUITradeBBSEditDlg();
	m_pUIInn = new CUIInn();
	m_pUICreateClanName = new CUICreateClanName();
	m_pUIQuestMenu = new CUIQuestMenu();
	m_pUIQuestTalk = new CUIQuestTalk();
	m_pUICmdListDlg = new CUICmdList();
	m_pUICmdEditDlg = new CUICmdEdit();
	m_pUIRepairTooltip = new CUIRepairTooltipDlg();
	m_pUIItemREDlg = new CUITransactionDlg();
	m_pUIKnightsOp = new CUIKnightsOperation();
	m_pUIUpgradeSelect = new CUIUpgradeSelect();
	
	m_pTargetSymbol = new CN3Shape();
	m_pLightMgr = new CLightMgr();
	m_pMagicSkillMng = new CMagicSkillMng();
	m_pSubProcPerTrade = new CSubProcPerTrade();
	m_pWarMessage = new CWarMessage();
	
	m_bIsExitCanceled = FALSE;
	m_fExitTimer = 0.0f;
	m_eExitType = EXIT_TYPE_NONE;
	m_iExitTimeRemaining = EXIT_TIME_AFTER_BATTLE;
	
	m_iJoinReqClan = 0;
	m_iJoinReqClanRequierID = 0;
	
	m_fLBClickTime = 0.0f;
	m_fRequestGameSave = 300.0f;
}

CGameProcMain::~CGameProcMain()
{
	delete m_pUICmd;
	delete m_pUIChatDlg;
	delete m_pUIChatDlg2;
	delete m_pUIMsgDlg;
	delete m_pUIMsgDlg2;
	delete m_pUIStateBarAndMiniMap;
	delete m_pUITargetBar;
	delete m_pUIVar;
	delete m_pUIInventory;
	delete m_pUISkillTreeDlg;
	delete m_pUIHotKeyDlg;
	delete m_pUIPartyOrForce;
	delete m_pUITransactionDlg;
	delete m_pUIDroppedItemDlg;
	delete m_pUIWareHouseDlg;
	delete m_pUINpcEvent;
	delete m_pUINpcTalk;
	delete m_pUIWarp;
	delete m_pUIExitMenu;
	delete m_pUIHelp;
	delete m_pUINotice;
	delete m_pUIClassChange;
	delete m_pUINpcChange;
	delete m_pUIPartyBBS;
	delete m_pUIDead;
	delete m_pUITradeBBS;
	delete m_pUITradeBBSSelector;
	delete m_pUITradeBBSEdit;
	delete m_pUIInn;
	delete m_pUICreateClanName;
	delete m_pUIQuestMenu;
	delete m_pUIQuestTalk;
	delete m_pUICmdListDlg;
	delete m_pUICmdEditDlg;
	delete m_pUIRepairTooltip;
	delete m_pUIItemREDlg;
	delete m_pUIKnightsOp;
	delete m_pUIUpgradeSelect;
	
	delete m_pTargetSymbol;
	delete m_pLightMgr;
	delete m_pMagicSkillMng;
	delete m_pSubProcPerTrade;
	delete m_pWarMessage;
	
	ReleaseSound();
}

void CGameProcMain::Release()
{
	CGameProcedure::Release();
	
	s_pOPMgr->Release();
	
	m_pUICmd->Release();
	m_pUIChatDlg->Release();
	m_pUIChatDlg2->Release();
	m_pUIMsgDlg->Release();
	m_pUIMsgDlg2->Release();
	m_pUIStateBarAndMiniMap->Release();
	m_pUITargetBar->Release();
	m_pUIVar->Release();
	m_pUIInventory->Release();
	m_pUISkillTreeDlg->Release();
	m_pUIHotKeyDlg->Release();
	m_pUIPartyOrForce->Release();
	m_pUITransactionDlg->Release();
	m_pUIDroppedItemDlg->Release();
	m_pUIWareHouseDlg->Release();
	m_pUINpcEvent->Release();
	m_pUINpcTalk->Release();
	m_pUIWarp->Release();
	m_pUIExitMenu->Release();
	m_pUIHelp->Release();
	m_pUINotice->Release();
	m_pUIClassChange->Release();
	m_pUINpcChange->Release();
	m_pUIPartyBBS->Release();
	m_pUIDead->Release();
	m_pUITradeBBS->Release();
	m_pUITradeBBSSelector->Release();
	m_pUITradeBBSEdit->Release();
	m_pUIInn->Release();
	m_pUICreateClanName->Release();
	m_pUIQuestMenu->Release();
	m_pUIQuestTalk->Release();
	m_pUICmdListDlg->Release();
	m_pUICmdEditDlg->Release();
	m_pUIRepairTooltip->Release();
	m_pUIItemREDlg->Release();
	m_pUIKnightsOp->Release();
	m_pUIUpgradeSelect->Release();
	
	m_pTargetSymbol->Release();
	m_pLightMgr->Release();
	m_pMagicSkillMng->Release();
	m_pSubProcPerTrade->Release();
	m_pWarMessage->Release();
	
	ReleaseSound();
	
	m_bLoadComplete = false;
	
	m_bIsExitCanceled = FALSE;
	m_fExitTimer = 0.0f;
	m_eExitType = EXIT_TYPE_NONE;
	m_iExitTimeRemaining = EXIT_TIME_AFTER_BATTLE;
	
	m_iJoinReqClan = 0;
	m_iJoinReqClanRequierID = 0;
	
	m_SetNPCID.clear();
	m_SetUPCID.clear();
}

bool CGameProcMain::Init(CGameProcedure* pProcPrev)
{
	if(false == CGameProcedure::Init(pProcPrev)) return false;
	
	this->InitUI();
	
	return true;
}

void CGameProcMain::Tick()
{
	CGameProcedure::Tick();
	
	if(!m_bLoadComplete) return;
	
	s_pPlayer->Tick();
	s_pOPMgr->Tick();
	m_pMagicSkillMng->Tick();
	
	this->UpdateUI_MiniMap();
	this->UpdateUI_TargetBar();
	this->UpdateBGM();
	this->UpdateCameraAndLight();
	
	if(m_eExitType != EXIT_TYPE_NONE)
	{
		m_fExitTimer += s_fSecPerFrm;
		if(m_fExitTimer >= 1.0f)
		{
			m_fExitTimer = 0.0f;
			m_iExitTimeRemaining--;
			
			if(m_iExitTimeRemaining <= 0)
			{
				if(m_eExitType == EXIT_TYPE_GAME_END)
				{
					PostMessage(s_hWndBase, WM_DESTROY, 0, 0);
				}
				else if(m_eExitType == EXIT_TYPE_GO_SELECT)
				{
					this->MsgSend_GameSave();
					CGameProcedure::MsgSend_CharacterSelect();
				}
				m_eExitType = EXIT_TYPE_NONE;
			}
			else
			{
				char szBuf[128] = "";
				std::string szFmt;
				_LoadStringFromResource(IDS_EXITING_GAME, szFmt);
				sprintf(szBuf, szFmt.c_str(), m_iExitTimeRemaining);
				
				if(m_pUIChatDlg)
					m_pUIChatDlg->AddChatMsg(N3_CHAT_NORMAL, szBuf, 0xFFFF0000);
			}
		}
	}
	
	m_fRequestGameSave += s_fSecPerFrm;
}

void CGameProcMain::Render()
{
	if(s_pWorldMgr->GetActiveWorld())
		s_pWorldMgr->GetActiveWorld()->Render();
	
	s_pOPMgr->Render();
	
	if(s_pPlayer->m_iIDTarget >= 0)
	{
		CPlayerNPC* pTarget = s_pOPMgr->CharacterGetByID(s_pPlayer->m_iIDTarget, true);
		if(pTarget && pTarget->IsAlive())
		{
			__Vector3 vPos = pTarget->Position();
			vPos.y += pTarget->Height() + 0.5f;
			m_pTargetSymbol->SetPos(vPos);
			m_pTargetSymbol->Tick();
			m_pTargetSymbol->Render();
		}
	}
	
	s_pUIMgr->Render();
}

bool CGameProcMain::ProcessPacket(Packet& pkt)
{
	uint8_t byCommand = pkt.read<uint8_t>();
	
	switch(byCommand)
	{
	case WIZ_MYINFO:
		MsgRecv_MyInfo(pkt);
		break;
	case WIZ_CHAT:
		MsgRecv_Chat(pkt);
		break;
	case WIZ_MOVE:
		MsgRecv_UserMove(pkt);
		break;
	case WIZ_ROTATE:
		MsgRecv_Rotation(pkt);
		break;
	case WIZ_REGENE:
		MsgRecv_Regen(pkt);
		break;
	case WIZ_TIME:
		MsgRecv_Time(pkt);
		break;
	case WIZ_WEATHER:
		MsgRecv_Weather(pkt);
		break;
	case WIZ_USER_IN_OUT:
		MsgRecv_UserInOut(pkt);
		break;
	case WIZ_NPC_IN_OUT:
		MsgRecv_NPCInOut(pkt);
		break;
	case WIZ_REGIONCHANGE:
		{
			uint8_t byType = pkt.read<uint8_t>();
			if(0x01 == byType)
				MsgRecv_UserInAndRequest(pkt);
			else if(0x02 == byType)
				MsgRecv_NPCInAndRequest(pkt);
		}
		break;
	case WIZ_REQ_USERIN:
		MsgRecv_UserInRequested(pkt);
		break;
	case WIZ_REQ_NPCIN:
		MsgRecv_NPCInRequested(pkt);
		break;
	case WIZ_ATTACK:
		MsgRecv_Attack(pkt);
		break;
	case WIZ_DEAD:
		MsgRecv_Dead(pkt);
		break;
	case WIZ_ITEM_MOVE:
		MsgRecv_ItemMove(pkt);
		break;
	case WIZ_ITEM_WEIGHT:
		MsgRecv_ItemWeightChange(pkt);
		break;
	case WIZ_USERLOOK_CHANGE:
		MsgRecv_UserLookChange(pkt);
		break;
	case WIZ_ITEM_DROP:
		MsgRecv_ItemBundleDrop(pkt);
		break;
	case WIZ_ITEM_BUNDLE_OPEN:
		MsgRecv_ItemBundleOpen(pkt);
		break;
	case WIZ_ITEM_REPAIR:
		MsgRecv_ItemRepair(pkt);
		break;
	case WIZ_ITEM_COUNT_CHANGE:
		MsgRecv_ItemCountChange(pkt);
		break;
	case WIZ_ITEM_DESTROY:
		MsgRecv_ItemDestroy(pkt);
		break;
	case WIZ_HP_CHANGE:
		MsgRecv_MyInfo_HP(pkt);
		break;
	case WIZ_MSP_CHANGE:
		MsgRecv_MyInfo_MSP(pkt);
		break;
	case WIZ_EXP_CHANGE:
		MsgRecv_MyInfo_EXP(pkt);
		break;
	case WIZ_LEVEL_CHANGE:
		MsgRecv_MyInfo_LevelChange(pkt);
		break;
	case WIZ_LOYALTY_CHANGE:
		MsgRecv_MyInfo_RealmPoint(pkt);
		break;
	case WIZ_POINT_CHANGE:
		MsgRecv_MyInfo_PointChange(pkt);
		break;
	case WIZ_TARGET_HP:
		MsgRecv_TargetHP(pkt);
		break;
	case WIZ_NPC_EVENT:
		MsgRecv_NpcEvent(pkt);
		break;
	case WIZ_ITEM_TRADE:
		{
			uint8_t bySub = pkt.read<uint8_t>();
			if(N3_SP_ITEM_TRADE_START == bySub)
				MsgRecv_ItemTradeStart(pkt);
			else
				MsgRecv_ItemTradeResult(pkt);
		}
		break;
	case WIZ_ZONE_CHANGE:
		MsgRecv_ZoneChange(pkt);
		break;
	case WIZ_STATE_CHANGE:
		MsgRecv_UserState(pkt);
		break;
	case WIZ_NOTICE:
		MsgRecv_Notice(pkt);
		break;
	case WIZ_PARTY_OR_FORCE:
		MsgRecv_PartyOrForce(pkt);
		break;
	case WIZ_EXCHANGE:
		MsgRecv_PerTrade(pkt);
		break;
	case WIZ_SKILLCHANGE:
		MsgRecv_SkillChange(pkt);
		break;
	case WIZ_MAGIC_PROCESS:
		MsgRecv_MagicProcess(pkt);
		break;
	case WIZ_CLASS_CHANGE:
		MsgRecv_ClassChange(pkt);
		break;
	case WIZ_OBJECT_EVENT:
		MsgRecv_ObjectEvent(pkt);
		break;
	case WIZ_DURABILITY_CHANGE:
		MsgRecv_DurabilityChange(pkt);
		break;
	case WIZ_KNIGHTS:
		MsgRecv_Knights(pkt);
		break;
	case WIZ_KNIGHTS_LIST:
		MsgRecv_KnightsListBasic(pkt);
		break;
	case WIZ_CONTINOUS_PACKET:
		MsgRecv_ContinousPacket(pkt);
		break;
	case WIZ_WAREHOUSE:
		MsgRecv_WareHouse(pkt);
		break;
	case WIZ_NPC_CHANGE:
		MsgRecv_NpcChangeOpen(pkt);
		break;
	case WIZ_NOAH_CHANGE:
		MsgRecv_NoahChange(pkt);
		break;
	case WIZ_WARP_LIST:
		MsgRecv_WarpList(pkt);
		break;
	case WIZ_CORPSE:
		MsgRecv_Corpse(pkt);
		break;
	case WIZ_ITEM_UPGRADE:
		MsgRecv_ItemUpgrade(pkt);
		break;
	default:
		return CGameProcedure::ProcessPacket(pkt);
	}
	
	return true;
}
