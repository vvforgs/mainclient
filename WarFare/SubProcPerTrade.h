#pragma once

#include "N3Base.h"

enum e_PerTradeState
{
    PER_TRADE_STATE_NONE = 0,
    PER_TRADE_STATE_WAIT_FOR_REQ,
    PER_TRADE_STATE_WAIT_FOR_MY_DECISION_AGREE_OR_DISAGREE,
    PER_TRADE_STATE_NORMAL,
    PER_TRADE_STATE_ADD_AND_WAIT_FROM_SERVER,
    PER_TRARE_STATE_EDITTING,
    PER_TRADE_STATE_MY_TRADE_DECISION_DONE,
};

enum e_PerTradeResultCode
{
    PER_TRADE_RESULT_MY_DISAGREE = 0,
    PER_TRADE_RESULT_OTHER_DISAGREE,
    PER_TRADE_RESULT_MY_CANCEL,
};

enum e_PerTradeProceedCode
{
    PER_TRADE_RESULT_MY_AGREE = 0,
    PER_TRADE_RESULT_OTHER_AGREE,
};

enum e_PerTradeItemKindBackup
{
    PER_TRADE_ITEM_MONEY = 0,
    PER_TRADE_ITEM_OTHER,
};

const uint32_t dwGold = 900000000;

class CUIManager;
class CUIPerTradeDlg;
class CUITradeEditDlg;

#include "GameBase.h"

class CSubProcPerTrade : public CGameBase
{
protected:
    int m_iOtherID;
    int m_iGoldOffsetBackup;

    std::string m_szMsg;

public:
    CUIPerTradeDlg* m_pUIPerTradeDlg;
    CUITradeEditDlg* m_pUITradeEditDlg;

    e_PerTradeState m_ePerTradeState;
    e_PerTradeItemKindBackup m_ePerTradeItemKindBackup;

public:
    CSubProcPerTrade();
    virtual ~CSubProcPerTrade();

    void Release();

    void InitPerTradeDlg(CUIManager* pUIManager);

    void EnterWaitMsgFromServerStatePerTradeReq();
    void EnterWaitMsgFromServerStatePerTradeReq(std::string szName);
    void EnterWaitMyDecisionToPerTrade(int iOtherID);
    void LeavePerTradeState(e_PerTradeResultCode ePTRC);
    void ProcessProceed(e_PerTradeProceedCode ePTPC);

    void SecureCodeBegin();

    void PerTradeCoreStart();
    void PerTradeCoreInvDisable();

    void RequestItemCountEdit();
    void ItemCountEditOK();
    void ItemCountEditCancel();

    void FinalizePerTrade();
    void PerTradeCompleteSuccess();
    void PerTradeCompleteCancel();

    void PerTradeMyDecision();
    void PerTradeOtherDecision();

    void SecureJobStuffByMyDecision();

    void ReceiveMsgPerTradeReq(int iOtherID);
    void ReceiveMsgPerTradeAgree(uint8_t bResult);
    void ReceiveMsgPerTradeAdd(uint8_t bResult);
    void ReceiveMsgPerTradeOtherAdd(int iItemID, int iCount, int iDurability);
    void ReceiveMsgPerTradeOtherDecide();
    void ReceiveMsgPerTradeDoneSuccessBegin(int iTotalGold);
    void ReceiveMsgPerTradeDoneItemMove(uint8_t bItemPos, int iItemID, int iCount, int iDurability);
    void ReceiveMsgPerTradeDoneSuccessEnd();
    void ReceiveMsgPerTradeDoneFail();
    void ReceiveMsgPerTradeCancel();

    void ItemCountOK();
    void ItemCountCancel();
};
