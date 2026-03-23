#include "StdAfxBase.h"
#include "N3UIButton.h"
#include "N3UIImage.h"
#include "N3SndMgr.h"
#include "N3SndObj.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3UIButton::CN3UIButton()
{
	m_eType = UI_TYPE_BUTTON;
	for(int i = 0; i < NUM_BTN_STATE; i++) m_ImageRef[i] = NULL;
	ZeroMemory(&m_rcClick, sizeof(m_rcClick));
	m_pSnd_On = NULL;
	m_pSnd_Click = NULL;
}

CN3UIButton::~CN3UIButton()
{
	CN3Base::s_SndMgr.ReleaseObj(m_pSnd_On);
	CN3Base::s_SndMgr.ReleaseObj(m_pSnd_Click);
}

void CN3UIButton::Release()
{
	CN3UIBase::Release();
	for(int i = 0; i < NUM_BTN_STATE; i++) m_ImageRef[i] = NULL;
	ZeroMemory(&m_rcClick, sizeof(m_rcClick));
	CN3Base::s_SndMgr.ReleaseObj(m_pSnd_On);
	CN3Base::s_SndMgr.ReleaseObj(m_pSnd_Click);
}

bool CN3UIButton::Load(HANDLE hFile)
{
	if (false == CN3UIBase::Load(hFile)) return false;

	DWORD dwNum;
	int iSndFNLen = 0;
	ReadFile(hFile, &iSndFNLen, sizeof(iSndFNLen), &dwNum, NULL);
	if (iSndFNLen>0)
	{
		std::vector<char> buffer(iSndFNLen+1, NULL);
		ReadFile(hFile, &buffer[0], iSndFNLen, &dwNum, NULL);
		SetSndOn(&buffer[0]);
	}

	ReadFile(hFile, &iSndFNLen, sizeof(iSndFNLen), &dwNum, NULL);
	if (iSndFNLen>0)
	{
		std::vector<char> buffer(iSndFNLen+1, NULL);
		ReadFile(hFile, &buffer[0], iSndFNLen, &dwNum, NULL);
		SetSndClick(&buffer[0]);
	}

	ReadFile(hFile, &m_rcClick, sizeof(m_rcClick), &dwNum, NULL);

	int iCount = 0;
	for(UIListItor itor = m_Children.begin(); m_Children.end() != itor; ++itor)
	{
		CN3UIBase* pChild = (*itor);
		if(UI_TYPE_IMAGE == pChild->UIType())
		{
			if(iCount < NUM_BTN_STATE) m_ImageRef[iCount] = (CN3UIImage*)pChild;
			iCount++;
		}
	}

	return true;
}

void CN3UIButton::SetRegion(const RECT& Rect)
{
	CN3UIBase::SetRegion(Rect);
	for(int i = 0; i < NUM_BTN_STATE; i++)
	{
		if(m_ImageRef[i]) m_ImageRef[i]->SetRegion(Rect);
	}
}

BOOL CN3UIButton::MoveOffset(int iOffsetX, int iOffsetY)
{
	BOOL bRet = CN3UIBase::MoveOffset(iOffsetX, iOffsetY);
	if(bRet)
	{
		m_rcClick.left += iOffsetX;		m_rcClick.top += iOffsetY;
		m_rcClick.right += iOffsetX;	m_rcClick.bottom += iOffsetY;
	}
	return bRet;
}

uint32_t CN3UIButton::MouseProc(uint32_t dwFlags, const POINT& ptCur, const POINT& ptOld)
{
	uint32_t dwRet = UI_MOUSEPROC_NONE;
	if (!m_bVisible) return dwRet;

	if(false == IsIn(ptCur.x, ptCur.y))
	{
		if(false == IsIn(ptOld.x, ptOld.y))
		{
			return dwRet;
		}
		dwRet |= UI_MOUSEPROC_PREVINREGION;
	}
	else
	{
		dwRet |= UI_MOUSEPROC_INREGION;
	}

	if(m_dwStyle & UISTYLE_BTN_NORMAL)
	{
		if(PtInRect(&m_rcClick, ptCur))
		{
			if(dwFlags & UI_MOUSE_LBCLICK)
			{
				if(m_pSnd_Click) m_pSnd_Click->Play();
				m_pParent->ReceiveMessage(this, UIMSG_BUTTON_CLICK);
				dwRet |= UI_MOUSEPROC_DONESOMETHING;
			}
			else if(dwFlags & UI_MOUSE_RBCLICK)
			{
				m_pParent->ReceiveMessage(this, UIMSG_BUTTON_RCLICK);
				dwRet |= UI_MOUSEPROC_DONESOMETHING;
			}
		}
	}
	else
	{
		if(PtInRect(&m_rcClick, ptCur))
		{
			if(dwFlags & UI_MOUSE_LBCLICK)
			{
				if(m_pSnd_Click) m_pSnd_Click->Play();
				m_pParent->ReceiveMessage(this, UIMSG_BUTTON_CLICK);
				dwRet |= UI_MOUSEPROC_DONESOMETHING;
			}
			else if(dwFlags & UI_MOUSE_LBDBLCLK)
			{
				if(m_pSnd_Click) m_pSnd_Click->Play();
				m_pParent->ReceiveMessage(this, UIMSG_BUTTON_DBLCLK);
				dwRet |= UI_MOUSEPROC_DONESOMETHING;
			}
			else if(dwFlags & UI_MOUSE_RBCLICK)
			{
				m_pParent->ReceiveMessage(this, UIMSG_BUTTON_RCLICK);
				dwRet |= UI_MOUSEPROC_DONESOMETHING;
			}
			else if(dwFlags & UI_MOUSE_LBDOWN)
			{
			}
		}

		if(PtInRect(&m_rcClick, ptCur) && !PtInRect(&m_rcClick, ptOld))
		{
			if(m_pSnd_On) m_pSnd_On->Play();
		}
	}

	return dwRet;
}

void CN3UIButton::Render()
{
	if (!m_bVisible) return;

	int iImageIndex = BS_NORMAL;
	if(m_dwStyle & UISTYLE_BTN_NORMAL)
	{
		iImageIndex = BS_NORMAL;
	}
	else
	{
		POINT pt;
		GetCursorPos(&pt);

		if(PtInRect(&m_rcClick, pt))
		{
			if(GetAsyncKeyState(VK_LBUTTON) & 0x8000) iImageIndex = BS_DOWN;
			else iImageIndex = BS_ON;
		}
		else
		{
			iImageIndex = BS_NORMAL;
		}
	}

	if(m_ImageRef[iImageIndex]) m_ImageRef[iImageIndex]->Render();
}

void CN3UIButton::operator = (const CN3UIButton& other)
{
	CN3UIBase::operator = (other);

	int iCount = 0;
	for(UIListItor itor = m_Children.begin(); m_Children.end() != itor; ++itor)
	{
		CN3UIBase* pChild = (*itor);
		if(UI_TYPE_IMAGE == pChild->UIType())
		{
			if(iCount < NUM_BTN_STATE) m_ImageRef[iCount] = (CN3UIImage*)pChild;
			iCount++;
		}
	}

	m_rcClick = other.m_rcClick;

	SetSndOn(other.GetSndFName_On());
	SetSndClick(other.GetSndFName_Click());
}

void CN3UIButton::SetSndOn(const std::string& strFileName)
{
	CN3Base::s_SndMgr.ReleaseObj(m_pSnd_On);
	if (0 == strFileName.size()) return;

	CN3BaseFileAccess tmpBase;
	tmpBase.FileNameSet(strFileName);

	SetCurrentDirectoryA(tmpBase.PathGet().c_str());
	m_pSnd_On = s_SndMgr.CreateObj(tmpBase.FileName(), SNDTYPE_2D);
}

void CN3UIButton::SetSndClick(const std::string& strFileName)
{
	CN3Base::s_SndMgr.ReleaseObj(m_pSnd_Click);
	if (0 == strFileName.size()) return;

	CN3BaseFileAccess tmpBase;
	tmpBase.FileNameSet(strFileName);

	SetCurrentDirectoryA(tmpBase.PathGet().c_str());
	m_pSnd_Click = s_SndMgr.CreateObj(tmpBase.FileName(), SNDTYPE_2D);
}

std::string CN3UIButton::GetSndFName_On() const
{
	if (m_pSnd_On) return m_pSnd_On->m_szFileName;
	else return std::string("");
}

std::string CN3UIButton::GetSndFName_Click() const
{
	if (m_pSnd_Click) return m_pSnd_Click->m_szFileName;
	else return std::string("");
}

#ifdef _N3TOOL
bool CN3UIButton::Save(HANDLE hFile)
{
	if (false == CN3UIBase::Save(hFile)) return false;

	DWORD dwNum;
	int iSndFNLen = 0;
	if (m_pSnd_On) iSndFNLen = (int)m_pSnd_On->m_szFileName.size();
	WriteFile(hFile, &iSndFNLen, sizeof(iSndFNLen), &dwNum, NULL);
	if (iSndFNLen>0) WriteFile(hFile, m_pSnd_On->m_szFileName.c_str(), iSndFNLen, &dwNum, NULL);

	iSndFNLen = 0;
	if (m_pSnd_Click) iSndFNLen = (int)m_pSnd_Click->m_szFileName.size();
	WriteFile(hFile, &iSndFNLen, sizeof(iSndFNLen), &dwNum, NULL);
	if (iSndFNLen>0) WriteFile(hFile, m_pSnd_Click->m_szFileName.c_str(), iSndFNLen, &dwNum, NULL);

	WriteFile(hFile, &m_rcClick, sizeof(m_rcClick), &dwNum, NULL);

	return true;
}

void CN3UIButton::CreateImages()
{
	for(int i = 0; i < NUM_BTN_STATE; i++)
	{
		if(m_ImageRef[i]) continue;
		m_ImageRef[i] = new CN3UIImage();
		m_ImageRef[i]->Init(this);
		m_ImageRef[i]->SetRegion(m_rcRegion);
	}
}
#endif
