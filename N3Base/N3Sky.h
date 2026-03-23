#pragma once

#include "N3Base.h"
#include "N3ColorChange.h"

class CN3Sky : public CN3Base
{
	friend class CN3SkyMng;
public:
	CN3Sky();
	virtual ~CN3Sky();

protected:
	CN3ColorChange m_SkyColor;
	CN3ColorChange m_FogColor;

	__VertexXyzColor m_vFronts[4];
	__VertexXyzColor m_Bottom[4];

public:
	void Init();
	void Render();
	void Release() override;
	virtual void Tick();
};
