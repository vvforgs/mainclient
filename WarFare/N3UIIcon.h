#pragma once

#include "N3UIImage.h"

class CN3UIIcon : public CN3UIImage
{
	XMFLOAT4	m_dc;

public:
	CN3UIIcon();
	virtual ~CN3UIIcon();

	virtual uint32_t	MouseProc(uint32_t dwFlags, const POINT& ptCur, const POINT& ptOld);
	virtual void	Render();	
};
