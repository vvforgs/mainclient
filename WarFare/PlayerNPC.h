#pragma once

#include "PlayerBase.h"
#include "GameBase.h"

class CPlayerNPC : public CPlayerBase
{
    friend class CPlayerOtherMgr;
public:
    void MoveTo(float fPosX, float fPosY, float fPosZ, float fMoveSpeed, int iMoveMode);
    void Tick() override;

    CPlayerNPC();
    virtual ~CPlayerNPC();
};
