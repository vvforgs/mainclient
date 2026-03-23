#include "stdafx.h"
#include "MachineBase.h"
#include "Catapult.h"
#include "MachineMng.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CMachineMng::CMachineMng()
{
    Release();
}

CMachineMng::~CMachineMng()
{
    Release();
}

void CMachineMng::Release()
{
    CMachineBase* pMachine = nullptr;
    it_Machine it = m_Machines.begin();
    int iSize = m_Machines.size();
    for(int i = 0; i < iSize; i++, it++)
    {
        delete *it;
    }
    m_Machines.clear();
}

void CMachineMng::Render()
{
    CMachineBase* pMachine = nullptr;
    it_Machine it = m_Machines.begin();
    int iSize = m_Machines.size();
    for(int i = 0; i < iSize; i++, it++)
    {
        pMachine = *it;
        if (pMachine) pMachine->Render();
    }
}

void CMachineMng::Tick()
{
    CMachineBase* pMachine = nullptr;
    it_Machine it = m_Machines.begin();
    int iSize = m_Machines.size();
    for(int i = 0; i < iSize; i++, it++)
    {
        pMachine = *it;
        if(nullptr == pMachine) continue;

        pMachine->Tick(-1);
    }
}

CMachineBase* CMachineMng::GetMachine(const std::string& szID)
{
    if(szID.empty()) return nullptr;

    CMachineBase* pMachine = nullptr;
    it_Machine it = m_Machines.begin();
    int iSize = m_Machines.size();
    for(int i = 0; i < iSize; i++, it++)
    {
        pMachine = *it;
        
        if (pMachine->m_szID == szID) return pMachine;
    }
    return nullptr;
}
