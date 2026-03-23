#pragma once

#include "N3GlobalEffect.h"

class CN3GESnow : public CN3GlobalEffect  
{
protected:
	struct __SnowParticle
	{
		__Vector3	vPos;
		__Vector3	vOffset1, vOffset2, vOffset3;
		float		fRadius;
		float		fRadian;
	};

public:
	void SetVelocity(__Vector3& v) {m_vVelocity = v;}
protected:
	float		m_fWidth;
	float		m_fHeight;
	float		m_fSnowSize;
	__Vector3	m_vVelocity;
	CN3Texture*	m_pTex;
	__SnowParticle*	m_pSnowParticle;

public:
	void Release();
	void Tick();
	void Render(__Vector3& vPos);
	void Create(float fDensity, float fWidth, float fHeight, float fSnowSize, const __Vector3& vVelocity, float fTimeToFade = 3.0f);

	CN3GESnow();
	virtual ~CN3GESnow();

};
