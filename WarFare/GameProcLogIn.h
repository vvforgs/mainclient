#pragma once

#include "GameProcedure.h"

class CGameProcLogIn : public CGameProcedure
{
public:
    class CN3Chr*       m_pChr;
    class CN3Texture*   m_pTexBkg;
    class CUILogIn*     m_pUILogIn;

    class CN3Camera*    m_pCamera;
    class CN3Light*     m_pLights[3];

    bool            m_bLogIn;
    std::string     m_szRegistrationSite;

public:
    void    MsgRecv_GameServerGroupList(Packet& pkt);
    void    MsgRecv_AccountLogIn(int iCmd, Packet& pkt);
    int     MsgRecv_VersionCheck(Packet& pkt) override;
    int     MsgRecv_GameServerLogIn(Packet& pkt) override;

    bool    MsgSend_AccountLogIn(enum e_LogInClassification eLIC);

    void Release();
    void Init();
    void Tick();
    void Render();

protected:
    bool ProcessPacket(Packet& pkt) override;

public:
    void ConnectToGameServer();
    CGameProcLogIn();
    virtual ~CGameProcLogIn();
};
