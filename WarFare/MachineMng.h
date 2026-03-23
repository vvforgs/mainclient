#pragma once

class CMachineBase;

#include "GameBase.h"

typedef std::list<CMachineBase*>::iterator it_Machine;

class CMachineMng : public CGameBase  
{
public:
    CMachineMng();
    virtual ~CMachineMng();

public:
protected:
    std::list<CMachineBase*> m_Machines;

public:
    virtual void Release();
    void Render();
    void Tick();
protected:
    CMachineBase* GetMachine(const std::string& szID);
};
