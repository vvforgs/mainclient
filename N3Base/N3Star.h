#pragma once

#include "N3Base.h"

constexpr int MAX_STAR = 200;

class CN3Star : public CN3Base
{
public:
	CN3Star();
	virtual ~CN3Star();

	int		GetNumStar() const {return m_iCurNumStar;}
protected:
	int		m_iCurNumStar;
	int		m_iNextNumStar;
	float	m_fAddTime;
	BOOL	m_bIncrease;
	__VertexXyzColor	m_Stars[MAX_STAR];
public:
	void		Init();
	void Release() override;
	void Tick() override;
	void Render() override;

	void		SetStar(int iNum, float fSec);
};
