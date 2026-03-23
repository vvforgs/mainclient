#pragma once

#include "GameDef.h"
#include "N3UIWndBase.h"

#include "N3UIString.h"

class CUIHotKeyDlg : public CN3UIWndBase  
{
public:
	POINT				m_ptOffset;
	int					m_iCurPage;
	__IconItemSkill*	m_pMyHotkey[MAX_SKILL_HOTKEY_PAGE][MAX_SKILL_IN_HOTKEY];
	CN3UIString*		m_pTooltipStr[MAX_SKILL_IN_HOTKEY];
	CN3UIString*		m_pCountStr[MAX_SKILL_IN_HOTKEY];

	int					m_iSelectIndex;
	int					m_iSelectPage;

protected:
	RECT				GetSampleRect();

public:
	bool OnKeyPress(int iKey) override;
	void RenderSelectIcon(CN3UIIcon* pUIIcon);
	bool EffectTriggerByMouse();
	CUIHotKeyDlg();
	virtual ~CUIHotKeyDlg();
	void				Release() override;
	void				ReleaseItem();

	uint32_t			MouseProc(uint32_t dwFlags, const POINT& ptCur, const POINT& ptOld) override;
	bool				ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
	void				Render() override;
	void				Open();
	void				Close();

	void				InitIconWnd(e_UIWND eWnd) override;	
	void				InitIconUpdate() override;

	__IconItemSkill*	GetHighlightIconItem(CN3UIIcon* pUIIcon);

	void				SetHotKeyPage(int iPageNum);

	void				PageUp();
	void				PageDown();

	bool				CalcMoveOffset();
	int					GetAreaiOrder();

	void				DoOperate(__IconItemSkill*	pSkill);

	void				EffectTriggerByHotKey(int iIndex);

	void				CloseIconRegistry();
	void				ClassChangeHotkeyFlush();

	CN3UIString*		GetTooltipStrControl(int iIndex);
	CN3UIString*		GetCountStrControl(int iIndex);
	void				DisplayTooltipStr(__IconItemSkill* pSkill);
	void				DisableTooltipDisplay();
	void				DisplayCountStr(__IconItemSkill* pSkill);
	void				DisableCountStrDisplay();
	int					GetTooltipCurPageIndex(__IconItemSkill* pSkill);
	int					GetCountCurPageIndex(__IconItemSkill* pSkill);

	bool				IsSelectedSkillInRealIconArea();
	void				SetReceiveSelectedSkill(int iIndex);
	bool				GetEmptySlotIndex(int &iIndex);

	void				AllFactorClear();
	void				UpdateDisableCheck();

	bool				ReceiveIconDrop(__IconItemSkill* spItem, POINT ptCur);
};
