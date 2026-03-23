#pragma once

#include "N3UIBase.h"

struct __IconItemSkill;

class CUIManager : public CN3UIBase  
{
protected:
	struct __RenderStateForUI
	{
		uint32_t dwZEnable, dwAlphaBlend, dwSrcBlend, dwDestBlend, dwFog;
		uint32_t dwMagFilter, dwMinFilter, dwMipFilter;
#ifdef _DEBUG
		BOOL	bSet;
#endif
	};
	
	static __RenderStateForUI s_sRSFU;
	uint32_t		m_dwMouseFlagsCur;
	bool		m_bEnableOperation;
	CN3UIBase*	m_pUIFocused;

public:
	bool		m_bDoneSomething;

public:
	void UserMoveHideUIs();
	CN3UIBase* GetEnableFocusTopUI(bool bVisible);
	static void	RenderStateRestore();
	static void	RenderStateSet();

	void	EnableOperationSet(bool bEnable) { m_bEnableOperation = bEnable; }
	bool	EnableOperation() { return m_bEnableOperation; }

	void		Release() override;
	void		Tick() override;
	uint32_t		MouseProc(uint32_t dwFlags, const POINT& ptCur, const POINT& ptOld) override;
	uint32_t		GetCurMouseFlags() { return m_dwMouseFlagsCur; }
	CN3UIBase*	GetFocusedUI() { return m_pUIFocused; }
	void		SetFocusedUI(CN3UIBase* pUI);
	CN3UIBase*	GetTopUI(bool bVisible);
	void		SetVisibleFocusedUI(CN3UIBase* pUI);
	CN3UIBase*	ReFocusUI();
	void		Render() override;
	void		ReorderChildList();

	bool		BroadcastIconDropMsg(__IconItemSkill* spItem);

	CUIManager();
	virtual ~CUIManager();
};
