#pragma once

#include "GameDef.h"
#include "N3UIBase.h"

class CN3UIButton;
class CN3UIString;
class CN3UIImage;

const int MAX_RACE_SELECT = 4;
const int MAX_CLASS_SELECT = 4;
const int MAX_STATS = 5;

class CUICharacterCreate : public CN3UIBase
{
public:
	int				m_iBonusPoint;
	int				m_iMaxBonusPoint;

	CN3UIButton*	m_pBtn_Races[MAX_RACE_SELECT];
	CN3UIButton*	m_pBtn_Classes[MAX_CLASS_SELECT];
	CN3UIImage*		m_pImg_Disable_Classes[MAX_CLASS_SELECT];
	CN3UIImage*		m_pImg_Stats[MAX_STATS];
	CN3UIString*	m_pStr_Stats[MAX_STATS];
	CN3UIArea*		m_pArea_Stats[MAX_STATS];

	CN3UIString*	m_pStr_Desc;
	CN3UIString*	m_pStr_Bonus;

	CN3UIButton*	m_pBtn_Face_Left;
	CN3UIButton*	m_pBtn_Face_Right;
	CN3UIButton*	m_pBtn_Hair_Left;
	CN3UIButton*	m_pBtn_Hair_Right;

	CN3UIArea*		m_pArea_Character;

	CN3UIEdit*		m_pEdit_Name;

public:
	void			Reset();
	void			UpdateStats();
	void			UpdateRaceAndClassButtons(e_Race eRace);
	void			UpdateClassButtons(e_Class eClass);

	uint32_t		MouseProc(uint32_t dwFlags, const POINT& ptCur, const POINT& ptOld) override;
	bool			Load(HANDLE hFile) override;
	void			Release() override;
	bool			ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;

	CUICharacterCreate();
	virtual ~CUICharacterCreate();
};
