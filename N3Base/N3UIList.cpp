#include "StdAfxBase.h"
#include "N3UIList.h"
#include "N3UIString.h"
#include "N3UIScrollBar.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3UIList::CN3UIList()
{
	m_eType = UI_TYPE_LIST;

	m_iCurSel = 0;
	m_pScrollBarRef = NULL;

	m_szFontName = "Gulim";
	m_dwFontHeight = 10;
	m_bFontBold = FALSE;
	m_bFontItalic = FALSE;
	m_crFont = 0xffffffff;
}

CN3UIList::~CN3UIList()
{
}

void CN3UIList::Release()
{
	CN3UIBase::Release();

	m_ListString.clear();
	m_iCurSel = 0;
	m_pScrollBarRef = NULL;

	m_szFontName = "Gulim";
	m_dwFontHeight = 10;
	m_bFontBold = FALSE;
	m_bFontItalic = FALSE;
	m_crFont = 0xffffffff;
}

void CN3UIList::SetFont(const std::string& szFontName, uint32_t dwHeight, BOOL bBold, BOOL bItalic)
{
	m_szFontName = szFontName;
	m_dwFontHeight = dwHeight;
	m_bFontBold = bBold;
	m_bFontItalic = bItalic;

	it_pString it = m_ListString.begin(), itEnd = m_ListString.end();
	for(int i = 0; it != itEnd; it++, i++)
	{
		(*it)->SetFont(m_szFontName, m_dwFontHeight, m_bFontBold, m_bFontItalic);
	}
	this->UpdateChildRegions();
}

void CN3UIList::SetFontColor(size_t iIndex, uint32_t color)
{
	if (iIndex >= m_ListString.size())
		return;

	auto it = m_ListString.begin();
	std::advance(it, iIndex);
	(*it)->SetColor(color);
}

void CN3UIList::SetFontColor(uint32_t color)
{
	m_crFont = color;
	it_pString it = m_ListString.begin(), itEnd = m_ListString.end();
	for(int i = 0; it != itEnd; it++, i++)
	{
		(*it)->SetColor(m_crFont);
	}
}

int CN3UIList::AddStrings(const std::string* pszStrings, int iStringCount)
{
	for(int i = 0; i < iStringCount; i++)
	{
		CN3UIString* pString = new CN3UIString();
		pString->Init(this);
		pString->SetFont(m_szFontName, m_dwFontHeight, m_bFontBold, m_bFontItalic);
		pString->SetColor(m_crFont);
		pString->SetString(pszStrings[i]);

		m_ListString.push_back(pString);
	}
		
	this->UpdateChildRegions();

	return m_ListString.size() - 1;
}

int	CN3UIList::AddString(const std::string& szString)
{
	CN3UIString* pString = new CN3UIString();
	pString->Init(this);
	pString->SetFont(m_szFontName, m_dwFontHeight, m_bFontBold, m_bFontItalic);
	pString->SetColor(m_crFont);
	pString->SetString(szString);

	m_ListString.push_back(pString);
	this->UpdateChildRegions();

	return m_ListString.size() - 1;
}

bool CN3UIList::InsertString(size_t iIndex, const std::string& szString)
{
	if (iIndex >= m_ListString.size())
		return false;

	CN3UIString* pString = new CN3UIString();
	pString->Init(this);
	pString->SetFont(m_szFontName, m_dwFontHeight, m_bFontBold, m_bFontItalic);
	pString->SetColor(m_crFont);
	pString->SetString(szString);

	auto it = m_ListString.begin();
	std::advance(it, iIndex);
	m_ListString.insert(it, pString);

	this->UpdateChildRegions();
	return true;
}

bool CN3UIList::DeleteString(size_t iIndex)
{
	if (iIndex >= m_ListString.size())
		return false;

	auto it = m_ListString.begin();
	std::advance(it, iIndex);
	delete (*it);
	m_ListString.erase(it);

	size_t iSC = m_ListString.size();

	if (m_pScrollBarRef)
	{
		size_t iScrollPos = m_pScrollBarRef->GetCurrentPos();
		if(iScrollPos >= iSC)
			m_pScrollBarRef->SetCurrentPos(iSC - 1);
	}

	if(m_iCurSel >= iSC) m_iCurSel = iSC - 1;

	this->UpdateChildRegions();
	return true;
}

bool CN3UIList::GetString(size_t iIndex, std::string& szString)
{
	szString.clear();

	if (iIndex >= m_ListString.size())
		return false;

	auto it = m_ListString.begin();
	std::advance(it, iIndex);

	CN3UIString* pUIString = (*it);
	szString = pUIString->GetString();

	return true;
}

bool CN3UIList::SetString(size_t iIndex, const std::string& szString)
{
	if (iIndex >= m_ListString.size())
		return false;

	auto it = m_ListString.begin();
	std::advance(it, iIndex);
	
	CN3UIString* pUIString = (*it);
	pUIString->SetString(szString);

	return false;
}

CN3UIString* CN3UIList::GetChildStrFromList(std::string str)
{
	for (std::list<CN3UIString*>::iterator it = m_ListString.begin(); it != m_ListString.end(); ++it) {
		CN3UIString* pUIString = (*it);
		if (pUIString->GetString() == str) {
			return pUIString;
		}
	}

	return NULL;

}

void CN3UIList::UpdateChildRegions()
{
	RECT rc = this->GetRegion();
	RECT rcThis = rc;
	POINT pt;
	SIZE size;
	int iScrollPos = 0;
	if(m_pScrollBarRef)
	{
		m_pScrollBarRef->GetCurrentPos();
		RECT rcTmp = m_pScrollBarRef->GetRegion();
		rc.right = rcTmp.left;
	}

	it_pString it = m_ListString.begin(), itEnd = m_ListString.end();
	for(int i = 0; it != itEnd; it++, i++)
	{
		CN3UIString* pStr = *it;
		if(i < iScrollPos)
		{
			pStr->SetVisibleWithNoSound(false);
			continue;
		}

		pt = pStr->GetPos();
		pStr->GetTextExtent(pStr->GetString(), pStr->GetString().size(), &size);
		pStr->SetPos(rc.left, rc.top);
		RECT rcTmp = { rc.left, rc.top, rc.left + (rc.right - rc.left), rc.top + size.cy };
		pStr->SetRegion(rcTmp);
		rc.top += size.cy;

		if(rc.top >= rcThis.bottom) pStr->SetVisibleWithNoSound(false);
		else pStr->SetVisibleWithNoSound(true);
	}

	if(m_pScrollBarRef)
	{
		if(rc.bottom <= rcThis.bottom)
		{
			m_pScrollBarRef->SetCurrentPos(0);
			m_pScrollBarRef->SetVisibleWithNoSound(false);
		}
		else
		{
			m_pScrollBarRef->SetVisibleWithNoSound(true);
		}
		
		m_pScrollBarRef->SetRange(0, m_ListString.size());
	}
}

int CN3UIList::GetScrollPos()
{
	if(NULL == m_pScrollBarRef) return 0;
	
	return m_pScrollBarRef->GetCurrentPos();
}

bool CN3UIList::SetScrollPos(int iScrollPos)
{
	if(NULL == m_pScrollBarRef) return false;
	
	m_pScrollBarRef->SetCurrentPos(iScrollPos);
	this->UpdateChildRegions();
	return true;
}

bool CN3UIList::Load(HANDLE hFile)
{
	bool bSuccess = CN3UIBase::Load(hFile);

	DWORD dwNum;
	int iStrLen = 0;
	ReadFile(hFile, &iStrLen, sizeof(iStrLen), &dwNum, NULL);
	__ASSERT(iStrLen>0, "No font name");
	if (iStrLen>0)
	{
		m_szFontName.assign(iStrLen, ' ');
		ReadFile(hFile, &(m_szFontName[0]), iStrLen, &dwNum, NULL);
		ReadFile(hFile, &m_dwFontHeight, 4, &dwNum, NULL);
		ReadFile(hFile, &m_crFont, 4, &dwNum, NULL);
		ReadFile(hFile, &m_bFontBold, 4, &dwNum, NULL);
		ReadFile(hFile, &m_bFontItalic, 4, &dwNum, NULL);
	}

	for(UIListItor itor = m_Children.begin(); m_Children.end() != itor; ++itor)
	{
		CN3UIBase* pUI = *itor;
		if(pUI->UIType() == UI_TYPE_SCROLLBAR)
		{
			m_pScrollBarRef = (CN3UIScrollBar*)pUI;
		}
	}

	return bSuccess;
}

#ifdef _N3TOOL
bool CN3UIList::Save(HANDLE hFile)
{
	if (false == CN3UIBase::Save(hFile)) return false;
	
	DWORD dwNum;
	
	int iStrLen = m_szFontName.size();
	__ASSERT(iStrLen>0, "No font name");
	WriteFile(hFile, &iStrLen, sizeof(iStrLen), &dwNum, NULL);
	if (iStrLen>0)
	{
		WriteFile(hFile, m_szFontName.c_str(), iStrLen, &dwNum, NULL);
		WriteFile(hFile, &m_dwFontHeight, 4, &dwNum, NULL);
		WriteFile(hFile, &m_crFont, 4, &dwNum, NULL);
		WriteFile(hFile, &m_bFontBold, 4, &dwNum, NULL);
		WriteFile(hFile, &m_bFontItalic, 4, &dwNum, NULL);
	}

	return true;
}

void CN3UIList::operator = (const CN3UIList& other)
{
	CN3UIBase::operator = (other);

	m_szFontName = other.m_szFontName;
	m_dwFontHeight = other.m_dwFontHeight;
	m_bFontBold = other.m_bFontBold;
	m_bFontItalic = other.m_bFontItalic;
	m_crFont = other.m_crFont;
}
#endif

uint32_t CN3UIList::MouseProc(uint32_t dwFlags, const POINT& ptCur, const POINT& ptOld)
{
	uint32_t dwRet = UI_MOUSEPROC_NONE;
	if (!m_bVisible || UI_STATE_LIST_DISABLE == m_eState) return dwRet;

	if(IsIn(ptCur.x, ptCur.y) && ((dwFlags & UI_MOUSE_LBCLICK) || (dwFlags & UI_MOUSE_LBDBLCLK)) )	
	{
		RECT rc = this->GetRegion(), rcStr;
		SIZE size;

		it_pString it = m_ListString.begin(), itEnd = m_ListString.end();
		for(int i = 0; it != itEnd; it++, i++)
		{
			CN3UIString* pStr = (*it);
			if(false == pStr->IsVisible()) continue;

			pStr->GetTextExtent("1", 1, &size);
			rcStr = pStr->GetRegion();

			rc.top += size.cy;
			rc.bottom += size.cy;

			if(::PtInRect(&rcStr, ptCur))
			{
				m_iCurSel = i;
				if(dwFlags & UI_MOUSE_LBCLICK)
				{
					if(m_pParent) m_pParent->ReceiveMessage(this, UIMSG_LIST_SELCHANGE);
					dwRet |= UIMSG_LIST_SELCHANGE;
				}
				else
				{
					if(m_pParent) m_pParent->ReceiveMessage(this, UIMSG_LIST_DBLCLK);
					dwRet |= UIMSG_LIST_DBLCLK;
				}
				dwRet |= UI_MOUSEPROC_DONESOMETHING;
				return dwRet;
			}
		}
	}

	dwRet |= CN3UIBase::MouseProc(dwFlags, ptCur, ptOld);
	return dwRet;
}

void CN3UIList::Render()
{
	CN3UIBase::Render();

	if (m_iCurSel < m_ListString.size())
	{
		auto it = m_ListString.begin();
		std::advance(it, m_iCurSel);
		CN3UIString* pStr = *it;
		if(pStr)
		{
			RECT rc = pStr->GetRegion();
		
			struct LineVertex
			{
				XMFLOAT3 Position;
				XMFLOAT4 Color;
			};
			LineVertex vLines[5];
			vLines[0].Position = XMFLOAT3((float)rc.left, (float)rc.top, UI_DEFAULT_Z);
			vLines[0].Color = XMFLOAT4(0.0f, 1.0f, 0.0f, 1.0f);
			vLines[1].Position = XMFLOAT3((float)rc.right, (float)rc.top, UI_DEFAULT_Z);
			vLines[1].Color = XMFLOAT4(0.0f, 1.0f, 0.0f, 1.0f);
			vLines[2].Position = XMFLOAT3((float)rc.right, (float)rc.bottom, UI_DEFAULT_Z);
			vLines[2].Color = XMFLOAT4(0.0f, 1.0f, 0.0f, 1.0f);
			vLines[3].Position = XMFLOAT3((float)rc.left, (float)rc.bottom, UI_DEFAULT_Z);
			vLines[3].Color = XMFLOAT4(0.0f, 1.0f, 0.0f, 1.0f);
			vLines[4] = vLines[0];

			if (s_pd3dDeviceContext)
			{
				D3D11_BUFFER_DESC bd = {};
				bd.Usage = D3D11_USAGE_DYNAMIC;
				bd.ByteWidth = sizeof(LineVertex) * 5;
				bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
				bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

				ComPtr<ID3D11Buffer> pVB;
				s_pd3dDevice->CreateBuffer(&bd, nullptr, &pVB);

				if (pVB)
				{
					D3D11_MAPPED_SUBRESOURCE mapped;
					if (SUCCEEDED(s_pd3dDeviceContext->Map(pVB.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
					{
						memcpy(mapped.pData, vLines, sizeof(vLines));
						s_pd3dDeviceContext->Unmap(pVB.Get(), 0);
					}

					UINT stride = sizeof(LineVertex);
					UINT offset = 0;
					s_pd3dDeviceContext->IASetVertexBuffers(0, 1, pVB.GetAddressOf(), &stride, &offset);
					s_pd3dDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP);
					s_pd3dDeviceContext->Draw(5, 0);
				}
			}
		}
	}
}

bool CN3UIList::ReceiveMessage(CN3UIBase* pSender, uint32_t dwMsg)
{
	if (UIMSG_SCROLLBAR_POS == dwMsg)
	{
		if (pSender == m_pScrollBarRef)
		{
			this->SetScrollPos(m_pScrollBarRef->GetCurrentPos());
		}
	}

	return true;
}

void CN3UIList::ResetContent()
{
	it_pString it = m_ListString.begin(), itEnd = m_ListString.end();
	for(; it != itEnd; it++)
	{
		
		CN3UIString* pString = *it;
		delete pString;		
	}
	m_ListString.clear();
	m_iCurSel = 0;
	if(m_pScrollBarRef)
	{
		m_pScrollBarRef->SetRange(0, 0);
		m_pScrollBarRef->SetCurrentPos(0);
		m_pScrollBarRef->SetVisibleWithNoSound(false);
	}
}
