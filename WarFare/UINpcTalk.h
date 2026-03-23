#pragma once

#include "GameDef.h"

#include "N3UIBase.h"
#include "N3UIButton.h"
#include "N3UIString.h"

class CUINpcTalk     : public CN3UIBase  
{
	int					m_iIDTarget;

public:
	CUINpcTalk();
	virtual ~CUINpcTalk();

	void Release() override;

	bool Load(HANDLE hFile) override;
	bool ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg) override;

	void Open(int iIDTarget = -1);
	void Close();
};
