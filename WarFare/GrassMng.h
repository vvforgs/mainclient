#pragma once

#include "GameBase.h"
#include <list>
#include "GrassBoard.h"

#define GRASS_MAX 11
#define GRASS_TILENUM 11
#define GRASS_MAKENEW  1
#define GRASS_MAKEUSE  2

class CGameProcedure;
class CN3Terrain;

class CGrassMng : public CGameBase
{
protected:
    CGrassBoard     m_pGrasses[GRASS_TILENUM][GRASS_TILENUM];
    float           m_fChkRange[4];

    bool            m_bChkZoneChange;
    uint16_t        m_usDrawIndex;

    CN3Texture*     m_txTexture[8];
#ifdef _DEBUG
    char            m_strFileName[8][_MAX_PATH];
#endif
    int             m_iFileMaxNum;

protected:
    void LoadFromFile(const char* szFileName, __Vector3 CamPo);
    int  SetFile(int iTexIndex, uint8_t ucTexOrgIndex, __Vector3 CamPo);
    float RandomGenf(float max, float min);
    void ChkThisZoneUseGrass(int nGrassUseOrder);

    void FindGrassIndex(uint8_t GrassIndex, int& nFineGrass, uint8_t& ucFineIndex);
    void FindGrassIndex(const uint8_t uCGrassMngOrder, int* pnInputGrass, uint8_t* GrassIndex, int& nGrassTotNum);

    void ChkTileRange(float fCamX, float fCamZ);
    void FineNewTile(uint16_t* Tile, int& iCount, float* ChkRange, float* LargeRange);

public:
    void Init(__Vector3 CamPo);
    void Tick(CGameProcedure* pProc);
    void Render();
    void Release();

    bool ChangeZone();

    bool IsInRect(float fPoX, float fPoY, float* fRange);

public:
    CGrassMng();
    virtual ~CGrassMng();
};
