#pragma once

#include "GameProcedure.h"

class CGameProcNationSelect : public CGameProcedure
{
public:
    class CUINationSelectDlg* m_pUINationSelectDlg;

protected:
    bool ProcessPacket(Packet& pkt) override;

public:
    void MsgSendNationSelect(e_Nation eNation);

    void Release() override;
    void Init() override;
    void Tick() override;
    void Render() override;

    CGameProcNationSelect();
    virtual ~CGameProcNationSelect();
};
