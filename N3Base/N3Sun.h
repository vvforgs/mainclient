#pragma once

#include "N3Base.h"
#include "N3ColorChange.h"

enum eSUNPART {SUNPART_SUN=0, SUNPART_GLOW, SUNPART_FLARE, NUM_SUNPART};

class CN3Texture;
class CN3Sun : public CN3Base
{
	friend class CN3SkyMng;
public:
	CN3Sun();
	virtual ~CN3Sun();
protected:
	struct __SunPart
	{
		CN3Texture*				pTex;
		__VertexTransformed		pVertices[4];

		CN3ColorChange			Color;
		CN3DeltaChange			Delta;
	};

	__SunPart					m_Parts[NUM_SUNPART];
	float						m_fCurRadian;
public:
	void	SetCurAngle(float fAngle)	{m_fCurRadian = XMConvertToRadians(fAngle);}
	void	Init(const std::string* pszFNs);

	float	GetCurAngle()	{	return XMConvertToDegrees(m_fCurRadian);	}

	void Release() override;
	void Render(__Matrix44& matView, __Matrix44& matProj);
	void Tick();
};
