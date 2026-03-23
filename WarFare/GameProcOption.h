#pragma once

#include "GameProcedure.h"

class CGameProcOption : public CGameProcedure
{
public:
    void Init() override;
    void Release() override;
    void Tick() override;
    void Render() override;
    
    CGameProcOption();
    virtual ~CGameProcOption();
};
