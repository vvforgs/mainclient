#include "StdAfx.h"
#include "N3Terrain.h"
#include "N3TerrainPatch.h"
#include "N3River.h"
#include "N3Pond.h"
#include "N3TerrainQuadTree.h"

CN3Terrain::CN3Terrain()
{
    m_pQuadTree = nullptr;
    m_ppPatch = nullptr;
    m_pMapData = nullptr;
    m_pNormal = nullptr;
    m_ppPatchRadius = nullptr;
    m_ppPatchMiddleY = nullptr;
    m_pTileTex = nullptr;
    m_ppColorMapTex = nullptr;
    m_pGrassAttr = nullptr;
    m_pGrassNum = nullptr;
    m_pRiver = nullptr;
    m_pPond = nullptr;
    
    m_iLodLevel = 0;
    m_iNumPatch = 0;
    m_pat_Center2Side = 0;
    m_ti_MapSize = 0;
    m_pat_MapSize = 0;
    m_NumTileTex = 0;
    m_iNumColorMap = 0;
    m_iNumGrass = 0;
    
    m_bAvailableTile = true;
    
    m_ShadeMode = D3DSHADE_GOURAUD;
    m_FillMode = D3DFILL_SOLID;
    
    ZeroMemory(&m_Material, sizeof(m_Material));
    m_Material.Ambient.r = m_Material.Ambient.g = m_Material.Ambient.b = 0.8f;
    m_Material.Diffuse.r = m_Material.Diffuse.g = m_Material.Diffuse.b = 1.0f;
}

CN3Terrain::~CN3Terrain()
{
    Release();
}

void CN3Terrain::Release()
{
    if (m_pQuadTree)
    {
        delete m_pQuadTree;
        m_pQuadTree = nullptr;
    }
    
    CN3BaseFileAccess::Release();
}

void CN3Terrain::Init(int ti_MapSize)
{
    Release();
    
    m_ti_MapSize = ti_MapSize;
    m_pat_MapSize = (m_ti_MapSize - 1) / PATCH_TILE_SIZE;
    
    m_pMapData = new MAPDATA[m_ti_MapSize * m_ti_MapSize];
    m_pNormal = new __Vector3[m_ti_MapSize * m_ti_MapSize];
    
    m_pQuadTree = new CN3TerrainQuadTree;
    m_pQuadTree->Create(this, 5);
}

void CN3Terrain::BuildQuadTree()
{
    if (!m_pQuadTree) return;
    
    m_pQuadTree->Create(this, 5);
}

void CN3Terrain::UpdateQuadTree(const __Vector3& vCameraPos)
{
    if (!m_pQuadTree) return;
    
    m_pQuadTree->Update(vCameraPos);
}

void CN3Terrain::Tick()
{
    if (!m_bAvailableTile) return;
    
    __Vector3 vCameraPos = s_CameraData.vEye;
    
    UpdateQuadTree(vCameraPos);
}

void CN3Terrain::Render()
{
    if (!m_bAvailableTile) return;
    
    s_lpD3DDev->SetRenderState(D3DRS_FILLMODE, m_FillMode);
    s_lpD3DDev->SetRenderState(D3DRS_SHADEMODE, m_ShadeMode);
    s_lpD3DDev->SetMaterial(&m_Material);
    
    RenderTerrain();
    
    RenderGrass();
    
    if (m_pRiver) m_pRiver->Render();
    if (m_pPond) m_pPond->Render();
}

void CN3Terrain::RenderTerrain()
{
    if (!m_pQuadTree) return;
    
    m_pQuadTree->Render();
}

void CN3Terrain::RenderGrass()
{
    if (!m_pGrassAttr || !m_pGrassNum) return;
}

float CN3Terrain::GetHeight(float x, float z)
{
    if (!m_pMapData) return 0.0f;
    
    int tx = (int)(x / TILE_SIZE);
    int tz = (int)(z / TILE_SIZE);
    
    if (tx < 0 || tx >= m_ti_MapSize - 1 || tz < 0 || tz >= m_ti_MapSize - 1)
        return 0.0f;
    
    float h1 = m_pMapData[tx + tz * m_ti_MapSize].fHeight;
    float h2 = m_pMapData[(tx + 1) + tz * m_ti_MapSize].fHeight;
    float h3 = m_pMapData[tx + (tz + 1) * m_ti_MapSize].fHeight;
    float h4 = m_pMapData[(tx + 1) + (tz + 1) * m_ti_MapSize].fHeight;
    
    float fx = (x - (tx * TILE_SIZE)) / TILE_SIZE;
    float fz = (z - (tz * TILE_SIZE)) / TILE_SIZE;
    
    float h12 = h1 * (1 - fx) + h2 * fx;
    float h34 = h3 * (1 - fx) + h4 * fx;
    
    return h12 * (1 - fz) + h34 * fz;
}

void CN3Terrain::GetNormal(float x, float z, __Vector3& vNormal)
{
    if (!m_pNormal) return;
    
    int tx = (int)(x / TILE_SIZE);
    int tz = (int)(z / TILE_SIZE);
    
    if (tx < 0 || tx >= m_ti_MapSize - 1 || tz < 0 || tz >= m_ti_MapSize - 1)
    {
        vNormal.Set(0, 1, 0);
        return;
    }
    
    __Vector3& n1 = m_pNormal[tx + tz * m_ti_MapSize];
    __Vector3& n2 = m_pNormal[(tx + 1) + tz * m_ti_MapSize];
    __Vector3& n3 = m_pNormal[tx + (tz + 1) * m_ti_MapSize];
    __Vector3& n4 = m_pNormal[(tx + 1) + (tz + 1) * m_ti_MapSize];
    
    float fx = (x - (tx * TILE_SIZE)) / TILE_SIZE;
    float fz = (z - (tz * TILE_SIZE)) / TILE_SIZE;
    
    __Vector3 n12 = n1 * (1 - fx) + n2 * fx;
    __Vector3 n34 = n3 * (1 - fx) + n4 * fx;
    
    vNormal = n12 * (1 - fz) + n34 * fz;
    vNormal.Normalize();
}
