#pragma once

enum e_LogInClassification { LIC_KNIGHTONLINE = 0, LIC_MGAME = 1, LIC_DAUM = 2 };

#include "GameDef.h"
#include "GameBase.h"

class Packet;

#include "N3WorldManager.h"

#define     UI_POST_WND_CHAT       "Wnd_Chat"
#define     UI_POST_WND_HOTKEY     "Wnd_Hotkey"
#define     UI_POST_WND_PARTY      "Wnd_Party"
#define     UI_POST_WND_HELP       "Wnd_Help"
#define     UI_POST_WND_INFO       "Wnd_Msg"

const int MAX_MSG_BOX = 4;

struct __WndInfo
{
    char            szName[16];
    bool            bVisible;
    POINT           ptPosition;

    __WndInfo() { memset(this, 0, sizeof(__WndInfo)); }
};

class CHotkeyData 
{
public:
    int row;
    int column;
    int iID;

    CHotkeyData() { memset(this, 0, sizeof(CHotkeyData)); }
    CHotkeyData(int rw, int cl, int id) 
    {
        CHotkeyData();
        row = rw; column = cl; iID = id;
    }
};

class CGameProcedure : public CGameBase
{
public:
    static class CN3SndObjStream*  s_pSnd_BGM;
    static class CLocalInput*      s_pLocalInput;
    static class CAPISocket*       s_pSocket;
    static class CAPISocket*       s_pSocketSub;
    static class CGameEng*         s_pEng;
    static class CN3FXMgr*         s_pFX;
    
    static class CUIManager*       s_pUIMgr;
    static class CUILoading*       s_pUILoading;
    static class CUIMessageBoxManager* s_pMsgBoxMgr;

    static class CGameProcLogIn*           s_pProcLogIn;
    static class CGameProcNationSelect*    s_pProcNationSelect;
    static class CGameProcCharacterCreate* s_pProcCharacterCreate;
    static class CGameProcCharacterSelect* s_pProcCharacterSelect;
    static class CGameProcMain*            s_pProcMain;
    static class CGameProcOption*          s_pProcOption;

    static class CGameProcedure*   s_pProcPrev;
    static class CGameProcedure*   s_pProcActive;

    static class CGameCursor*      s_pGameCursor;

    static HCURSOR s_hCursorNormal;
    static HCURSOR s_hCursorNormal1;
    static HCURSOR s_hCursorClick;
    static HCURSOR s_hCursorClick1;
    static HCURSOR s_hCursorAttack;
    static HCURSOR s_hCursorPreRepair;
    static HCURSOR s_hCursorNowRepair;

    static e_LogInClassification   s_eLogInClassification;
    static std::string             s_szAccount;
    static std::string             s_szPassWord;
    static std::string             s_szServer;
    static int                     s_iChrSelectIndex;

    static bool     m_bCursorLocked;
    static HCURSOR  m_hPrevGameCursor;
    static HWND     s_hWndSubSocket;

    static bool     s_bNeedReportConnectionClosed;
    static bool     s_bWindowed;
    static bool     s_bKeyPress;
    static bool     s_bKeyPressed;

    static bool     s_bIsRestarting;
    static bool     s_bIsWindowInFocus;

public:
    static std::string MessageBoxPost(const std::string& szMsg, const std::string& szTitle, int iStyle, e_Behavior eBehavior = BEHAVIOR_NOTHING);
    static void MessageBoxClose(const std::string& szMsg);
    static void MessageBoxClose(int iMsgBoxIndex);

    static void ProcActiveSet(CGameProcedure* pProc);
    static void ReConnect();
    
    static void ReportServerConnectionFailed(const std::string& szServerName, int iErrCode, bool bNeedQuitGame);
    static void ReportServerConnectionClosed(bool bNeedQuitGame);
    static void ReportDebugStringAndSendToServer(const std::string& szDebug);

    virtual int     MsgRecv_VersionCheck(Packet& pkt);
    virtual int     MsgRecv_GameServerLogIn(Packet& pkt);
    virtual bool    MsgRecv_CharacterSelect(Packet& pkt);

    static void     MsgSend_GameServerLogIn();
    void            MsgSend_VersionCheck();
    virtual void    MsgSend_CharacterSelect();
    void            MsgRecv_CompressedPacket(Packet& pkt);

    void Release() override;
    virtual void Init();
    virtual void Tick();
    virtual void Render();
    virtual void ProcessUIKeyInput(bool bEnable = true);

    static bool IsUIKeyOperated();
    static void StaticMemberInit(HINSTANCE hInstance, HWND hWndMain);
    static void StaticMemberRelease();

    static void TickActive();
    static void RenderActive();

    static bool RegPutSetting(const char *ValueName, void *pValueData, long length);
    static bool RegGetSetting(const char *ValueName, void *pValueData, long length);

    static void UIPostData_Read(const std::string& szKey, class CN3UIBase* pUI, int iDefaultX, int iDefaultY);
    static void UIPostData_Write(const std::string& szKey, CN3UIBase* pUI);

    static bool CaptureScreenAndSaveToFile(const std::string& szFN);

    static void SetGameCursor(HCURSOR hCursor, bool bLocked = false);
    static void SetGameCursor(e_Cursor eCursor, bool bLocked = false);
    static void RestoreGameCursor();

protected:
    virtual bool ProcessPacket(Packet& pkt);

private:
    static std::string GetStrRegKeySetting();

public:
    void LoadingUIChange(int iVictoryNation);
    CGameProcedure();
    virtual ~CGameProcedure();
};
