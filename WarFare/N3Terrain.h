#pragma once

#include "N3BaseFileAccess.h"
#include "N3Texture.h"
#include "N3TerrainDef.h"
#include <string>

class CN3TerrainPatch;
class CN3TerrainQuadTree;
class CN3River;
class CN3Pond;

class CN3Terrain : public CN3BaseFileAccess
{
public:
    __Material           m_Material;
    D3DSHADEMODE        m_ShadeMode;
    D3DFILLMODE         m_FillMode;
    int                 m_iLodLevel;
            
    CN3TerrainPatch**   m_ppPatch;
    POINT               m_pat_LBPos;
    POINT               m_pat_PrevLBPos;
    RECT                m_pat_BoundRect;
    int                 m_iNumPatch;
    int                 m_pat_Center2Side;
    
    CN3TerrainQuadTree* m_pQuadTree;
    
    MAPDATA*            m_pMapData;
    int                 m_ti_MapSize;
    int                 m_pat_MapSize;
    __Vector3*          m_pNormal;

    POINT               m_pat_CenterPos;
    stlMap_N3Tex        m_LightMapPatch[3][3];
    
    float**             m_ppPatchRadius;
    float**             m_ppPatchMiddleY;

    POINT               m_ti_CenterPos;
    POINT               m_ti_PrevCenterPos;
    
    uint32_t            m_NumTileTex;
    CN3Texture*         m_pTileTex;

    CN3Texture**        m_ppColorMapTex;
    int                 m_iNumColorMap;

    CN3Texture*         m_pBaseTex;

    float               m_fTileDirU[8][4];
    float               m_fTileDirV[8][4];

    char                m_pGrassTextureName[MAX_GRASS][MAX_PATH];
    char                m_pGrassFileName[MAX_PATH];
    uint8_t*            m_pGrassAttr;
    uint8_t*            m_pGrassNum;
    int                 m_iNumGrass;

    CN3River*           m_pRiver;
    CN3Pond*            m_pPond;

    bool                m_bAvailableTile;

    int                 m_iDistanceTable[DISTANCE_TABLE_SIZE][DISTANCE_TABLE_SIZE];

protected:
    void    SetNormals();
    void    SetLightMap(int dir);
    void    ReplaceLightMapPatch(int x, int z, stlMap_N3Tex& LightMapPatch);
    void    SetLightMapPatch(int x, int z, HANDLE hFile, int* pAddr);
    void    TestAvailableTile();
    void    MakeDistanceTable();
    void    LoadGrassInfo();
    void    LoadTileInfo(HANDLE hFile);
    
    void    BuildQuadTree();
    void    UpdateQuadTree(const __Vector3& vCameraPos);
    void    RenderTerrain();
    void    RenderGrass();
    void    CheckRenderablePatch();
    CN3Texture* GetTileTex(int x, int z);
    bool    GetTileTexInfo(float x, float z, TERRAINTILETEXINFO& TexInfo1, TERRAINTILETEXINFO& TexInfo2);
    bool    CalcCollisionTerrainByOTPlayer(const __Vector3& vPos, __Vector3& vCol);
    void    CalcCollisionTerrainByOTPlayer(__Vector3 vOrig, __Vector3 vAt, __Vector3& Vec);
    BOOL    Pick(int x, int y, __Vector3& vPick);
    
    bool    CheckMovePatch();
    void    DispositionPatch();
    bool    CheckBound();
    int     Real2Tile(float f) { return (int)(f / TILE_SIZE); }
    int     Tile2Patch(int ti) { return ti / PATCH_TILE_SIZE; }
    int     Real2Patch(float f) { return (int)(f / (TILE_SIZE * PATCH_TILE_SIZE)); }
    POINT   Real2TilePt(float fx, float fz) { return POINT{Real2Tile(fx), Real2Tile(fz)}; }
    POINT   Tile2PatchPt(int ti_x, int ti_z) { return POINT{Tile2Patch(ti_x), Tile2Patch(ti_z)}; }
    POINT   Real2PatchPt(float fx, float fz) { return POINT{Real2Patch(fx), Real2Patch(fz)}; }

public:
    bool    Load(HANDLE hFile);
    bool    Save(HANDLE hFile);
    void    Release();
    void    Init(int ti_MapSize);
    void    Tick();
    void    Render();
    
    int     GetMapSize() const { return m_ti_MapSize; }
    float   GetHeight(float x, float z);
    void    GetNormal(float x, float z, __Vector3& vNormal);
    
    bool    LoadColorMap(const std::string& szFN);
    bool    CheckCollisionCamera(__Vector3& vEyeResult, const __Vector3& vAt, float fNP);
    BOOL    PickWide(int x, int y, __Vector3& vPick);
    bool    CheckCollision(__Vector3& vPos, __Vector3& vDir, float fVelocity, __Vector3* vCol);
    float   GetWidthByMeter() { return TILE_SIZE; }
    bool    IsInTerrain(float x, float z);
    bool    CheckIncline(const __Vector3& vPos, const __Vector3& vDir, float fIncline);
    
    uint16_t GetGrassAttr(int x, int z);
    
    bool SetLODLevel(int level);
    void SetBlunt();
    
    MAPDATA* GetMapData(int x, int z) 
    {
        if (!m_pMapData || x < 0 || z < 0 || x >= m_ti_MapSize || z >= m_ti_MapSize) return nullptr;
        return &m_pMapData[z * m_ti_MapSize + x];
    }
    
    float GetMapDataHeight(int x, int z)
    {
        MAPDATA* pMD = GetMapData(x, z);
        return pMD ? pMD->fHeight : 0.0f;
    }
    
    CN3Texture* GetLightMap(int x, int z)
    {
        int patchX = x / PATCH_TILE_SIZE;
        int patchZ = z / PATCH_TILE_SIZE;
        if (patchX < 0 || patchX >= 3 || patchZ < 0 || patchZ >= 3) return nullptr;
        auto it = m_LightMapPatch[patchZ][patchX].begin();
        if (it != m_LightMapPatch[patchZ][patchX].end()) return it->second;
        return nullptr;
    }
    
    CN3Terrain();
    virtual ~CN3Terrain();
};
