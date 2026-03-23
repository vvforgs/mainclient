#pragma once

#include "N3Shape.h"

const uint32_t AF_POS = 0x00000001;
const uint32_t AF_SCALE = 0x00000002;
const uint32_t AF_ROTATION = 0x00000004;

struct __ActionInfo
{
	uint32_t				dwActionFlag;
	std::vector<__Vector3>		ActionStateInfos_Pos;
	std::vector<__Vector3>		ActionStateInfos_Scale;
	std::vector<__Quaternion>	ActionStateInfos_Rot;
};

class CN3SPartEx : public CN3SPart
{
	friend class CN3ShapeEx;
public:
	CN3SPartEx();
	virtual ~CN3SPartEx();
protected:
	__ActionInfo		m_ActionInfo;
public:
	virtual void Release();
	virtual bool Load(HANDLE hFile);
#ifdef _N3TOOL
	virtual bool Save(HANDLE hFile);
#endif
protected:
	void	Interpolate(const __Matrix44& mtxParent, int iCurActionState, int iNextActionState, float fPercentage);
};

class CN3ShapeEx : public CN3Shape  
{
public:
	CN3ShapeEx();
	virtual ~CN3ShapeEx();

protected:
	int		m_iActionStateCount;
	int		m_iCurActionState;
	int		m_iPrevActionState;
	float	m_fActionTimeChanged;
	float	m_fActionTimeChanging;

	__ActionInfo		m_ActionInfo;

public:
	BOOL	SetState(int iState, float fSec);
	virtual void	Release();
	virtual void	ReCalcMatrix();
	virtual void	Tick(float fFrm = FRAME_SELFPLAY);
	virtual bool	Load(HANDLE hFile);
};
