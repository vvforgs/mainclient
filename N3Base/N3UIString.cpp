#include "StdAfxBase.h"
#include "N3UIString.h"

#ifndef _REPENT
#ifdef _N3GAME
#include "..\WarFare\N3UIWndBase.h"
#include "..\WarFare\UIInventory.h"
#endif 
#endif

XMFLOAT4 CN3UIString::s_Color = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);

CN3UIString::CN3UIString()
{
    m_eType = UI_TYPE_STRING;
    m_pDFont = NULL;

    m_Color = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
    ZeroMemory(&m_ptDrawPos, sizeof(m_ptDrawPos));
    m_iLineCount = 0;
    m_iStartLine = 0;
}

CN3UIString::~CN3UIString()
{
    delete m_pDFont;
    m_pDFont = NULL;
}

void CN3UIString::Release()
{
    CN3UIBase::Release();

    m_szString = "";
    delete m_pDFont;
    m_pDFont = NULL;
    m_Color = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);

    ZeroMemory(&m_ptDrawPos, sizeof(m_ptDrawPos));
    m_iLineCount = 0;
    m_iStartLine = 0;
    m_NewLineIndices.clear();
}

void CN3UIString::Render()
{
    if(!m_bVisible) return;
    
    __ASSERT(m_pDFont, "m_pDFont is NULL");
    uint32_t dwColor = ((uint32_t)(m_Color.w * 255) << 24) | 
                       ((uint32_t)(m_Color.z * 255) << 16) | 
                       ((uint32_t)(m_Color.y * 255) << 8) | 
                       ((uint32_t)(m_Color.x * 255));
    m_pDFont->DrawText((float)m_ptDrawPos.x, (float)m_ptDrawPos.y, dwColor, 0);

    CN3UIBase::Render();
}

void CN3UIString::Init(CN3UIBase* pParent)
{
    CN3UIBase::Init(pParent);

    if(m_pDFont) delete m_pDFont;
    m_pDFont = NULL;
    m_pDFont = new CDFont("Gulim", 16);
    m_pDFont->InitDeviceObjects();
    m_pDFont->RestoreDeviceObjects();
}

void CN3UIString::SetString(const std::string& szString)
{
    m_szString = szString;

    if(m_szString.empty()) m_pDFont->SetText("");
    else WordWrap();
}

void CN3UIString::SetStringAsInt(int iVal)
{
    char szBuff[32] = "";
    sprintf(szBuff, "%d", iVal);
    this->SetString(szBuff);
}

void CN3UIString::SetString_NoWordWrap(const std::string& szString)
{
    m_ptDrawPos.x = m_rcRegion.left;
    m_ptDrawPos.y = m_rcRegion.top;

    m_pDFont->SetText(szString.c_str());
}

void CN3UIString::SetFont(const std::string& szFontName, uint32_t dwHeight, BOOL bBold, BOOL bItalic)
{
    uint32_t dwFlag = 0;
    if (bBold) dwFlag |= D3DFONT_BOLD;
    if (bItalic) dwFlag |= D3DFONT_ITALIC;
    if (m_pDFont)
    {
        m_pDFont->SetFont(szFontName, dwHeight, dwFlag);
        WordWrap();
    }
}

void CN3UIString::SetRegion(const RECT& Rect)
{
    CN3UIBase::SetRegion(Rect);
    WordWrap();
}

void CN3UIString::SetStyle(uint32_t dwStyle)
{
    CN3UIBase::SetStyle(dwStyle);
    WordWrap();
}

BOOL CN3UIString::MoveOffset(int iOffsetX, int iOffsetY)
{
    if (FALSE == CN3UIBase::MoveOffset(iOffsetX, iOffsetY)) return FALSE;
    m_ptDrawPos.x += iOffsetX;    m_ptDrawPos.y += iOffsetY;
    return TRUE;
}

void CN3UIString::WordWrap()
{
    m_iLineCount = 0;

    if (NULL == m_pDFont) return;
    int iStrLen = m_szString.size();

    if (0 == iStrLen)
    {
        m_pDFont->SetText("");

        if (m_dwStyle & UISTYLE_STRING_SINGLELINE)
        {
            if (m_dwStyle & UISTYLE_STRING_ALIGNCENTER)
                m_ptDrawPos.x = m_rcRegion.left + (m_rcRegion.right - m_rcRegion.left)/2;
            else 
                m_ptDrawPos.x = m_rcRegion.left;

            if (m_dwStyle & UISTYLE_STRING_ALIGNVCENTER)
            {
                SIZE sizeTmp = {0, 0};
                m_pDFont->GetTextExtent("가", 2, &sizeTmp);
                m_ptDrawPos.y = m_rcRegion.top + ((m_rcRegion.bottom - m_rcRegion.top-sizeTmp.cy)/2);
            }
            else 
                m_ptDrawPos.y = m_rcRegion.top;
        }
        else
        {
            m_ptDrawPos.x = m_rcRegion.left;
            m_ptDrawPos.y = m_rcRegion.top;
        }
        return;
    }

    SIZE size;
    const std::string szString = GetString();
    iStrLen = szString.size();
    if (FALSE == m_pDFont->GetTextExtent(szString.c_str(), iStrLen, &size))
    {
        m_pDFont->SetText(szString);
        return;
    }

    int iRegionWidth = m_rcRegion.right - m_rcRegion.left;
    int iRegionHeight = m_rcRegion.bottom - m_rcRegion.top;

    if (m_dwStyle & UISTYLE_STRING_SINGLELINE)
    {
        std::string szNewBuff;
        if (size.cx <= iRegionWidth)
        {
            szNewBuff = m_szString;

            if (m_dwStyle & UISTYLE_STRING_ALIGNRIGHT)
                m_ptDrawPos.x = m_rcRegion.right - size.cx;
            else if (m_dwStyle & UISTYLE_STRING_ALIGNCENTER)
                m_ptDrawPos.x = m_rcRegion.left + ((iRegionWidth-size.cx)/2);
            else
                m_ptDrawPos.x = m_rcRegion.left;

            if (m_dwStyle & UISTYLE_STRING_ALIGNVCENTER)
                m_ptDrawPos.y = m_rcRegion.top + ((iRegionHeight-size.cy)/2);
            else
                m_ptDrawPos.y = m_rcRegion.top;
        }
        else
        {
            SIZE size;
            std::string szTemp = szString;
            const std::string szEllipsis = "...";
            int iEllipsisLen = szEllipsis.size();
            if (FALSE == m_pDFont->GetTextExtent(szEllipsis.c_str(), iEllipsisLen, &size)) return;
            int iEllipsisWidth = size.cx;

            int iCount = 0;
            int iEnd = szTemp.size();
            while (iEnd > 0)
            {
                if (FALSE == m_pDFont->GetTextExtent(szTemp.c_str(), iEnd, &size)) return;
                if (size.cx + iEllipsisWidth < iRegionWidth)
                {
                    szNewBuff = szTemp.substr(0, iEnd);
                    szNewBuff += szEllipsis;
                    break;
                }
                iEnd--;
            }

            if (m_dwStyle & UISTYLE_STRING_ALIGNRIGHT)
                m_ptDrawPos.x = m_rcRegion.right - size.cx;
            else if (m_dwStyle & UISTYLE_STRING_ALIGNCENTER)
                m_ptDrawPos.x = m_rcRegion.left + ((iRegionWidth-size.cx)/2);
            else
                m_ptDrawPos.x = m_rcRegion.left;

            if (m_dwStyle & UISTYLE_STRING_ALIGNVCENTER)
                m_ptDrawPos.y = m_rcRegion.top + ((iRegionHeight-size.cy)/2);
            else
                m_ptDrawPos.y = m_rcRegion.top;
        }
        m_pDFont->SetText(szNewBuff);
    }
    else
    {
        m_NewLineIndices.clear();
        if (size.cx <= iRegionWidth)
        {
            m_iLineCount = 1;
            m_ptDrawPos.x = m_rcRegion.left;
            m_ptDrawPos.y = m_rcRegion.top;
            m_pDFont->SetText(m_szString);
        }
        else
        {
            SIZE size;
            std::string szTemp;
            int iCX = 0;
            int iStart = 0;
            int iEnd = 0;
            m_iLineCount = 0;

            while (iStart < iStrLen)
            {
                iEnd = iStart + 1;
                while (iEnd <= iStrLen)
                {
                    szTemp = szString.substr(iStart, iEnd - iStart);
                    if (FALSE == m_pDFont->GetTextExtent(szTemp.c_str(), szTemp.size(), &size)) return;
                    if (size.cx > iRegionWidth) break;
                    iEnd++;
                }
                iEnd--;
                if (iEnd < iStart + 1) iEnd = iStart + 1;

                m_NewLineIndices.push_back(iEnd);
                iStart = iEnd;
                m_iLineCount++;
            }

            if (m_iStartLine >= m_iLineCount) m_iStartLine = m_iLineCount - 1;
            if (m_iStartLine < 0) m_iStartLine = 0;

            int iEndLine = m_iStartLine + (iRegionHeight / size.cy);
            if (iEndLine >= m_iLineCount) iEndLine = m_iLineCount - 1;

            std::string szNewBuff;
            iStart = (m_iStartLine > 0) ? m_NewLineIndices[m_iStartLine - 1] : 0;
            iEnd = m_NewLineIndices[iEndLine];
            szNewBuff = szString.substr(iStart, iEnd - iStart);

            m_ptDrawPos.x = m_rcRegion.left;
            m_ptDrawPos.y = m_rcRegion.top;
            m_pDFont->SetText(szNewBuff);
        }
    }
}

void CN3UIString::SetStartLine(int iLine)
{
    if ((m_dwStyle & UISTYLE_STRING_SINGLELINE) || iLine >= m_iLineCount) return;
    m_iStartLine = iLine;

    SIZE size = {0,0};
    BOOL bFlag = m_pDFont->GetTextExtent("A", 1, &size);
    __ASSERT(bFlag, "cannot get size of dfont");
    if (0 == size.cy) return;

    int iEndLine = m_iStartLine + ((m_rcRegion.bottom - m_rcRegion.top)/size.cy);
    bool bMoreLine = true;
    if (iEndLine >= m_iLineCount)
    {
        iEndLine = m_iLineCount;
        bMoreLine = false;
    }
    int i, iCC, iSize;
    std::string strNew;
    for (i=m_iStartLine; i<iEndLine-1; ++i)
    {
        iCC = m_NewLineIndices[i+1] - m_NewLineIndices[i];
        if (iCC>0)
        {
            strNew += m_szString.substr(m_NewLineIndices[i], iCC);
            iSize = strNew.size();
            if ((iSize>0) && ('\n' != strNew[iSize-1])) strNew += "\n";
        }
    }
    if (bMoreLine)
    {
        if (iEndLine > 0) {
            iCC = m_NewLineIndices[iEndLine] - m_NewLineIndices[iEndLine - 1];
            if (iCC > 0) strNew += m_szString.substr(m_NewLineIndices[i], iCC);
        }
    }
    else
    {
        if (iEndLine > 0) {
            iCC = m_szString.size() - m_NewLineIndices[iEndLine - 1];
            if (iCC > 0) strNew += m_szString.substr(m_NewLineIndices[i], iCC);
        }
    }
    m_pDFont->SetText(strNew);
}

bool CN3UIString::Load(HANDLE hFile)
{
    if (false == CN3UIBase::Load(hFile)) return false;
    DWORD dwNum;
    int iStrLen = 0;
    ReadFile(hFile, &iStrLen, sizeof(iStrLen), &dwNum, NULL);
    if (iStrLen>0)
    {
        std::string szFontName(iStrLen, '?');
        ReadFile(hFile, &(szFontName[0]), iStrLen, &dwNum, NULL);

        uint32_t dwFontFlags = 0, dwFontHeight = 0;
        ReadFile(hFile, &dwFontHeight, sizeof(dwFontHeight), &dwNum, NULL);
        ReadFile(hFile, &dwFontFlags, sizeof(dwFontFlags), &dwNum, NULL);

        SetFont(szFontName, dwFontHeight, dwFontFlags & D3DFONT_BOLD, dwFontFlags & D3DFONT_ITALIC);
    }
#ifdef _N3TOOL
    else
    {
        SetFont("굴림", 10, FALSE, FALSE);
        MessageBox(s_hWndBase, "폰트가 지정되지 않은 UIString이 있어서 굴림(10)으로 설정하였습니다.", "No font", MB_OK);
    }
#else
    __ASSERT(iStrLen>0, "No font name");
#endif

    ReadFile(hFile, &m_Color, sizeof(m_Color), &dwNum, NULL);
    iStrLen = 0;
    iStrLen = m_szString.size();
    ReadFile(hFile, &iStrLen, sizeof(iStrLen), &dwNum, NULL);
    if (iStrLen>0)
    {
        std::string szString(iStrLen, '?');
        ReadFile(hFile, &(szString[0]), iStrLen, &dwNum, NULL);
        SetString(szString);
    }

    if(m_iFileFormatVersion >= N3FORMAT_VER_1264) {
        int iIdk0;
        ReadFile(hFile, &iIdk0, sizeof(int), &dwNum, NULL);
    }

    return true;
}

void CN3UIString::operator = (const CN3UIString& other)
{
    CN3UIBase::operator = (other);

    m_ptDrawPos = other.m_ptDrawPos;
    m_Color = other.m_Color;

    uint32_t dwFontFlags = other.GetFontFlags();
    SetFont(other.GetFontName(), other.GetFontHeight(), dwFontFlags & D3DFONT_BOLD, dwFontFlags & D3DFONT_ITALIC);

    this->SetString(other.m_szString);
}

#ifdef _N3TOOL
bool CN3UIString::Save(HANDLE hFile)
{
    if (false == CN3UIBase::Save(hFile)) return false;
    DWORD dwNum;
    __ASSERT(m_pDFont, "no font");
    const std::string strFontName(m_pDFont->GetFontName());
    int iStrLen = strFontName.size();
    __ASSERT(iStrLen>0, "No font name");
    WriteFile(hFile, &iStrLen, sizeof(iStrLen), &dwNum, NULL);
    if (iStrLen>0)
    {
        WriteFile(hFile, strFontName.c_str(), iStrLen, &dwNum, NULL);
        uint32_t dwFontFlags = 0, dwFontHeight = 0;
        if (m_pDFont)
        {
            dwFontHeight = m_pDFont->GetFontHeight();
            dwFontFlags = m_pDFont->GetFontFlags();
        }
        WriteFile(hFile, &dwFontHeight, sizeof(dwFontHeight), &dwNum, NULL);
        WriteFile(hFile, &dwFontFlags, sizeof(dwFontFlags), &dwNum, NULL);
    }

    WriteFile(hFile, &m_Color, sizeof(m_Color), &dwNum, NULL);
    iStrLen = 0;
    iStrLen = m_szString.size();
    WriteFile(hFile, &iStrLen, sizeof(iStrLen), &dwNum, NULL);
    if (iStrLen>0)
    {
        WriteFile(hFile, m_szString.c_str(), iStrLen, &dwNum, NULL);
    }
    return true;
}

void CN3UIString::ChangeFont(const std::string& szFont)
{
    if(m_pDFont)
    {
        uint32_t dwFlag = m_pDFont->GetFontFlags();
        bool bBold = (dwFlag & D3DFONT_BOLD) ? true : false;
        bool bItalic = (dwFlag & D3DFONT_ITALIC) ? true : false;
        this->SetFont(szFont, m_pDFont->GetFontHeight(), bBold, bItalic);
    }

    CN3UIBase::ChangeFont(szFont);
}
#endif

int CN3UIString::GetStringRealWidth(int iNum)
{
    SIZE size;
    BOOL bFlag = m_pDFont->GetTextExtent("A", 1, &size);
    __ASSERT(bFlag, "cannot get size of dfont");
    return (size.cx*iNum) / 2;
}

int CN3UIString::GetStringRealWidth(std::string& szText)
{
    SIZE size;
    BOOL bFlag = m_pDFont->GetTextExtent(szText, szText.length(), &size);
    __ASSERT(bFlag, "cannot get size of dfont");
    return size.cx;
}

void CN3UIString::SetStyle(uint32_t dwType, uint32_t dwStyleEx)
{
    if (dwType == UI_STR_TYPE_LINE)
    {
        uint32_t dwStyle = m_dwStyle;
        if (UISTYLE_STRING_SINGLELINE == dwStyleEx) dwStyle |= UISTYLE_STRING_SINGLELINE;
        else if (UISTYLE_STRING_MULTILINE == dwStyleEx) dwStyle &= (~UISTYLE_STRING_SINGLELINE);
        SetStyle(dwStyle);
    }
    else if (dwType == UI_STR_TYPE_HALIGN)
    {
        uint32_t dwStyle = m_dwStyle;
        dwStyle &= (~UISTYLE_STRING_ALIGNLEFT);
        dwStyle &= (~UISTYLE_STRING_ALIGNCENTER);
        dwStyle &= (~UISTYLE_STRING_ALIGNRIGHT);
        if (UISTYLE_STRING_ALIGNLEFT == dwStyleEx) dwStyle |= UISTYLE_STRING_ALIGNLEFT;
        else if (UISTYLE_STRING_ALIGNCENTER == dwStyleEx) dwStyle |= UISTYLE_STRING_ALIGNCENTER;
        else if (UISTYLE_STRING_ALIGNRIGHT == dwStyleEx) dwStyle |= UISTYLE_STRING_ALIGNRIGHT;
        SetStyle(dwStyle);
    }
    else if (dwType == UI_STR_TYPE_VALIGN)
    {
        uint32_t dwStyle = m_dwStyle;
        dwStyle &= (~UISTYLE_STRING_ALIGNTOP);
        dwStyle &= (~UISTYLE_STRING_ALIGNVCENTER);
        dwStyle &= (~UISTYLE_STRING_ALIGNBOTTOM);
        if (UISTYLE_STRING_ALIGNTOP == dwStyleEx) dwStyle |= UISTYLE_STRING_ALIGNTOP;
        else if (UISTYLE_STRING_ALIGNVCENTER == dwStyleEx) dwStyle |= UISTYLE_STRING_ALIGNVCENTER;
        else if (UISTYLE_STRING_ALIGNBOTTOM == dwStyleEx) dwStyle |= UISTYLE_STRING_ALIGNBOTTOM;
        SetStyle(dwStyle);
    }
}

uint32_t CN3UIString::MouseProc(uint32_t dwFlags, const POINT &ptCur, const POINT &ptOld)
{
    uint32_t dwRet = UI_MOUSEPROC_NONE;
    if (!m_bVisible) return dwRet;

#ifndef _REPENT
#ifdef _N3GAME
    if ( CN3UIWndBase::m_sRecoveryJobInfo.m_bWaitFromServer ) return dwRet;
#endif
#endif

    if(IsIn(ptCur.x, ptCur.y) && (dwFlags & UI_MOUSE_LBCLICKED) )    
    {
        m_pParent->ReceiveMessage(this, UIMSG_STRING_LCLICK);
    }

    if(IsIn(ptCur.x, ptCur.y) && (dwFlags & UI_MOUSE_LBDBLCLK) )    
    {
        m_pParent->ReceiveMessage(this, UIMSG_STRING_LDCLICK);
    }

    dwRet |= CN3UIBase::MouseProc(dwFlags, ptCur, ptOld);
    return dwRet;
}
