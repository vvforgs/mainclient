#pragma once

#include "N3UIBase.h"

class CUIEndingDisplay : public CN3UIBase  
{
public:
	void	Render() override;
	void	Release() override;

	CUIEndingDisplay();
	virtual ~CUIEndingDisplay();
};
