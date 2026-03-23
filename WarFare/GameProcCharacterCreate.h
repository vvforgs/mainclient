#pragma once

#include "GameProcedure.h"

enum e_ChrValue { CVAL_STR=0, CVAL_STA=1, CVAL_DEX=2, CVAL_INT=3, CVAL_CHA=4, CVAL_BONUS=5, CVAL_NUM=6 }; 
enum e_ErrorCharacterCreate {	ERROR_CHARACTER_CREATE_SUCCESS = 0,
								ERROR_CHARACTER_CREATE_NO_MORE_CHARACTER = 1,
								ERROR_CHARACTER_CREATE_INVALID_NATION_AND_INVALID_RACE = 2,
								ERROR_CHARACTER_CREATE_OVERLAPPED_ID = 3,
								ERROR_CHARACTER_CREATE_DB_CREATE = 4,
								ERROR_CHARACTER_CREATE_INVALID_NAME_HAS_SPECIAL_LETTER = 5, 
								ERROR_CHARACTER_CREATE_INVALID_NAME,
								ERROR_CHARACTER_CREATE_INVALID_RACE,
								ERROR_CHARACTER_CREATE_NOT_SUPPORTED_RACE,
								ERROR_CHARACTER_CREATE_INVALID_CLASS,
								ERROR_CHARACTER_CREATE_REMAIN_BONUS_POINT,
								ERROR_CHARACTER_CREATE_INVALID_STAT_POINT };

typedef struct __TABLE_NEW_CHR
{
	uint32_t		dwID;
	std::string	szName;
	int			iStr;
	int			iSta;
	int			iDex;
	int			iInt;
	int			iMAP;
	int			iBonus;
	uint32_t	dwIDK[12];
} TABLE_NEW_CHR;

const int TRIBE_NUM = 8;

class CGameProcCharacterCreate : public CGameProcedure  
{
public:
	class CUICharacterCreate*		m_pUICharacterCreate;
	RECT							m_rcChr;
	CN3TableBase<__TABLE_NEW_CHR>	m_Tbl_InitValue;

protected:
	virtual bool ProcessPacket(Packet& pkt);

public:
	void ReportErrorCharacterCreate(e_ErrorCharacterCreate eErr);
	bool MsgSendCharacterCreate();
	void RenderChr();
	void SetChr();
	void SetStats();
	
	void Release();
	void Init();
	void Tick();
	void Render();

	CGameProcCharacterCreate();
	virtual ~CGameProcCharacterCreate();
};
