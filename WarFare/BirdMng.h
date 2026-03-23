#pragma once

#include "N3Base.h"

typedef struct __TABLE_BIRD
{
    uint32_t dwID;
    char* pszTerrainFN;
    char* pszColorMapFN;
    char* pszObjectPostDataFN;
} TABLE_BIRD;

class CBird;

class CBirdMng : public CN3Base  
{
public:
    CBirdMng();
    virtual ~CBirdMng();

protected:
    CBird* m_pBird;
    int m_iBirdCount;

public:
    virtual void Release();
    void Tick();
    void Render();
    void LoadFromFile(const std::string& szFN);
};
