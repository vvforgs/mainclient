#include "StdAfxBase.h"
#include "..\WarFare\N3UIDBCLButton.h"
#include "..\WarFare\GameProcedure.h"
#include "..\WarFare\UIImageTooltipDlg.h"

CN3UIDBCLButton::CN3UIDBCLButton()
{
	CN3UIImage::CN3UIImage();
}

CN3UIDBCLButton::~CN3UIDBCLButton()
{
}

uint32_t CN3UIDBCLButton::MouseProc(uint32_t dwFlags, const POINT& ptCur, const POINT& ptOld)
{
	uint32_t dwRet = UI_MOUSEPROC_NONE;

	RECT rect = GetRegion();
	if(!::PtInRect(&rect, ptCur))
	{
		dwRet |= CN3UIBase::MouseProc(dwFlags, ptCur, ptOld);
		return dwRet;
	}

	if (dwFlags & UI_MOUSE_LBDBLCLK)
	{
		m_pParent->ReceiveMessage(this, UIMSG_ICON_DBLCLK);
		dwRet |= UI_MOUSEPROC_DONESOMETHING;
		return dwRet;
	}

	dwRet |= CN3UIBase::MouseProc(dwFlags, ptCur, ptOld);
	return dwRet;
}
