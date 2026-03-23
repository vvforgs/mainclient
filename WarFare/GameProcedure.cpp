#include "stdafx.h"
#include "resource.h"

#include "GameDef.h"
#include "GameEng.h"
#include "packetdef.h"
#include "LocalInput.h"
#include "APISocket.h"
#include "UIMessageBox.h"
#include "UIMessageBoxManager.h"
#include "UIManager.h"

#include "N3FXMgr.h"
#include "PlayerMyself.h"
#include "GameProcedure.h"
#include "GameProcLogIn.h"
#include "GameProcNationSelect.h"
#include "GameProcCharacterCreate.h"
#include "GameProcCharacterSelect.h"
#include "GameProcMain.h"
#include "GameProcOption.h"

#include "UILoading.h"
#include "UINotice.h"
#include "UIHelp.h"
#include "UIHotKeyDlg.h"
#include "UIChat.h"
#include "UIVarious.h"
#include "UIPartyOrForce.h"
#include "UIMessageWnd.h"
#include "UIEndingDisplay.h"

#include "N3UIEdit.h"
#include "N3SndObjStream.h"
#include "N3FXBundle.h"

#include "BitmapFile.h"
#include "Jpeg.h"
#include "JpegFile.h"

#include "MagicSkillMng.h"
#include "GameCursor.h"

#include "shared/Compression.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3SndObjStream*  CGameProcedure::s_pSnd_BGM = nullptr;
CLocalInput*      CGameProcedure::s_pLocalInput = nullptr;
CAPISocket*       CGameProcedure::s_pSocket = nullptr;
CAPISocket*       CGameProcedure::s_pSocketSub = nullptr;
CGameEng*         CGameProcedure::s_pEng = nullptr;
CN3FXMgr*         CGameProcedure::s_pFX = nullptr;

CUIManager*       CGameProcedure::s_pUIMgr = nullptr;
CUILoading*       CGameProcedure::s_pUILoading = nullptr;
CUIMessageBoxManager* CGameProcedure::s_pMsgBoxMgr = nullptr;

CGameProcedure*   CGameProcedure::s_pProcPrev = nullptr;
CGameProcedure*   CGameProcedure::s_pProcActive = nullptr;

CGameProcLogIn*           CGameProcedure::s_pProcLogIn = nullptr;
CGameProcNationSelect*    CGameProcedure::s_pProcNationSelect = nullptr;
CGameProcCharacterCreate* CGameProcedure::s_pProcCharacterCreate = nullptr;
CGameProcCharacterSelect* CGameProcedure::s_pProcCharacterSelect = nullptr;
CGameProcMain*            CGameProcedure::s_pProcMain = nullptr;
CGameProcOption*          CGameProcedure::s_pProcOption = nullptr;
CGameCursor*              CGameProcedure::s_pGameCursor = nullptr;

HCURSOR CGameProcedure::s_hCursorNormal    = nullptr;
HCURSOR CGameProcedure::s_hCursorNormal1   = nullptr;
HCURSOR CGameProcedure::s_hCursorClick     = nullptr;
HCURSOR CGameProcedure::s_hCursorClick1    = nullptr;
HCURSOR CGameProcedure::s_hCursorAttack    = nullptr;
HCURSOR CGameProcedure::s_hCursorPreRepair = nullptr;
HCURSOR CGameProcedure::s_hCursorNowRepair = nullptr;

e_LogInClassification CGameProcedure::s_eLogInClassification;
std::string CGameProcedure::s_szAccount = "";
std::string CGameProcedure::s_szPassWord = "";
std::string CGameProcedure::s_szServer = "";
bool CGameProcedure::m_bCursorLocked = false;
HCURSOR CGameProcedure::m_hPrevGameCursor = nullptr;
HWND CGameProcedure::s_hWndSubSocket = nullptr;
int  CGameProcedure::s_iChrSelectIndex = 0;
bool CGameProcedure::s_bNeedReportConnectionClosed = false;
bool CGameProcedure::s_bWindowed = false;
bool CGameProcedure::s_bKeyPress = false;
bool CGameProcedure::s_bKeyPressed = false;

bool CGameProcedure::s_bIsRestarting = false;
bool CGameProcedure::s_bIsWindowInFocus = true;

CGameProcedure::CGameProcedure()
{
    m_bCursorLocked = false;
}

CGameProcedure::~CGameProcedure()
{
    m_bCursorLocked = false;
}

void CGameProcedure::Release()
{
    s_pUIMgr->SetFocusedUI(nullptr);
}

void CGameProcedure::Init()
{
    s_pUIMgr->SetFocusedUI(nullptr);
}

void CGameProcedure::StaticMemberInit(HINSTANCE hInstance, HWND hWndMain)
{
    s_bWindowed = true;

    if (s_Options.bWindowMode) 
    {
        DEVMODE dm = {};
        EnumDisplaySettings(nullptr, ENUM_REGISTRY_SETTINGS, &dm);
        if (dm.dmBitsPerPel != (DWORD) s_Options.iViewColorDepth)
        {
            dm.dmSize = sizeof(DEVMODE);
            dm.dmPelsWidth = s_Options.iViewWidth;
            dm.dmPelsHeight = s_Options.iViewHeight;
            dm.dmBitsPerPel = s_Options.iViewColorDepth;
            dm.dmFields = DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT;
            ::ChangeDisplaySettings(&dm, CDS_FULLSCREEN);
        }
    }
    else
    {
        DEVMODE dm = {};
        dm.dmSize = sizeof(DEVMODE);
        dm.dmPelsWidth = s_Options.iViewWidth;
        dm.dmPelsHeight = s_Options.iViewHeight;
        dm.dmBitsPerPel = s_Options.iViewColorDepth;
        dm.dmFields = DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT;
        ::ChangeDisplaySettings(&dm, CDS_FULLSCREEN);
    }

    s_pEng = new CGameEng();
    if (!s_pEng->Init(s_bWindowed, hWndMain, s_Options.iViewWidth, s_Options.iViewHeight, s_Options.iViewColorDepth, TRUE))
        exit(-1);

    ::SetFocus(hWndMain);

    RECT rc;
    ::GetClientRect(s_hWndBase, &rc);
    RECT rcTmp = rc; rcTmp.left = (rc.right - rc.left) / 2; rcTmp.bottom = rcTmp.top + 30;
    CN3UIEdit::CreateEditWindow(s_hWndBase, rcTmp);

    CGameBase::StaticMemberInit();

    s_pSocket = new CAPISocket();
    s_pSocketSub = new CAPISocket();

    s_hCursorNormal     = LoadCursor(hInstance, MAKEINTRESOURCE(IDC_CURSOR_NORMAL));
    s_hCursorNormal1    = LoadCursor(hInstance, MAKEINTRESOURCE(IDC_CURSOR_NORMAL1));
    s_hCursorClick      = LoadCursor(hInstance, MAKEINTRESOURCE(IDC_CURSOR_CLICK));
    s_hCursorClick1     = LoadCursor(hInstance, MAKEINTRESOURCE(IDC_CURSOR_CLICK1));
    s_hCursorAttack     = LoadCursor(hInstance, MAKEINTRESOURCE(IDC_CURSOR_ATTACK));
    s_hCursorPreRepair  = LoadCursor(hInstance, MAKEINTRESOURCE(IDC_CURSOR_PRE_REPAIR));
    s_hCursorNowRepair  = LoadCursor(hInstance, MAKEINTRESOURCE(IDC_CURSOR_NOW_REPAIR));

    if (!CN3Base::s_Options.bWindowCursor)
    {
        s_pGameCursor = new CGameCursor();
        s_pGameCursor->LoadFromFile("ui\\cursor.uif");
    }

    SetGameCursor(s_hCursorNormal);

    s_pLocalInput = new CLocalInput();
    s_pLocalInput->Init(hInstance, hWndMain);

    if(CN3Base::s_Options.bSndEnable)
    {
        CN3Base::s_SndMgr.Init(s_hWndBase);
        CN3Base::s_SndMgr.SetDuplicated(CN3Base::s_Options.bSndDuplicated);
    }
    CN3FXBundle::SetEffectSndDistance(float(CN3Base::s_Options.iEffectSndDist));

    s_pFX = new CN3FXMgr();

    __TABLE_UI_RESRC* pTblUI = s_pTbl_UI.Find(NATION_ELMORAD);
    if(pTblUI == nullptr) {
        printf("ERROR: UI table is NULL.\n");
        system("pause");
        exit(-1);
    }

    s_pUIMgr = new CUIManager();
    s_pMsgBoxMgr = new CUIMessageBoxManager();

    CN3UIBase::EnableTooltip(pTblUI->szToolTip);

    s_pProcLogIn            = new CGameProcLogIn();
    s_pProcNationSelect     = new CGameProcNationSelect();
    s_pProcCharacterSelect  = new CGameProcCharacterSelect();
    s_pProcCharacterCreate  = new CGameProcCharacterCreate();
    s_pProcMain             = new CGameProcMain();
    s_pProcOption           = new CGameProcOption();
}

void CGameProcedure::StaticMemberRelease()
{
    delete s_pSocket; s_pSocket = nullptr;
    delete s_pSocketSub; s_pSocketSub = nullptr;
    delete s_pFX; s_pFX = nullptr;

    if(s_pPlayer)
    {
        int iRun = s_pPlayer->IsRunning();
        CGameProcedure::RegPutSetting("UserRun", &iRun, 4);
    }
    
    if(s_pEng)
    {
        e_ViewPoint eVP = s_pEng->ViewPoint();
        CGameProcedure::RegPutSetting("CameraMode", &eVP, 4);
    }

    if(s_pPlayer)
    {
        e_Nation eNation = s_pPlayer->m_InfoBase.eNation;
        __TABLE_UI_RESRC* pTbl = s_pTbl_UI.Find(eNation);
        if(pTbl)
        {
            CUIEndingDisplay Credit;
            Credit.LoadFromFile(pTbl->szEndingDisplay);
            Credit.Render();
        }
    }

    Sleep(1000);

    if (s_Options.bWindowMode)
    {
        DEVMODE dm = {};
        ::EnumDisplaySettings(nullptr, ENUM_REGISTRY_SETTINGS, &dm);

        if (dm.dmBitsPerPel != (DWORD) s_Options.iViewColorDepth)
        {
            dm.dmSize = sizeof(DEVMODE);
            dm.dmFields = DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT;
            ::ChangeDisplaySettings(&dm, CDS_FULLSCREEN);
        }
    }
    else
    {
        DEVMODE dm = {};
        ::EnumDisplaySettings(nullptr, ENUM_REGISTRY_SETTINGS, &dm);

        if (dm.dmPelsWidth != (DWORD) s_Options.iViewWidth
            || dm.dmPelsHeight != (DWORD) s_Options.iViewHeight
            || dm.dmBitsPerPel != (DWORD) s_Options.iViewColorDepth)
        {
            dm.dmSize = sizeof(DEVMODE);
            dm.dmFields = DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT;
            ::ChangeDisplaySettings(&dm, CDS_FULLSCREEN);
        }
    }

    if(s_pProcMain)
    {
        UIPostData_Write(UI_POST_WND_CHAT, s_pProcMain->m_pUIChatDlg);
        UIPostData_Write(UI_POST_WND_HOTKEY, s_pProcMain->m_pUIHotKeyDlg);
        UIPostData_Write(UI_POST_WND_HELP, s_pProcMain->m_pUIHelp);
        UIPostData_Write(UI_POST_WND_PARTY, s_pProcMain->m_pUIPartyOrForce);
        UIPostData_Write(UI_POST_WND_INFO, s_pProcMain->m_pUIMsgDlg);
    }

    delete s_pProcLogIn; s_pProcLogIn = nullptr;
    delete s_pProcNationSelect; s_pProcNationSelect = nullptr;
    delete s_pProcCharacterSelect; s_pProcCharacterSelect = nullptr;
    delete s_pProcCharacterCreate; s_pProcCharacterCreate = nullptr;
    delete s_pProcMain; s_pProcMain = nullptr;
    delete s_pProcOption; s_pProcOption = nullptr;

    if(s_pUILoading) delete s_pUILoading; s_pUILoading = nullptr;
    delete s_pMsgBoxMgr;
    delete s_pUIMgr; s_pUIMgr = nullptr;

    delete s_pLocalInput; s_pLocalInput = nullptr;
    delete s_pEng; s_pEng = nullptr;

    if(s_pGameCursor) delete s_pGameCursor; s_pGameCursor = nullptr;

    CGameBase::StaticMemberRelease();
}

void CGameProcedure::Tick()
{
    s_pLocalInput->Tick();
    if(s_pGameCursor) s_pGameCursor->Tick();

    ProcessUIKeyInput();

    uint32_t dwMouseFlags = s_pLocalInput->MouseGetFlag();
    POINT ptPrev = s_pLocalInput->MouseGetPosOld();
    POINT ptCur = s_pLocalInput->MouseGetPos();

    e_Nation eNation = s_pPlayer->m_InfoBase.eNation;
    if(dwMouseFlags & MOUSE_LBCLICK) SetGameCursor(((NATION_ELMORAD == eNation) ? s_hCursorClick1 : s_hCursorClick));
    else if(dwMouseFlags & MOUSE_LBCLICKED) SetGameCursor(((NATION_ELMORAD == eNation) ? s_hCursorNormal1 : s_hCursorNormal));
    if(dwMouseFlags & MOUSE_RBCLICKED)
    {
        if(s_pPlayer->m_bAttackContinous && s_pProcActive == s_pProcMain)
            SetGameCursor(s_hCursorAttack);
        else
            SetGameCursor(((NATION_ELMORAD == eNation) ? s_hCursorNormal1 : s_hCursorNormal));
    }

    uint32_t dwRet = 0;
    dwRet = s_pMsgBoxMgr->MouseProcAndTick(dwMouseFlags, s_pLocalInput->MouseGetPos(), s_pLocalInput->MouseGetPosOld());

    if(0 == dwRet)
    {
        dwRet = s_pUIMgr->MouseProc(dwMouseFlags, ptCur, ptPrev);
        s_pUIMgr->Tick();
    }

    s_pUIMgr->m_bDoneSomething = false;
    if(dwRet != UI_MOUSEPROC_NONE)
        s_pUIMgr->m_bDoneSomething = true;

    CN3Base::s_SndMgr.Tick();

    if(s_pLocalInput->IsKeyPress(DIK_NUMPADMINUS))
    {
        SYSTEMTIME st;
        ::GetLocalTime(&st);
        char szFN[128] = "";
        sprintf(szFN, "%d_%d_%d_%d.%d.%d.ksc", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
        this->CaptureScreenAndSaveToFile(szFN);
    }

    while (!s_pSocket->m_qRecvPkt.empty())
    {
        auto pkt = s_pSocket->m_qRecvPkt.front();
        if (!ProcessPacket(*pkt))
            CLogWriter::Write("Invalid Packet... (%d)", pkt->GetOpcode());

        delete pkt;
        s_pSocket->m_qRecvPkt.pop();
    }

    while (!s_pSocketSub->m_qRecvPkt.empty())
    {
        auto pkt = s_pSocketSub->m_qRecvPkt.front();
        if (!ProcessPacket(*pkt))
            break;

        delete pkt;
        s_pSocketSub->m_qRecvPkt.pop();
    }
}

void CGameProcedure::Render()
{
    if(s_pUIMgr) s_pUIMgr->Render();

    s_pMsgBoxMgr->Render();
    if(s_pGameCursor) s_pGameCursor->Render();
}

void CGameProcedure::TickActive()
{
    if(s_pProcActive != s_pProcPrev)
    {
        if(s_pProcPrev) s_pProcPrev->Release();
        if(s_pProcActive) s_pProcActive->Init();

        s_pProcPrev = s_pProcActive;
    }

    if(s_pProcActive) s_pProcActive->Tick();
}

void CGameProcedure::RenderActive()
{
    if(s_pProcActive == s_pProcPrev) s_pProcActive->Render();
}

bool CGameProcedure::CaptureScreenAndSaveToFile(const std::string& szFN)
{
    return true;
}

void CGameProcedure::ProcActiveSet(CGameProcedure* pProc)
{
    if (pProc == nullptr || s_pProcActive == pProc)
        return;

    if (s_pUIMgr != nullptr)
        s_pUIMgr->EnableOperationSet(true);

    CGameProcedure::MessageBoxClose(-1);

    s_pProcPrev = s_pProcActive;
    s_pProcActive = pProc;
}

void CGameProcedure::ReConnect()
{
    s_bNeedReportConnectionClosed = false;
    CGameProcedure::s_pSocket->ReConnect();
    s_bNeedReportConnectionClosed = true;
}

std::string CGameProcedure::MessageBoxPost(const std::string& szMsg, const std::string& szTitle, int iStyle, e_Behavior eBehavior)
{
    return s_pMsgBoxMgr->MessageBoxPost(szMsg, szTitle, iStyle, eBehavior);
}

void CGameProcedure::MessageBoxClose(const std::string& szMsg)
{
    s_pMsgBoxMgr->MessageBoxClose(szMsg);
}

void CGameProcedure::MessageBoxClose(int iMsgBoxIndex)
{
    if( iMsgBoxIndex == -1 )
        s_pMsgBoxMgr->MessageBoxCloseAll();
}

bool CGameProcedure::RegPutSetting(const char *ValueName, void *pValueData, long length)
{
    HKEY hKey;

    if ( RegOpenKey( HKEY_CURRENT_USER, GetStrRegKeySetting().c_str(), &hKey ) != ERROR_SUCCESS ) 
    {
        if ( RegCreateKey( HKEY_CURRENT_USER, GetStrRegKeySetting().c_str(), &hKey ) != ERROR_SUCCESS )
        {
            __ASSERT(0, "Registry Create Failed!!!");
            return false;
        }
        if(RegOpenKey( HKEY_CURRENT_USER, GetStrRegKeySetting().c_str(), &hKey ) != ERROR_SUCCESS ) 
        {
            __ASSERT(0, "Registry Open Failed!!!");
            return false;
        }
    }

    if ( RegSetValueEx( hKey, ValueName, 0, REG_BINARY, (const uint8_t *)pValueData, length ) != ERROR_SUCCESS )
    {
        __ASSERT(0, "Registry Write Failed!!!");
        RegCloseKey( hKey );
        return false;
    }

    if ( RegCloseKey( hKey ) != ERROR_SUCCESS ) 
    {
        __ASSERT(0, "Registry Close Failed!!!");
        return false;
    }

    return true;
}

bool CGameProcedure::RegGetSetting(const char *ValueName, void *pValueData, long length)
{
    HKEY hKey;
    DWORD Type;
    DWORD len;

    len = length;

    if ( RegOpenKey( HKEY_CURRENT_USER, GetStrRegKeySetting().c_str(), &hKey ) != ERROR_SUCCESS ) 
    {
        return false;
    }

    if ( RegQueryValueEx( hKey, ValueName, nullptr, &Type, (uint8_t *)pValueData, &len ) != ERROR_SUCCESS )
    {
        RegCloseKey( hKey );
        return false;
    }

    if ( RegCloseKey( hKey ) != ERROR_SUCCESS ) 
    {
        return false;
    }

    return true;
}

void CGameProcedure::UIPostData_Write(const std::string& szKey, CN3UIBase* pUI)
{
    if(szKey.empty() || nullptr == pUI) return;

    __WndInfo WI;
    lstrcpyn(WI.szName, szKey.c_str(), 16);
    WI.bVisible = pUI->IsVisible();
    WI.ptPosition = pUI->GetPos();

    RegPutSetting(WI.szName, &WI, sizeof(__WndInfo) );
}

void CGameProcedure::UIPostData_Read(const std::string& szKey, CN3UIBase* pUI, int iDefaultX, int iDefaultY)
{
    if(szKey.empty() || nullptr == pUI) return;

    __WndInfo WI;
    WI.ptPosition.x = iDefaultX;
    WI.ptPosition.y = iDefaultY;
    if(false == RegGetSetting(szKey.c_str(), &WI, sizeof(__WndInfo))) WI.bVisible = true;

    RECT rc = pUI->GetRegion();

    if (WI.ptPosition.x < 0) WI.ptPosition.x = 0;
    if (WI.ptPosition.x + (rc.right - rc.left) > (int)s_CameraData.vp.Width)
        WI.ptPosition.x = s_CameraData.vp.Width - (rc.right - rc.left);
    if (WI.ptPosition.y < 0) WI.ptPosition.y = 0;
    if (WI.ptPosition.y + (rc.bottom - rc.top) >(int)s_CameraData.vp.Height)
        WI.ptPosition.y = s_CameraData.vp.Height - (rc.bottom - rc.top);

    pUI->SetVisible(WI.bVisible);
    if(0 == WI.ptPosition.x && 0 == WI.ptPosition.y)
        pUI->SetPos(iDefaultX, iDefaultY);
    else pUI->SetPos(WI.ptPosition.x, WI.ptPosition.y);
}

void CGameProcedure::SetGameCursor(HCURSOR hCursor, bool bLocked)
{
    if(s_pGameCursor)
    {
        e_Cursor eCursor = CURSOR_KA_NORMAL;

        if(hCursor == s_hCursorNormal)
            eCursor = CURSOR_KA_NORMAL;
        else if(hCursor == s_hCursorNormal1)
            eCursor = CURSOR_EL_NORMAL;
        else if(hCursor == s_hCursorClick)
            eCursor = CURSOR_KA_CLICK;
        else if(hCursor == s_hCursorClick1)
            eCursor = CURSOR_EL_CLICK;
        else if(hCursor == s_hCursorAttack)
            eCursor = CURSOR_ATTACK;
        else if(hCursor == s_hCursorPreRepair)
            eCursor = CURSOR_PRE_REPAIR;
        else if(hCursor == s_hCursorNowRepair)
            eCursor = CURSOR_NOW_REPAIR;
        else if(hCursor == nullptr)
            eCursor = CURSOR_UNKNOWN;

        SetGameCursor(eCursor, bLocked);

        if ((!m_bCursorLocked) && bLocked)
        {
            m_bCursorLocked = true;
        }
    }
    else
    {
        if ((m_bCursorLocked) && (!bLocked) ) return;
        else if ( ((m_bCursorLocked) && bLocked) || ((!m_bCursorLocked) && !bLocked) )
        {
            SetCursor(hCursor);
            return;
        }
        else if ((!m_bCursorLocked) && bLocked)
        {
            m_hPrevGameCursor = GetCursor();
            m_bCursorLocked = true;
            SetCursor(hCursor);
        }
    }
}

void CGameProcedure::SetGameCursor(e_Cursor eCursor, bool bLocked)
{
    if(s_pGameCursor == nullptr) return;
    s_pGameCursor->SetGameCursor(eCursor, bLocked);
}

void CGameProcedure::RestoreGameCursor()
{
    if(s_pGameCursor)
    {
        if (m_bCursorLocked) 
            m_bCursorLocked = false;

        if(s_pGameCursor) s_pGameCursor->RestoreGameCursor();
    }
    else
    {
        if (m_bCursorLocked) 
            m_bCursorLocked = false;

        SetCursor(m_hPrevGameCursor);    
    }
}

std::string CGameProcedure::GetStrRegKeySetting()
{
    char szBuff[256];
    sprintf(szBuff, "Software\\KnightOnline\\%s_%s_%d", s_szAccount.c_str(), s_szServer.c_str(), s_iChrSelectIndex);
    return szBuff;
}

bool CGameProcedure::ProcessPacket(Packet& pkt)
{
    int iCmd = pkt.read<uint8_t>();
    switch ( iCmd )
    {
        case WIZ_COMPRESS_PACKET:
            this->MsgRecv_CompressedPacket(pkt);
            return true;

        case WIZ_VERSION_CHECK:
            this->MsgRecv_VersionCheck(pkt);
            return true;

        case WIZ_LOGIN:
            this->MsgRecv_GameServerLogIn(pkt);
            return true;

        case WIZ_SERVER_CHANGE:
        {
            int iLen = 0;
            std::string szName, szIP;
            iLen = pkt.read<int16_t>();
            pkt.readString(szIP, iLen);
            uint32_t dwPort = pkt.read<int16_t>();
            s_pPlayer->m_InfoExt.iZoneInit = pkt.read<uint8_t>();
            s_pPlayer->m_InfoExt.iZoneCur = pkt.read<uint8_t>();
            int iVictoryNation = pkt.read<uint8_t>();
            CGameProcedure::LoadingUIChange(iVictoryNation);

            s_bNeedReportConnectionClosed = false;
            s_pSocket->Disconnect();
            Sleep(2000);
            int iErr = s_pSocket->Connect(s_hWndBase, szIP.c_str(), dwPort);
            s_bNeedReportConnectionClosed = true;

            if(iErr) this->ReportServerConnectionFailed("Current Zone", iErr, true);
            else
            {
                this->MsgSend_VersionCheck(); 
            }
        }
        return true;

        case WIZ_SEL_CHAR:
        {
            this->MsgRecv_CharacterSelect(pkt);
        }
        return true;
    }

    return false;
}

void CGameProcedure::ReportServerConnectionFailed(const std::string& szServerName, int iErrCode, bool bNeedQuitGame)
{
    char szErr[256];
    std::string szFmt;
    ::_LoadStringFromResource(IDS_FMT_CONNECT_ERROR, szFmt);
    sprintf(szErr, szFmt.c_str(), szServerName.c_str(), iErrCode);
    
    e_Behavior eBehavior = ((bNeedQuitGame) ? BEHAVIOR_EXIT : BEHAVIOR_NOTHING);
    CGameProcedure::MessageBoxPost(szErr, "", MB_OK, eBehavior);
}

void CGameProcedure::ReportServerConnectionClosed(bool bNeedQuitGame)
{
    if(!s_bNeedReportConnectionClosed) return;

    std::string szMsg;
    ::_LoadStringFromResource(IDS_CONNECTION_CLOSED, szMsg);
    e_Behavior eBehavior = ((bNeedQuitGame) ? BEHAVIOR_EXIT : BEHAVIOR_NOTHING);
    CGameProcedure::MessageBoxPost(szMsg, "", MB_OK, eBehavior);

    if(s_pPlayer)
    {
        __Vector3 vPos = s_pPlayer->Position();
        CLogWriter::Write("Socket Closed... Zone(%d) Pos(%.1f, %.1f, %.1f) Exp(%d)",
            s_pPlayer->m_InfoExt.iZoneCur, vPos.x, vPos.y, vPos.z, s_pPlayer->m_InfoExt.iExp);
    }
    else
    {
        CLogWriter::Write("Socket Closed...");
    }

    if(s_pSocket) s_pSocket->Release();
}

void CGameProcedure::ReportDebugStringAndSendToServer(const std::string& szDebug)
{
    if(szDebug.empty()) return;

    CLogWriter::Write(szDebug.c_str());

    if(s_pSocket && s_pSocket->IsConnected())
    {
        int iLen = szDebug.size();
        std::vector<uint8_t> buffer;
        buffer.assign(iLen + 4, 0x00);
        int iOffset=0;
        s_pSocket->MP_AddByte(&(buffer[0]), iOffset, WIZ_DEBUG_STRING_PACKET);
        s_pSocket->MP_AddShort(&(buffer[0]), iOffset, iLen);
        s_pSocket->MP_AddString(&(buffer[0]), iOffset, szDebug);
        s_pSocket->Send(&(buffer[0]), iOffset);
    }
}

void CGameProcedure::MsgSend_GameServerLogIn()
{
    uint8_t byBuff[128];
    int iOffset = 0;

    CAPISocket::MP_AddByte(byBuff, iOffset, WIZ_LOGIN);
    CAPISocket::MP_AddShort(byBuff, iOffset, (int16_t)s_szAccount.size());
    CAPISocket::MP_AddString(byBuff, iOffset, s_szAccount);
    CAPISocket::MP_AddShort(byBuff, iOffset, (int16_t)s_szPassWord.size());
    CAPISocket::MP_AddString(byBuff, iOffset, s_szPassWord);
        
    s_pSocket->Send(byBuff, iOffset);
}

void CGameProcedure::MsgSend_VersionCheck()
{
    int iOffset = 0;
    uint8_t byBuffs[4];
    CAPISocket::MP_AddByte(byBuffs, iOffset, WIZ_VERSION_CHECK);
    s_pSocket->Send(byBuffs, iOffset);

#ifdef _CRYPTION
    s_pSocket->m_bEnableSend = FALSE;
#endif
}

void CGameProcedure::MsgSend_CharacterSelect()
{
    uint8_t byBuff[64];
    int iOffset = 0;
    CAPISocket::MP_AddByte(byBuff, iOffset, WIZ_SEL_CHAR);
    CAPISocket::MP_AddShort(byBuff, iOffset, (int16_t)s_szAccount.size());
    CAPISocket::MP_AddString(byBuff, iOffset, s_szAccount);
    CAPISocket::MP_AddShort(byBuff, iOffset, (int16_t)s_pPlayer->IDString().size());
    CAPISocket::MP_AddString(byBuff, iOffset, s_pPlayer->IDString());
    CAPISocket::MP_AddByte(byBuff, iOffset, s_pPlayer->m_InfoExt.iZoneInit);
    CAPISocket::MP_AddByte(byBuff, iOffset, s_pPlayer->m_InfoExt.iZoneCur);
    s_pSocket->Send(byBuff, iOffset);

    CLogWriter::Write("MsgSend_CharacterSelect - name(%s) zone(%d)",
        s_pPlayer->IDString().c_str(), s_pPlayer->m_InfoExt.iZoneCur);
}

void CGameProcedure::MsgRecv_CompressedPacket(Packet& pkt)
{
    uint16_t compressedLength = pkt.read<uint16_t>();
    uint16_t originalLength = pkt.read<uint16_t>();
    uint32_t crc = pkt.read<uint32_t>();

    uint8_t * decompressedBuffer = Compression::DecompressWithCRC32(pkt.contents() + pkt.rpos(), compressedLength, originalLength, crc);
    if (decompressedBuffer == nullptr)
        return;

    Packet decompressedPkt;
    decompressedPkt.append(decompressedBuffer, originalLength);
    delete[] decompressedBuffer;

    ProcessPacket(decompressedPkt);
}

int CGameProcedure::MsgRecv_VersionCheck(Packet& pkt)
{
    int iVersion = pkt.read<int16_t>();
#ifdef _CRYPTION
    uint64_t iPublicKey = pkt.read<uint64_t>();
    CAPISocket::InitCrypt(iPublicKey);
    s_pSocket->m_bEnableSend = TRUE;
#endif

    if(iVersion != CURRENT_VERSION)
    {
        char szErr[256];

        int iLangID = ::GetUserDefaultLangID();
        if(0x0404 == iLangID)
        {
            std::string szFmt;
            ::_LoadStringFromResource(IDS_VERSION_CONFIRM_TW, szFmt);
            CGameProcedure::MessageBoxPost(szFmt, "", MB_OK, BEHAVIOR_EXIT);
        }
        else
        {
            std::string szFmt;
            ::_LoadStringFromResource(IDS_VERSION_CONFIRM, szFmt);
            sprintf(szErr, szFmt.c_str(), CURRENT_VERSION / 1000.0f, iVersion / 1000.0f);
            CGameProcedure::MessageBoxPost(szErr, "", MB_OK, BEHAVIOR_EXIT);
        }
    }

    return iVersion;
}

int CGameProcedure::MsgRecv_GameServerLogIn(Packet& pkt)
{
    int iNation = pkt.read<uint8_t>();
    return iNation;
}

bool CGameProcedure::MsgRecv_CharacterSelect(Packet& pkt)
{
    int iResult = pkt.read<uint8_t>();
    if(1 == iResult)
    {
        int iZoneCur = pkt.read<uint8_t>();
        float fX = (pkt.read<uint16_t>())/10.0f;
        float fZ = (pkt.read<uint16_t>())/10.0f;
        float fY = (pkt.read<int16_t>())/10.0f;

        int iVictoryNation = pkt.read<uint8_t>();
        CGameProcedure::LoadingUIChange(iVictoryNation);

        int iZonePrev;
        if(N3FORMAT_VER_DEFAULT & N3FORMAT_VER_1264) {
            iZonePrev = s_pPlayer->m_InfoExt.iZoneCur = 10*iZoneCur;
        } else {
            iZonePrev = s_pPlayer->m_InfoExt.iZoneCur = iZoneCur;
        }
        s_pPlayer->PositionSet(__Vector3(fX, fY, fZ), true);

        CLogWriter::Write("MsgRecv_CharacterSelect - name(%s) zone(%d -> %d)", s_pPlayer->m_InfoBase.szID.c_str(), iZonePrev, iZoneCur);
        return true;
    }
    else
    {
        CLogWriter::Write("MsgRecv_CharacterSelect - failed(%d)", iResult);
        return false;
    }

    if(iResult) return true;
    else return false;
}

void CGameProcedure::ProcessUIKeyInput(bool bEnable)
{
    s_bKeyPressed = false;

    if(!bEnable)
    {
        if(s_bKeyPress)
        {
            for(int i = 0; i < NUMDIKEYS; i++)
            {
                if(s_pLocalInput->IsKeyPressed(i))
                {
                    if(!s_bKeyPressed) s_bKeyPress = false;
                    break;
                }
            }
        }
        return;
    }

    CN3UIBase* pMsgBox = s_pMsgBoxMgr->GetFocusMsgBox();
    CN3UIBase* pUIFocus = s_pUIMgr->GetFocusedUI();

    if(pMsgBox && pMsgBox->IsVisible())
    {
        for(int i = 0; i < NUMDIKEYS; i++)
        {
            if(s_pLocalInput->IsKeyPress(i))
                s_bKeyPress |= pMsgBox->OnKeyPress(i);
            if(s_pLocalInput->IsKeyPressed(i))
                s_bKeyPressed |= pMsgBox->OnKeyPressed(i);
        }
    }
    else if(pUIFocus && pUIFocus->IsVisible())
    {
        for(int i = 0; i < NUMDIKEYS; i++)
        {
            if(s_pLocalInput->IsKeyPress(i))
            {
                if(pUIFocus->m_pChildUI && pUIFocus->m_pChildUI->IsVisible())
                    s_bKeyPress |= pUIFocus->m_pChildUI->OnKeyPress(i);
                else
                    s_bKeyPress |= pUIFocus->OnKeyPress(i);
            }
            if(s_pLocalInput->IsKeyPressed(i))
            {
                if(pUIFocus->m_pChildUI && pUIFocus->m_pChildUI->IsVisible())
                    s_bKeyPressed |= pUIFocus->m_pChildUI->OnKeyPressed(i);
                else
                    s_bKeyPressed |= pUIFocus->OnKeyPressed(i);
            }
        }
    }

    if(s_bKeyPress)
    {
        for(int i = 0; i < NUMDIKEYS; i++)
        {
            if(s_pLocalInput->IsKeyPressed(i))
            {
                if(!s_bKeyPressed) s_bKeyPress = false;
                break;
            }
        }
    }
}

bool CGameProcedure::IsUIKeyOperated()
{
    if (!s_bKeyPress && !s_bKeyPressed)
        return false;

    return true;
}

void CGameProcedure::LoadingUIChange(int iVictoryNation)
{
    if(s_pPlayer->m_InfoExt.iVictoryNation == iVictoryNation)
        return;

    s_pPlayer->m_InfoExt.iVictoryNation = iVictoryNation;

    std::string szLoading;
    if(s_pUILoading) delete s_pUILoading; s_pUILoading = nullptr;

    s_pUILoading = new CUILoading();
    __ASSERT(s_pUILoading, "로딩화면 생성 실패");
    if(s_pUILoading == nullptr) return;

    __TABLE_UI_RESRC* pTblUI = s_pTbl_UI.Find(NATION_ELMORAD);
    __ASSERT(pTblUI, "기본 UI 가 없습니다.");
    if(pTblUI == nullptr) return;

    switch(iVictoryNation)
    {
    case VICTORY_ABSENCE:
        szLoading = pTblUI->szLoading;
        break;
    case VICTORY_ELMORAD:
        szLoading = pTblUI->szElLoading;
        break;
    case VICTORY_KARUS:
        szLoading = pTblUI->szKaLoading;
        break;
    default:
        szLoading = pTblUI->szLoading;
        break;
    }

    s_pUILoading->LoadFromFile(szLoading);
}
