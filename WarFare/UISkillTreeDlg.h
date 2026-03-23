#pragma once

#include "GameDef.h"
#include "N3UIWndBase.h"
#include "N3UIButton.h"
#include "N3UIImage.h"
#include "N3UIString.h"

const int SKILL_DEF_BASIC = 0;
const int SKILL_DEF_SPECIAL0 = 1;
const int SKILL_DEF_SPECIAL1 = 2;
const int SKILL_DEF_SPECIAL2 = 3;
const int SKILL_DEF_SPECIAL3 = 4;

class CUISkillTreeDlg : public CN3UIWndBase
{
protected:
	bool		m_bOpenningNow;
	bool		m_bClosingNow;
	float		m_fMoveDelta;

	int			m_iRBtnDownOffs;

	CN3UIString*		m_pStr_info;
	CN3UIString*		m_pStr_skill_mp;
	CN3UIString*		m_pStr_skill_item0;
	CN3UIString*		m_pStr_skill_item1;

public:
	int					m_iCurKindOf;
	int					m_iCurSkillPage;

	int					m_iSkillInfo[MAX_SKILL_FROM_SERVER];
	__IconItemSkill*	m_pMySkillTree[MAX_SKILL_KIND_OF][MAX_SKILL_PAGE_NUM][MAX_SKILL_IN_PAGE];
	int					m_iCurInPageOffset[MAX_SKILL_KIND_OF];

protected:
	void				AllClearImageByName(const std::string& szFN, bool bTrueOrNot);
	RECT				GetSampleRect();
	void				PageButtonInitialize();
	bool				CheckSkillCanBeUse(__TABLE_UPC_SKILL* pUSkill);
public:
	void SetVisible(bool bVisible) override;
	CUISkillTreeDlg();
	~CUISkillTreeDlg() override;

	void				SetVisibleWithNoSound(bool bVisible, bool bWork = false, bool bReFocus = false) override;
	bool				OnKeyPress(int iKey) override;
	void				Release() override;
	void				Tick() override;
	uint32_t			MouseProc(uint32_t dwFlags, const POINT& ptCur, const POINT& ptOld) override;
	bool				ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;
	bool				OnMouseWheelEvent(short delta) override;
	void				Render() override;
	void				Open();
	void				Close();

	void				InitIconWnd(e_UIWND eWnd) override;
	void				InitIconUpdate() override;

	__IconItemSkill*	GetHighlightIconItem(CN3UIIcon* pUIIcon) override;
	int					GetSkilliOrder(__IconItemSkill* spSkill);

	void				AddSkillToPage(__TABLE_UPC_SKILL* pUSkill, int iOffset = 0, bool bHasLevelToUse = true);

	void				SetPageInIconRegion(int iKindOf, int iPageNum);
	void				SetPageInCharRegion();

	CN3UIImage*			GetChildImageByName(const std::string& szFN);
	CN3UIBase*			GetChildBaseByName(const std::string& szFN);
	CN3UIButton*		GetChildButtonByName(const std::string& szFN);

	void				PageLeft();
	void				PageRight();

	void				PointPushUpButton(int iValue);

	bool				HasIDSkill(int iID);
	void				ButtonVisibleStateSet();

	void				TooltipRenderEnable(__IconItemSkill* spSkill);
	void				TooltipRenderDisable();
	void				CheckButtonTooltipRenderEnable();
	void				ButtonTooltipRender(int iIndex);

	void				UpdateDisableCheck();
	int					GetIndexInArea(POINT pt);
};
