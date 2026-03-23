#pragma once

#include "N3Transform.h"

const uint32_t GETYPE_RAIN = 0x00000001;
const uint32_t GETYPE_SNOW = 0x00000002;

class CN3GlobalEffect : public CN3Transform  
{
public:
	CN3GlobalEffect();
	virtual ~CN3GlobalEffect();

public:
	void						SetActive(BOOL bActive) {m_bActive = bActive;}
protected:
	int							m_iVC;
	int							m_iIC;
	ID3D11Buffer*				m_pVB;
	ID3D11Buffer*				m_pIB;
	uint32_t					m_dwEffectType;
	BOOL						m_bActive;
	float						m_fFadeTime;
	float						m_fFadeTimeCur;
	int							m_iFadeMode;

public:
	virtual bool	NeedDelete() { if(m_iFadeMode < 0 && m_fFadeTimeCur >= m_fFadeTime) return true; return false; }
	virtual void	FadeSet(float fTimeToFade, bool bFadeIn);
	virtual void	Release();
	virtual void	Tick();
	virtual void	Render(__Vector3& vPos);
protected:

};
