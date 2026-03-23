#pragma once

#include "N3UIBase.h"
#include "N3UIArea.h"
#include "N3UIString.h"
#include "N3UIImage.h"
#include "N3UIButton.h"
#include "GameProcedure.h"

#include "GameDef.h"
#include "N3UIWndBase.h"

enum e_NpcTrade {	UI_BLACKSMITH = 1, UI_STORE, UI_INN	};

class CUITransactionDlg : public CN3UIWndBase
{
	friend class CUIInventory;

public:
	__IconItemSkill*		m_pMyTrade[MAX_ITEM_TRADE_PAGE][MAX_ITEM_TRADE];
	__IconItemSkill*		m_pMyTradeInv[MAX_ITEM_INVENTORY];
	CN3UIString*			m_pStrMyGold;

	int						m_iCurPage;
	int						m_iTradeID;
	int						m_iNpcID;
	CUIImageTooltipDlg*		m_pUITooltipDlg;

	CN3UIImage*				m_pUIInn;
	CN3UIImage*				m_pUIBlackSmith;
	CN3UIImage*				m_pUIStore;

	CN3UIButton*			m_pBtnClose;
	CN3UIButton*			m_pBtnPageUp;
	CN3UIButton*			m_pBtnPageDown;

protected:
	int					GetItemiOrder(__IconItemSkill* spItem, e_UIWND_DISTRICT eWndDist);
	RECT				GetSampleRect();

	e_UIWND_DISTRICT	GetWndDistrict(__IconItemSkill* spItem);

public:
	CUITransactionDlg();
	~CUITransactionDlg() override;
	void				Release() override;

	bool				OnKeyPress(int iKey) override;
	bool				Load(HANDLE hFile) override;
	void				SetVisibleWithNoSound(bool bVisible, bool bWork = false, bool bReFocus = false) override;
	void				SetVisible(bool bVisible) override;

	uint32_t			MouseProc(uint32_t dwFlags, const POINT& ptCur, const POINT& ptOld) override;
	bool				ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
	bool				OnMouseWheelEvent(short delta) override;
	void				Render() override;
	void				LeaveTransactionState();
	void				EnterTransactionState();

	void				InitIconWnd(e_UIWND eWnd) override;
	void				InitIconUpdate() override;

	__IconItemSkill*	GetHighlightIconItem(CN3UIIcon* pUIIcon) override;

	void				IconRestore();	

	bool				ReceiveIconDrop(__IconItemSkill* spItem, POINT ptCur) override;

	void				CancelIconDrop(__IconItemSkill* spItem) override;
	void				AcceptIconDrop(__IconItemSkill* spItem) override;

	void				SendToServerSellMsg(int itemID, uint8_t pos, int iCount);
	void				SendToServerBuyMsg(int itemID, uint8_t pos, int iCount);
	void				SendToServerMoveMsg(int itemID, uint8_t startpos, uint8_t destpos);

	void				ReceiveItemDropByTradeSuccess();

	CN3UIBase*			GetChildButtonByName(const std::string& szFN);

	void				ItemCountOK();
	void				ItemCountCancel();

	void				ItemMoveFromInvToThis();
	void				ItemMoveFromThisToInv();

	void				ReceiveResultTradeFromServer(uint8_t bResult, uint8_t bType, int	iMoney);
	void				ReceiveResultTradeMoveSuccess();
	void				ReceiveResultTradeMoveFail();

	void				ShowTitle(e_NpcTrade eNT);

	void				GoldUpdate();
};
