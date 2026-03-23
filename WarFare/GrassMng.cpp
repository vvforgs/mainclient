#include "stdafx.h"
#include "GameProcMain.h"
#include "N3WorldManager.h"
#include "N3Terrain.h"
#include "GameEng.h"
#include "GrassMng.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

enum {GRASS_LEFT=0,GRASS_TOP,GRASS_RIGHT,GRASS_BOTTOM};

CGrassMng::CGrassMng()
{
    Release();
}

CGrassMng::~CGrassMng()
{
    CLogWriter::Write("CGrassMng::~CGrassMng -> 소멸자");
    Release();
    CLogWriter::Write("CGrassMng::~CGrassMng -> 소멸자 finish");
}

void CGrassMng::Init(__Vector3 CamPo)
{
    for(int i=0;i<GRASS_TILENUM;++i)
        for(int j=0;j<GRASS_TILENUM;++j)
        {
            m_pGrasses[i][j].Init(CamPo,BOARD_Y);
            m_pGrasses[i][j].SetBrightInit(12,15);
        }
}

void CGrassMng::Tick(CGameProcedure* pProc)
{
    if(m_bChkZoneChange==false) return;

    __Vector3 vCamPos = pProc->s_pEng->s_CameraData.vEye;

    ChkTileRange(vCamPos.x,vCamPos.z);

    bool IsCamOut;
    CGrassBoard* pGrassBoard = &m_pGrasses[0][0];
    for(int i=0;i<GRASS_TILENUM;++i)
        for(int j=0;j<GRASS_TILENUM;++j,++pGrassBoard)
        {
            pGrassBoard->ScaleSet(1.5f, 1.5f, 1.5f);

            vCamPos = pGrassBoard->GetPo();
            IsCamOut = pProc->s_pEng->s_CameraData.IsOutOfFrustum(vCamPos,3);
            if(IsCamOut)
            {
                pGrassBoard->m_bCamOut = true;
                continue;
            }

            pGrassBoard->m_bCamOut = false;
            pGrassBoard->Tick(ACT_WORLD->GetTerrainRef());
        }
}

void CGrassMng::FindGrassIndex(uint8_t GrassIndex, int& nFineGrass, uint8_t& ucFineIndex)
{
    int GrassInputCount;
    int InputGrass[8];
    uint8_t InputGrassOrg[8];
    nFineGrass=0;

    FindGrassIndex(GrassIndex,InputGrass,InputGrassOrg,GrassInputCount);

    if(GrassInputCount>0)
    {
        nFineGrass = (int)(rand()%GrassInputCount);
    }

    ucFineIndex = InputGrassOrg[nFineGrass];
    nFineGrass = InputGrass[nFineGrass];
}

void CGrassMng::Render()
{
    if(m_bChkZoneChange==false) return;

    DWORD dwLighting;
    CN3Base::s_lpD3DDev->GetRenderState(D3DRS_LIGHTING, &dwLighting);

    DWORD dwAlphaBlend, dwTextureFactor;
    CN3Base::s_lpD3DDev->GetRenderState(D3DRS_ALPHABLENDENABLE, &dwAlphaBlend);
    CN3Base::s_lpD3DDev->GetRenderState(D3DRS_TEXTUREFACTOR, &dwTextureFactor);
    
    DWORD dwAlphaOP, dwAlphaArg1,dwAlphaArg2;
    CN3Base::s_lpD3DDev->GetTextureStageState(0, D3DTSS_ALPHAOP, &dwAlphaOP);
    CN3Base::s_lpD3DDev->GetTextureStageState(0, D3DTSS_ALPHAARG1, &dwAlphaArg1);
    CN3Base::s_lpD3DDev->GetTextureStageState(0, D3DTSS_ALPHAARG1, &dwAlphaArg2);

    CN3Base::s_lpD3DDev->SetRenderState( D3DRS_LIGHTING, TRUE );  
    CN3Base::s_lpD3DDev->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    CN3Base::s_lpD3DDev->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    CN3Base::s_lpD3DDev->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);

    CN3Base::s_lpD3DDev->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    CN3Base::s_lpD3DDev->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    CN3Base::s_lpD3DDev->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);

    for(int i=0;i<GRASS_TILENUM;++i)
        for(int j=0;j<GRASS_TILENUM;++j)
            m_pGrasses[i][j].Render(m_txTexture);

    CN3Base::s_lpD3DDev->SetRenderState( D3DRS_LIGHTING, dwLighting );  
    CN3Base::s_lpD3DDev->SetTextureStageState(0, D3DTSS_ALPHAOP, dwAlphaOP);
    CN3Base::s_lpD3DDev->SetTextureStageState(0, D3DTSS_ALPHAARG1, dwAlphaArg1);
    CN3Base::s_lpD3DDev->SetTextureStageState(0, D3DTSS_ALPHAARG1, dwAlphaArg2);
    CN3Base::s_lpD3DDev->SetRenderState(D3DRS_ALPHABLENDENABLE, dwAlphaBlend);
    CN3Base::s_lpD3DDev->SetRenderState(D3DRS_TEXTUREFACTOR, dwTextureFactor);
}

void CGrassMng::Release()
{
    m_bChkZoneChange = false;

    CLogWriter::Write("CGrassMng::Release -> ZeroMemory");
    ZeroMemory(m_fChkRange,sizeof(m_fChkRange));

    for(int i=0;i<m_iFileMaxNum;i++)
    {
        CLogWriter::Write("CGrassMng::Release s_MngTex.Delete(%d)",m_txTexture[i]);
        CGameBase::s_MngTex.Delete(&m_txTexture[i]);
    }

    m_iFileMaxNum = 0;
    m_usDrawIndex=0;
}

int CGrassMng::SetFile(int iTexIndex, uint8_t ucTexOrgIndex, __Vector3 CamPo)
{
    return 0;
}

inline float CGrassMng::RandomGenf(float max, float min)
{
    if ( max == min ) return max;
    if ( min > max ) { float b = min; min = max; max = b; }
    int k = rand()%(int)((max*100-min*100));    

    return (float)((float)(k*0.01f)+min);
}

void CGrassMng::FindGrassIndex(const uint8_t uCGrassMngOrder, int* pnInputGrass, uint8_t* GrassIndex, int& nGrassTotNum)
{
    nGrassTotNum=0;
    if(uCGrassMngOrder & 0x01)  { pnInputGrass[nGrassTotNum] = 0 , GrassIndex[nGrassTotNum] = 0x01; nGrassTotNum++; }
    if(uCGrassMngOrder & 0x02)  { pnInputGrass[nGrassTotNum] = 1 , GrassIndex[nGrassTotNum] = 0x02; nGrassTotNum++; }
    if(uCGrassMngOrder & 0x04)  { pnInputGrass[nGrassTotNum] = 2 , GrassIndex[nGrassTotNum] = 0x04; nGrassTotNum++; }
    if(uCGrassMngOrder & 0x08)  { pnInputGrass[nGrassTotNum] = 3 , GrassIndex[nGrassTotNum] = 0x08; nGrassTotNum++; }
    if(uCGrassMngOrder & 0x10)  { pnInputGrass[nGrassTotNum] = 4 , GrassIndex[nGrassTotNum] = 0x10; nGrassTotNum++; }
    if(uCGrassMngOrder & 0x20)  { pnInputGrass[nGrassTotNum] = 5 , GrassIndex[nGrassTotNum] = 0x20; nGrassTotNum++; }
    if(uCGrassMngOrder & 0x40)  { pnInputGrass[nGrassTotNum] = 6 , GrassIndex[nGrassTotNum] = 0x40; nGrassTotNum++; }
    if(uCGrassMngOrder & 0x80)  { pnInputGrass[nGrassTotNum] = 7 , GrassIndex[nGrassTotNum] = 0x80; nGrassTotNum++; }
}

void CGrassMng::ChkThisZoneUseGrass(int nGrassUseOrder)
{
    if(m_usDrawIndex==0) return;
}

bool CGrassMng::ChangeZone()
{
    Release();

    if (!ACT_WORLD->GetTerrainRef()) return false;
    m_iFileMaxNum = ACT_WORLD->GetTerrainRef()->m_iNumGrass;

    if(m_iFileMaxNum==0) 
    {
        m_usDrawIndex=0;
        return false;
    }

    for(int i=0;i<m_iFileMaxNum;i++)
    {
#ifdef _DEBUG
        if (ACT_WORLD->GetTerrainRef())
            continue;
        strcpy(m_strFileName[i], ACT_WORLD->GetTerrainRef()->m_pGrassTextureName[i]);
#endif
        m_txTexture[i] = CGameBase::s_MngTex.Get(ACT_WORLD->GetTerrainRef()->m_pGrassTextureName[i]);
    }

    for(int i=0;i<8;i++)
    {
#ifdef _DEBUG
        m_strFileName[i][0] = '\0';
#endif
        m_txTexture[i] = nullptr;
    }

    __Vector3 vCamPos = CGameBase::s_CameraData.vEye;
    this->ChkTileRange(vCamPos.x,vCamPos.z);

    m_bChkZoneChange=true;

    return true;
}

inline bool CGrassMng::IsInRect(float fPoX, float fPoY, float* fRange)
{
    return (fPoX>fRange[GRASS_LEFT] && fPoX<fRange[GRASS_RIGHT] 
         && fPoY>fRange[GRASS_TOP] && fPoY<fRange[GRASS_BOTTOM]);
}

void CGrassMng::ChkTileRange(float fCamX, float fCamZ)
{
    if(IsInRect(fCamX,fCamZ,m_fChkRange)==true) return;

    float fCompRange[4];
    fCompRange[GRASS_LEFT]   = (fCamX/TILE_SIZE)*TILE_SIZE;
    fCompRange[GRASS_RIGHT]  = fCompRange[GRASS_LEFT]+TILE_SIZE;
    fCompRange[GRASS_TOP]    = (fCamZ/TILE_SIZE)*TILE_SIZE;    
    fCompRange[GRASS_BOTTOM] = fCompRange[GRASS_TOP]+TILE_SIZE;

    float fLargeRange[4];
    fLargeRange[GRASS_LEFT]      = fCompRange[GRASS_LEFT] - 5*TILE_SIZE;
    fLargeRange[GRASS_RIGHT]  = fCompRange[GRASS_RIGHT] + 5*TILE_SIZE;
    fLargeRange[GRASS_TOP]    = fCompRange[GRASS_TOP] - 5*TILE_SIZE;
    fLargeRange[GRASS_BOTTOM] = fCompRange[GRASS_BOTTOM] + 5*TILE_SIZE;

    uint16_t FineTile[GRASS_TILENUM*2];
    int iFineTile=0;
    FineNewTile(FineTile,iFineTile,fCompRange,fLargeRange);

    int iTileCount=0;
    __Vector3 vCenter;
    CGrassBoard* pBoard;
    uint16_t usGrassInfo;
    for(int x=0; x<GRASS_TILENUM; ++x)
    {
        for(int z=0; z<GRASS_TILENUM; ++z)
        {
            pBoard = &m_pGrasses[x][z];

            vCenter = pBoard->GetPo();

            if(IsInRect( vCenter.x,vCenter.z,fLargeRange )==false)
            {
                if (!ACT_WORLD->GetTerrainRef())
                    continue;
                usGrassInfo = ACT_WORLD->GetTerrainRef()->GetGrassAttr(
                    (FineTile[iTileCount+0]) / (int)TILE_SIZE,
                    (FineTile[iTileCount+1]) / (int)TILE_SIZE);

                vCenter.Set(FineTile[iTileCount],0.0f,FineTile[iTileCount+1]);
                vCenter.y = ACT_WORLD->GetTerrainRef()->GetHeight(vCenter.x,vCenter.z);

                pBoard->SetInfo(vCenter,usGrassInfo);

                iTileCount+=2;
            }
        }
    }

    memcpy(m_fChkRange,fCompRange,sizeof(float)*4);
}

void CGrassMng::FineNewTile(uint16_t* Tile, int& iCount, float* fCompRange, float* fLargeRange)
{
    float sx=-1,sy=-1;
    if(fCompRange[GRASS_LEFT] != m_fChkRange[GRASS_LEFT])
    {
        sy = fLargeRange[GRASS_TOP];

        if(fCompRange[GRASS_LEFT] > m_fChkRange[GRASS_LEFT]) sx = fLargeRange[GRASS_RIGHT] - TILE_SIZE;
        else                                                 sx = fLargeRange[GRASS_LEFT];

        for(int i=0;i<GRASS_TILENUM;++i)
        {
            Tile[iCount] = (uint16_t)sx , Tile[iCount+1] = (uint16_t)(sy+=TILE_SIZE);    iCount+=2;
        }
    }

    if(fCompRange[GRASS_TOP] != m_fChkRange[GRASS_TOP])
    {
        if(fCompRange[GRASS_TOP] > m_fChkRange[GRASS_TOP]) sy = fLargeRange[GRASS_TOP];
        else                                               sy = fLargeRange[GRASS_BOTTOM] - TILE_SIZE;

        int si,ei;
        if(sx == -1)                           si = 0 , ei = GRASS_TILENUM   ; 
        else if(sx == fLargeRange[GRASS_LEFT]) si = 1 , ei = GRASS_TILENUM   ;
        else                                   si = 0 , ei = GRASS_TILENUM-1 ;

        sx = fLargeRange[GRASS_LEFT] + TILE_SIZE*si;
        
        for(int i=si;i<ei;++i)
        {
            Tile[iCount] = (uint16_t)(sx+=TILE_SIZE) , Tile[iCount+1] = (uint16_t)sy;    iCount+=2;
        }
    }
}
