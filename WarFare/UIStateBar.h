#pragma once

#include "N3UIBase.h"
#include <list>

struct __PositionInfo
{
	__Vector3	vPos;
	int			iID;
	D3DCOLOR	crType;
};

struct __DurationMagicImg
{
	uint32_t		dwSkillID;
	class CN3UIDBCLButton* pIcon;
	float		fDuration;
};

typedef std::list<__PositionInfo>::iterator it_PositionInfo;
typedef std::list<__DurationMagicImg*>::iterator it_MagicImg;

class CUIStateBar : public CN3UIBase
{
protected:
	CN3UIString*	m_pText_HP;
	CN3UIString*	m_pText_MP;
	CN3UIString*	m_pText_Exp;

	CN3UIString*	m_pText_Position;
	CN3UIProgress*	m_pProgress_HP;
	CN3UIProgress*	m_pProgress_MSP;
	CN3UIProgress*	m_pProgress_ExpC;
	CN3UIProgress*	m_pProgress_ExpP;

	CN3UIBase*		m_pGroup_MiniMap;
	CN3UIImage*		m_pImage_Map;
	CN3UIButton*	m_pBtn_ZoomIn;
	CN3UIButton*	m_pBtn_ZoomOut;
	CN3UIButton*	m_pBtn_Quest;
	CN3UIButton*	m_pBtn_Power;

	CN3UIString*	m_pText_FPS;

	float			m_fZoom;
	float			m_fMapSizeX;
	float			m_fMapSizeZ;
	float			m_fYawPlayer;
	__Vector3		m_vPosPlayer;
	__Vector3		m_vViewPos;

	__VertexTransformedColor	m_vArrows[6];
	std::list<__PositionInfo>	m_Positions;
	std::list<__PositionInfo>	m_PositionsTop;

	std::list<__DurationMagicImg*> m_pMagic;

public:
	bool OnKeyPress(int iKey) override;
	uint32_t MouseProc(uint32_t dwFlags, const POINT& ptCur, const POINT& ptOld) override;
	void	AddMagic(__TABLE_UPC_SKILL* pSkill, float fDuration);
	void	DelMagic(__TABLE_UPC_SKILL* pSkill);
	void	ClearMagic();
	void	TickMagicIcon();
	void	TickMiniMap();

	bool	ToggleMiniMap();

	void	UpdateExp(uint64_t iExp, uint64_t iExpNext, bool bUpdateImmediately);
	void	UpdateMSP(int iMSP, int iMSPMax, bool bUpdateImmediately);
	void	UpdateHP(int iHP, int iHPMax, bool bUpdateImmediately);

	void UpdatePosition(const __Vector3& vPos, float fYaw);

	void ZoomSet(float fZoom);
	void PositionInfoAdd(int iID, const __Vector3& vPos, D3DCOLOR crID, bool bDrawTop);
	void PositionInfoClear();
	bool LoadMap(const std::string& szMiniMapFN, float fMapSizeX, float fMapSizeZ);

	bool	ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;

	void	Tick() override;
	void	Render() override;
	bool	Load(HANDLE hFile) override;

	void	Release() override;
	CUIStateBar();
	virtual ~CUIStateBar();
};
