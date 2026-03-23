#include "StdAfxBase.h"
#include <stdio.h>
#include "..\WarFare\N3Terrain.h"
#include "..\WarFare\N3TerrainPatch.h"
#include "..\WarFare\PlayerMySelf.h"
#include "..\WarFare\GameBase.h"
#include "..\WarFare\GameProcedure.h"
#include "..\WarFare\UILoading.h"

#include "N3River.h"
#include "N3Pond.h"

const float COLLISION_BOX = 100.0f;

CN3Terrain::CN3Terrain()
{
	m_Material.Init();
	m_ShadeMode = D3DSHADE_GOURAUD;
	m_FillMode = D3DFILL_SOLID;
	m_iLodLevel = MIN_LOD_LEVEL;

	m_ppPatch = NULL;

	m_pat_CenterPos.x = m_pat_CenterPos.y = 0;
	m_pat_LBPos.x = m_pat_LBPos.y = 0;
	m_pat_PrevLBPos.x = m_pat_PrevLBPos.y = 0;

	SetRectEmpty(&m_pat_BoundRect);
	m_iNumPatch = 0;
	
	m_pMapData = NULL;
	m_ti_MapSize = 0;
	m_pat_MapSize = 0;

	m_ti_CenterPos.x = m_ti_CenterPos.y = 0;
	m_ti_PrevCenterPos = m_ti_CenterPos;

	m_ppPatchRadius = NULL;
	m_ppPatchMiddleY = NULL;
	
	ZeroMemory(m_pGrassFileName, MAX_PATH);

	for(int i=0;i<MAX_GRASS;i++) ZeroMemory(m_pGrassTextureName[i], MAX_PATH);
	m_iNumGrass = 0;

	m_NumTileTex = 0;
	m_pTileTex = NULL;
	m_ppColorMapTex = NULL;
	m_iNumColorMap = 0;	

	float TileDirU[8][4] = {
		{ 0.0f,	1.0f, 0.0f,	1.0f},
		{ 0.0f,	0.0f, 1.0f, 1.0f},
		{ 1.0f,	0.0f, 1.0f, 0.0f},
		{ 1.0f, 1.0f, 0.0f,	0.0f},

		{ 1.0f,	0.0f, 1.0f,	0.0f},
		{ 0.0f,	0.0f, 1.0f, 1.0f},
		{ 0.0f,	1.0f, 0.0f, 1.0f},
		{ 1.0f, 1.0f, 0.0f,	0.0f}
	};
	memcpy(m_fTileDirU, TileDirU, sizeof(float)*8*4);

	float TileDirV[8][4] = {
		{ 0.0f, 0.0f, 1.0f, 1.0f},
		{ 1.0f, 0.0f, 1.0f, 0.0f},
		{ 1.0f, 1.0f, 0.0f, 0.0f},
		{ 0.0f, 1.0f, 0.0f, 1.0f},

		{ 0.0f, 0.0f, 1.0f, 1.0f},
		{ 0.0f, 1.0f, 0.0f, 1.0f},
		{ 1.0f, 1.0f, 0.0f, 0.0f},
		{ 1.0f, 0.0f, 1.0f, 0.0f}
	};
	memcpy(m_fTileDirV, TileDirV, sizeof(float)*8*4);

	MakeDistanceTable();

	m_pGrassAttr = NULL;
	m_pGrassNum = NULL;
	
	m_pRiver = NULL;
	m_pPond = NULL;
	m_pNormal = NULL;

	m_bAvailableTile = true;

	for(int i=0;i<3;i++)
		for(int j=0;j<3;j++) m_LightMapPatch[i][j].clear();
}

CN3Terrain::~CN3Terrain()
{
	Release();
}

void CN3Terrain::MakeDistanceTable()
{
	int x,z;
	double dist;
	for(x=0;x<DISTANCE_TABLE_SIZE;x++)
	{
		for(z=0;z<DISTANCE_TABLE_SIZE;z++)
		{
			dist = sqrt( (double)((x*x) + (z*z)) ) + 0.6;
			m_iDistanceTable[x][z] = (int)dist;
		}
	}
}

void CN3Terrain::Release()
{	
	int x;

	if(m_pGrassAttr)
	{
		GlobalFree(m_pGrassAttr);
		m_pGrassAttr = NULL;
	}

	if(m_pGrassNum)
	{
		GlobalFree(m_pGrassNum);
		m_pGrassNum = NULL;
	}

	if(m_pRiver)
	{
		m_pRiver->Release();
		delete m_pRiver;
		m_pRiver = NULL;
	}

	if(m_pPond)
	{
		delete m_pPond;
		m_pPond = NULL;
	}

	if(m_pTileTex)
	{
		delete[] m_pTileTex;
		m_pTileTex = NULL;
	}
	
	if(m_ppColorMapTex)
	{
		for(x=0;x<m_iNumColorMap;x++)
		{
			delete[] m_ppColorMapTex[x];
			m_ppColorMapTex[x] = NULL;
		}
		delete[] m_ppColorMapTex;
		m_ppColorMapTex = NULL;
	}

	if(m_ppPatch)
	{
		for(x=0;x<m_iNumPatch;x++)
		{
			delete[] m_ppPatch[x];
			m_ppPatch[x] = NULL;
		}
		delete[] m_ppPatch;
		m_ppPatch = NULL;
	}

	if(m_pMapData)
	{
		GlobalFree(m_pMapData);
		m_pMapData = NULL;
	}

	if(m_pNormal)
	{
		GlobalFree(m_pNormal);
		m_pNormal = NULL;
	}

	if(m_ppPatchRadius)
	{
		for(x=0;x<m_pat_MapSize;x++)
		{
			delete[] m_ppPatchRadius[x];
			m_ppPatchRadius[x] = NULL;
		}
		delete[] m_ppPatchRadius;
		m_ppPatchRadius = NULL;
	}

	if(m_ppPatchMiddleY)
	{
		for(x=0;x<m_pat_MapSize;x++)
		{
			delete[] m_ppPatchMiddleY[x];
			m_ppPatchMiddleY[x] = NULL;
		}
		delete[] m_ppPatchMiddleY;
		m_ppPatchMiddleY = NULL;
	}

	int z;
	for(x=0;x<3;x++)
	{
		for(z=0;z<3;z++)
		{
			stlMap_N3TexIt itBegin = m_LightMapPatch[x][z].begin();
			stlMap_N3TexIt itEnd = m_LightMapPatch[x][z].end();
			stlMap_N3TexIt it;

			for(it=itBegin; it!=itEnd; it++)
			{
				CN3Texture* pTex = (*it).second;
				if(pTex) delete pTex;
			}
			m_LightMapPatch[x][z].clear();
		}
	}

	CN3BaseFileAccess::Release();
}

void CN3Terrain::Init(int ti_MapSize)
{
	Release();

	m_Material.Init();
	m_ShadeMode = D3DSHADE_GOURAUD;
	m_FillMode = D3DFILL_SOLID;

	m_pat_CenterPos.x = m_pat_CenterPos.y = -100;
	m_pat_LBPos.x = m_pat_LBPos.y = -100;
	m_pat_PrevLBPos.x = m_pat_PrevLBPos.y = -100;

	SetRectEmpty(&m_pat_BoundRect);
	m_pat_Center2Side = 33;
	
	m_iNumPatch = (m_pat_Center2Side<<1) + 1;
	
	int x;
	m_ppPatch = new CN3TerrainPatch* [m_iNumPatch];
	for(x=0;x<m_iNumPatch;x++)
	{
		m_ppPatch[x] = new CN3TerrainPatch [m_iNumPatch];		
	}
	int z;
	for(x=0;x<m_iNumPatch;x++)
	{
		for(z=0;z<m_iNumPatch;z++)
		{
			m_ppPatch[x][z].Init(this);
		}
	}

	m_pBaseTex.LoadFromFile("Misc\\Terrain_Base.bmp");

	m_iLodLevel = MIN_LOD_LEVEL;
	
	m_pMapData = NULL;
	m_pNormal = NULL;
	m_ti_MapSize = ti_MapSize;
	m_pat_MapSize = 0;

	m_ti_CenterPos.x = m_ti_CenterPos.y = -100;
	m_ti_PrevCenterPos = m_ti_CenterPos;
	
	ZeroMemory(m_pGrassFileName, MAX_PATH);
	for(int i=0;i<MAX_GRASS;i++) ZeroMemory(m_pGrassTextureName[i], MAX_PATH);
	m_iNumGrass = 0;

	m_NumTileTex = 0;
	m_pTileTex = NULL;
	m_ppColorMapTex = NULL;
	m_iNumColorMap = 0;

	m_pGrassAttr = NULL;
	m_pGrassNum = NULL;

	m_pRiver = new CN3River();
	m_pPond = new CN3Pond();
}

void CN3Terrain::TestAvailableTile()
{
	m_bAvailableTile = true;	
}

bool CN3Terrain::Load(HANDLE hFile)
{
	DWORD dwRWC;
	std::string szFNBackup = m_szFileName;

	Init(0);

	if(m_iFileFormatVersion >= N3FORMAT_VER_1264) {
		int iIdk0;
		ReadFile(hFile, &iIdk0, sizeof(int), &dwRWC, NULL);

		int iNL;
		ReadFile(hFile, &iNL, sizeof(int), &dwRWC, NULL);
		if(iNL > 0) {
			std::vector<char> buffer(iNL+1, NULL);
			ReadFile(hFile, &buffer[0], iNL, &dwRWC, NULL);
			m_szName = &buffer[0];
		}
	}

	m_szFileName = szFNBackup;

	CUILoading* pUILoading = NULL;
#ifdef _N3GAME
	pUILoading = CGameProcedure::s_pUILoading;
#endif
	if(pUILoading) pUILoading->Render("Allocating Terrain...", 0);

	ReadFile(hFile, &(m_ti_MapSize), sizeof(int), &dwRWC, NULL);
	m_pat_MapSize = (m_ti_MapSize-1) / PATCH_TILE_SIZE;

	int x, z;

	m_pMapData = (LPMAPDATA)GlobalAlloc(GMEM_FIXED, sizeof(MAPDATA)*m_ti_MapSize*m_ti_MapSize);
#ifdef _N3GAME
	if(m_pMapData==NULL) CLogWriter::Write("Terrain Error : MapData Memory Allocation Failed..-.-");
#endif
	__ASSERT(m_pMapData, "MapData Memory Allocation Failed..-.-");
	ReadFile(hFile, m_pMapData, sizeof(MAPDATA)*m_ti_MapSize*m_ti_MapSize, &dwRWC, NULL);

	m_pNormal = (__Vector3*)GlobalAlloc(GMEM_FIXED, sizeof(__Vector3)*m_ti_MapSize*m_ti_MapSize);
#ifdef _N3GAME
	if(m_pNormal==NULL) CLogWriter::Write("Terrain Error : Normal Vector Memory Allocation Failed..-.-");
#endif
	__ASSERT(m_pNormal, "Normal Vector Memory Allocation Failed..-.-");
	SetNormals();

	if(pUILoading) pUILoading->Render("", 100);

	m_ppPatchRadius = new float* [m_pat_MapSize];
	m_ppPatchMiddleY = new float* [m_pat_MapSize];
	for(x=0;x<m_pat_MapSize;x++)
	{
		m_ppPatchMiddleY[x] = new float [m_pat_MapSize];
		m_ppPatchRadius[x] = new float [m_pat_MapSize];
	}

	if(pUILoading) pUILoading->Render("Loading Terrain Patch Data...", 0);

	char szLoadingBuff[128];
	for(x=0; x<m_pat_MapSize; x++)
	{
		for(z=0; z<m_pat_MapSize; z++)
		{
			ReadFile(hFile, &(m_ppPatchMiddleY[x][z]), sizeof(float), &dwRWC, NULL);
			ReadFile(hFile, &(m_ppPatchRadius[x][z]), sizeof(float), &dwRWC, NULL);
		}

		int iLoading = (x+1) * 100 / m_pat_MapSize;
		sprintf(szLoadingBuff, "Loading Terrain Patch Data... %d %%", iLoading);

		if(pUILoading) pUILoading->Render(szLoadingBuff, iLoading);
	}

	m_pGrassAttr = (uint8_t*)GlobalAlloc(GMEM_FIXED, sizeof(uint8_t)*m_ti_MapSize*m_ti_MapSize);
#ifdef _N3GAME
	if(m_pGrassAttr==NULL) CLogWriter::Write("Terrain Error : GrassAttr Data Memory Allocation Failed..-.-");
#endif
	__ASSERT(m_pGrassAttr, "GrassAttr Data Memory Allocation Failed..-.-");
	ReadFile(hFile, m_pGrassAttr, sizeof(uint8_t)*m_ti_MapSize*m_ti_MapSize, &dwRWC, NULL);

	m_pGrassNum = (uint8_t*)GlobalAlloc(GMEM_FIXED, sizeof(uint8_t)*m_ti_MapSize*m_ti_MapSize);
#ifdef _N3GAME
	if(m_pGrassNum==NULL) CLogWriter::Write("Terrain Error : GrassNum Data Memory Allocation Failed..-.-");
#endif
	__ASSERT(m_pGrassNum, "GrassNum Data Memory Allocation Failed..-.-");
	memset(m_pGrassNum, 5, sizeof(uint8_t)*m_ti_MapSize*m_ti_MapSize);
	
	ReadFile(hFile, m_pGrassFileName, MAX_PATH, &dwRWC, NULL);
	LoadGrassInfo();

	LoadTileInfo(hFile);

	if(pUILoading) pUILoading->Render("Loading Lightmap Data...", 0);
	
	int NumLightMap = 0;
	ReadFile(hFile, &NumLightMap, sizeof(int), &dwRWC, NULL);
	
	int16_t sx,sz;
	CN3Texture* pTmpTex = new CN3Texture;
	for(int i=0;i<NumLightMap;i++)
	{
		ReadFile(hFile, &sx, sizeof(int16_t), &dwRWC, NULL);
		ReadFile(hFile, &sz, sizeof(int16_t), &dwRWC, NULL);
		pTmpTex->Load(hFile);

		int iLoading = (i+1) * 100 / NumLightMap;
		sprintf(szLoadingBuff, "Loading Lightmap Data... %d %%", iLoading);
		if (pUILoading) pUILoading->Render(szLoadingBuff, iLoading);
	}
	delete pTmpTex;

	if(pUILoading) pUILoading->Render("Loading River Data...", 0);
	m_pRiver->Load(hFile);
	m_pPond->Load(hFile); 

	if(pUILoading) pUILoading->Render("", 100);
	return true;
}

void CN3Terrain::SetNormals()
{
	return;
}

uint16_t CN3Terrain::GetGrassAttr(int x, int z)
{
	uint16_t Attr;
	if(x<0 || x>=m_ti_MapSize || z<0 || z>=m_ti_MapSize) return 0;
	if(m_pGrassAttr && m_pGrassNum)
	{
		Attr = (((uint16_t)m_pGrassAttr[x*m_ti_MapSize + z])<<8) + m_pGrassNum[x*m_ti_MapSize + z];
		return Attr;
	}
	return 0;
}

void CN3Terrain::LoadGrassInfo()
{
	CUILoading* pUILoading = NULL;
#ifdef _N3GAME
	pUILoading = CGameProcedure::s_pUILoading;
#endif
	if(pUILoading) pUILoading->Render("Loading Terrain Grass Data...", 0);

	m_iNumGrass = 0;
	if(strcmp(m_pGrassFileName,"")==0)
	{
		ZeroMemory(m_pGrassAttr, sizeof(uint8_t)*m_ti_MapSize*m_ti_MapSize);
		return;
	}

	char szDrive[_MAX_DRIVE];
	char szDir[_MAX_DIR];
	char szGrassDir[_MAX_DIR];
	char szModuleFilePath[_MAX_PATH];
	GetModuleFileNameA(NULL, szModuleFilePath, _MAX_PATH);	
	_splitpath(szModuleFilePath, szDrive, szDir, NULL, NULL);
	char szDir2[MAX_PATH];
	sprintf(szDir2,"misc\\grass");
	sprintf(szGrassDir, "%s%s", "", szDir2);

	char szFullPath[MAX_PATH];
	sprintf(szFullPath, ".\\%s\\%s.%s", szGrassDir, "elmorad_start", "grs");

	DWORD dwRWC;
	HANDLE hFile = CreateFileA(szFullPath, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	
	char Buff[80];
	if(!ReadFile(hFile, Buff, 80, &dwRWC, NULL)) { CloseHandle(hFile); return; }
	if(strcmp(Buff, "GrassInfoFile")!=0) { CloseHandle(hFile); return; }

	if(!ReadFile(hFile, &m_iNumGrass, sizeof(int), &dwRWC, NULL)) { CloseHandle(hFile); return; }

	int id;
	char FileName[MAX_PATH];
	char szLoadingBuff[128];
	for(int i=0;i<m_iNumGrass;i++)
	{
		if(!ReadFile(hFile, &id, sizeof(int), &dwRWC, NULL)) { CloseHandle(hFile); return; }
		if(!ReadFile(hFile, FileName, MAX_PATH, &dwRWC, NULL)) { CloseHandle(hFile); return; }

		char szDxtFullPath[_MAX_PATH];
		sprintf(szDxtFullPath, ".\\%s\\%s", szGrassDir, FileName);

		strcpy(m_pGrassTextureName[(int)log2((double)id)], szDxtFullPath);

		int iLoading = (i+1) * 100 / m_iNumGrass;
		sprintf(szLoadingBuff, "Loading Terrain Grass Data... %d %%", iLoading);
		if(pUILoading) pUILoading->Render(szLoadingBuff, iLoading);
	}
	CloseHandle(hFile);
}

void CN3Terrain::LoadTileInfo(HANDLE hFile)
{
	CUILoading* pUILoading = NULL;
#ifdef _N3GAME
	pUILoading = CGameProcedure::s_pUILoading;
#endif
	if(pUILoading) pUILoading->Render("Loading Terrain Tile Data...", 0);

	DWORD dwRWC;
	ReadFile(hFile, &m_NumTileTex, sizeof(uint32_t), &dwRWC, NULL);
	if(m_NumTileTex==0) return;

	m_pTileTex = new CN3Texture [m_NumTileTex];

	int NumTileTexSrc;
	ReadFile(hFile, &NumTileTexSrc, sizeof(int), &dwRWC, NULL);
	if(NumTileTexSrc==0) return;

	char** SrcName = new char* [NumTileTexSrc];
	for(int i=0;i<NumTileTexSrc;i++)
	{
		SrcName[i] = new char [MAX_PATH];
		ReadFile(hFile, SrcName[i], MAX_PATH, &dwRWC, NULL);
	}

	int16_t SrcIdx, TileIdx;
	HANDLE hTTGFile;
	char szLoadingBuff[128];
	for(uint32_t i=0;i<m_NumTileTex;i++)
	{
		ReadFile(hFile, &SrcIdx, sizeof(int16_t), &dwRWC, NULL);
		ReadFile(hFile, &TileIdx, sizeof(int16_t), &dwRWC, NULL);

		hTTGFile = CreateFileA(SrcName[SrcIdx], GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

		for(int j=0;j<TileIdx;j++)
		{
			m_pTileTex[i].SkipFileHandle(hTTGFile);
		}
		m_pTileTex[i].Load(hTTGFile);

		int iLoading = (i+1) * 100 / m_NumTileTex;
		sprintf(szLoadingBuff, "Loading Terrain Tile Data... %d %%", iLoading);
		if(pUILoading) pUILoading->Render(szLoadingBuff, iLoading);

		CloseHandle(hTTGFile);
	}

	for(int i=0;i<NumTileTexSrc;i++)
	{
		delete[] SrcName[i];
		SrcName[i] = NULL;
	}

	delete[] SrcName;
}

bool CN3Terrain::SetLODLevel(int level)
{
	if(level == m_iLodLevel) return false;
	m_iLodLevel = level;

	if(m_iLodLevel<2) m_iLodLevel = 2; 

	int x,z;
	int dist;
	for(x=0;x<m_iNumPatch;x++)
	{
		for(z=0;z<m_iNumPatch;z++)
		{
			dist = m_iDistanceTable[T_Abs(m_pat_Center2Side-x)][T_Abs(m_pat_Center2Side-z)];
			if(dist <= m_iLodLevel) m_ppPatch[x][z].SetLevel(1);
			else if(dist <= m_iLodLevel+3) m_ppPatch[x][z].SetLevel(2);
			else m_ppPatch[x][z].SetLevel(3);
		}
	}

	SetBlunt();

	return true;
}

void CN3Terrain::SetBlunt()
{
	for(int x=0;x<m_iNumPatch;x++)
	{
		for(int z=0;z<m_iNumPatch;z++)
		{
			m_ppPatch[x][z].m_IsBlunt[0] = true;
			m_ppPatch[x][z].m_IsBlunt[1] = true;
			m_ppPatch[x][z].m_IsBlunt[2] = true;
			m_ppPatch[x][z].m_IsBlunt[3] = true;
			if(m_ppPatch[x][z].GetLevel()==1)
			{
				m_ppPatch[x][z].m_IsBlunt[0] = false;
				m_ppPatch[x][z].m_IsBlunt[1] = false;
				m_ppPatch[x][z].m_IsBlunt[2] = false;
				m_ppPatch[x][z].m_IsBlunt[3] = false;
				continue;
			}

			if(m_ppPatch[x][z].GetLevel()==2)
			{
				if(x>0)
				{
					if( m_ppPatch[x][z].GetLevel() > m_ppPatch[x-1][z].GetLevel()) m_ppPatch[x][z].m_IsBlunt[0] = false;
				}
				if((z+1)<m_iNumPatch)
				{
					if( m_ppPatch[x][z].GetLevel() > m_ppPatch[x][z+1].GetLevel()) m_ppPatch[x][z].m_IsBlunt[1] = false;
				}
				if((x+1)<m_iNumPatch)
				{
					if( m_ppPatch[x][z].GetLevel() > m_ppPatch[x+1][z].GetLevel()) m_ppPatch[x][z].m_IsBlunt[2] = false;
				}
				if(z>0)
				{
					if( m_ppPatch[x][z].GetLevel() > m_ppPatch[x][z-1].GetLevel()) m_ppPatch[x][z].m_IsBlunt[3] = false;
				}
				continue;
			}

			if(x>0)
			{
				if( m_ppPatch[x][z].GetLevel() >= m_ppPatch[x-1][z].GetLevel()) m_ppPatch[x][z].m_IsBlunt[0] = false;
			}
			if((z+1)<m_iNumPatch)
			{
				if( m_ppPatch[x][z].GetLevel() >= m_ppPatch[x][z+1].GetLevel()) m_ppPatch[x][z].m_IsBlunt[1] = false;
			}
			if((x+1)<m_iNumPatch)
			{
				if( m_ppPatch[x][z].GetLevel() >= m_ppPatch[x+1][z].GetLevel()) m_ppPatch[x][z].m_IsBlunt[2] = false;
			}
			if(z>0)
			{
				if( m_ppPatch[x][z].GetLevel() >= m_ppPatch[x][z-1].GetLevel()) m_ppPatch[x][z].m_IsBlunt[3] = false;
			}
		}
	}
}

void CN3Terrain::Tick()
{
	int iLOD = 0;
	iLOD = (int)(3.0f * s_CameraData.fFP / 512.0f);
	bool ChangeLOD = this->SetLODLevel(iLOD);

	m_pat_PrevLBPos = m_pat_LBPos;
	m_ti_PrevCenterPos = m_ti_CenterPos;

	bool bMovePatch = CheckMovePatch();
	if(bMovePatch || ChangeLOD)
	{
		DispositionPatch();
	}

	bool bChangeBound = CheckBound();

	int x,z;
	if( (bMovePatch) || (bChangeBound) || ChangeLOD)
	{
		for(x=m_pat_BoundRect.left; x<=m_pat_BoundRect.right; x++)
		{
			for(z=m_pat_BoundRect.top; z<=m_pat_BoundRect.bottom; z++)
			{
				if(x<0 || z<0) continue;
				m_ppPatch[x][z].Tick();
			}
		}		
	}
	if(m_pRiver) m_pRiver->Tick();
	if(m_pPond) m_pPond->Tick();
}

bool CN3Terrain::CheckMovePatch()
{
	m_ti_CenterPos.x = Real2Tile(CN3Base::s_CameraData.vEye.x);
	m_ti_CenterPos.y = Real2Tile(CN3Base::s_CameraData.vEye.z);
	
	m_pat_LBPos.x = Tile2Patch(m_ti_CenterPos.x) - m_pat_Center2Side;
	m_pat_LBPos.y = Tile2Patch(m_ti_CenterPos.y) - m_pat_Center2Side;

	if(m_pat_PrevLBPos.x == m_pat_LBPos.x &&
		m_pat_PrevLBPos.y == m_pat_LBPos.y) return false;

	return true;
}

void CN3Terrain::DispositionPatch()
{
	int x,z;
	int px,pz;
	int cx,cz;
	for(x=0; x<m_iNumPatch; x++)
	{
		for(z=0; z<m_iNumPatch; z++)
		{
			px = m_pat_LBPos.x+x;
			pz = m_pat_LBPos.y+z;

			if(px<0 || pz<0 || px >= m_pat_MapSize || pz >= m_pat_MapSize) continue;

			m_ppPatch[x][z].m_ti_LBPoint.x = px * PATCH_TILE_SIZE;
			m_ppPatch[x][z].m_ti_LBPoint.y = pz * PATCH_TILE_SIZE;

			cx = px*PATCH_PIXEL_SIZE/COLORMAPTEX_SIZE;
			cz = pz*PATCH_PIXEL_SIZE/COLORMAPTEX_SIZE;
			if(cx < 0 || cz < 0 || cx >= m_iNumColorMap || cz >= m_iNumColorMap) m_ppPatch[x][z].m_pRefColorTex = NULL;
			else m_ppPatch[x][z].m_pRefColorTex = &(m_ppColorMapTex[cx][cz]);
		}
	}

	POINT PrevCenter = m_pat_CenterPos;
	m_pat_CenterPos.x = m_pat_LBPos.x + ( m_iNumPatch / 2 );
	m_pat_CenterPos.y = m_pat_LBPos.y + ( m_iNumPatch / 2 );
	
	if(PrevCenter.x==m_pat_CenterPos.x)
	{
		if(PrevCenter.y==m_pat_CenterPos.y) SetLightMap(DIR_CM);
		else if(PrevCenter.y==(m_pat_CenterPos.y+1)) SetLightMap(DIR_CB);
		else if(PrevCenter.y==(m_pat_CenterPos.y-1)) SetLightMap(DIR_CT);
		else SetLightMap(DIR_WARP);
	}
	else if(PrevCenter.x==(m_pat_CenterPos.x-1))
	{
		if(PrevCenter.y==m_pat_CenterPos.y) SetLightMap(DIR_RM);
		else if(PrevCenter.y==(m_pat_CenterPos.y+1)) SetLightMap(DIR_RB);
		else if(PrevCenter.y==(m_pat_CenterPos.y-1)) SetLightMap(DIR_RT);
		else SetLightMap(DIR_WARP);
	}
	else if(PrevCenter.x==(m_pat_CenterPos.x+1))
	{
		if(PrevCenter.y==m_pat_CenterPos.y) SetLightMap(DIR_LM);
		else if(PrevCenter.y==(m_pat_CenterPos.y+1)) SetLightMap(DIR_LB);
		else if(PrevCenter.y==(m_pat_CenterPos.y-1)) SetLightMap(DIR_LT);
		else SetLightMap(DIR_WARP);
	}
	else SetLightMap(DIR_WARP);
}

void CN3Terrain::SetLightMap(int dir)
{
#ifndef _N3TOOL
	__TABLE_ZONE* pZoneData = CGameBase::s_pTbl_Zones.Find(CGameBase::s_pPlayer->m_InfoExt.iZoneCur);
	if(!pZoneData) return;

	HANDLE hFile = CreateFile(pZoneData->szLightMapFN.c_str(), GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if(!hFile) return;

	DWORD dwRWC;
	int* Addr = new int [m_pat_MapSize*m_pat_MapSize];
	int iVersion;
	BOOL b = ReadFile(hFile, &(iVersion), sizeof(int), &dwRWC, NULL);
	b = ReadFile(hFile, &(Addr[0]), sizeof(int)*m_pat_MapSize*m_pat_MapSize, &dwRWC, NULL);

	switch(dir)
	{
	case DIR_LT:
		{
			SetLightMapPatch(0, 0, hFile, Addr);
			ReplaceLightMapPatch(1, 0, m_LightMapPatch[0][1]);
			ReplaceLightMapPatch(2, 0, m_LightMapPatch[1][1]);

			SetLightMapPatch(0, 1, hFile, Addr);
			ReplaceLightMapPatch(1, 1, m_LightMapPatch[0][2]);
			ReplaceLightMapPatch(2, 1, m_LightMapPatch[1][2]);

			SetLightMapPatch(0, 2, hFile, Addr);
			SetLightMapPatch(1, 2, hFile, Addr);
			SetLightMapPatch(2, 2, hFile, Addr);
			break;
		}
	case DIR_CT:
		{
			ReplaceLightMapPatch(0, 0, m_LightMapPatch[0][1]);
			ReplaceLightMapPatch(1, 0, m_LightMapPatch[1][1]);
			ReplaceLightMapPatch(2, 0, m_LightMapPatch[2][1]);

			ReplaceLightMapPatch(0, 1, m_LightMapPatch[0][2]);
			ReplaceLightMapPatch(1, 1, m_LightMapPatch[1][2]);
			ReplaceLightMapPatch(2, 1, m_LightMapPatch[2][2]);

			SetLightMapPatch(0, 2, hFile, Addr);
			SetLightMapPatch(1, 2, hFile, Addr);
			SetLightMapPatch(2, 2, hFile, Addr);
			break;
		}
	case DIR_RT:
		{
			ReplaceLightMapPatch(0, 0, m_LightMapPatch[1][1]);
			ReplaceLightMapPatch(1, 0, m_LightMapPatch[2][1]);
			SetLightMapPatch(2, 0, hFile, Addr);

			ReplaceLightMapPatch(0, 1, m_LightMapPatch[1][2]);
			ReplaceLightMapPatch(1, 1, m_LightMapPatch[2][2]);
			SetLightMapPatch(2, 1, hFile, Addr);

			SetLightMapPatch(0, 2, hFile, Addr);
			SetLightMapPatch(1, 2, hFile, Addr);
			SetLightMapPatch(2, 2, hFile, Addr);
			break;
		}
	case DIR_LM:
		{
			ReplaceLightMapPatch(2, 0, m_LightMapPatch[1][0]);
			ReplaceLightMapPatch(2, 1, m_LightMapPatch[1][1]);
			ReplaceLightMapPatch(2, 2, m_LightMapPatch[1][2]);

			ReplaceLightMapPatch(1, 0, m_LightMapPatch[0][0]);
			ReplaceLightMapPatch(1, 1, m_LightMapPatch[0][1]);
			ReplaceLightMapPatch(1, 2, m_LightMapPatch[0][2]);

			SetLightMapPatch(0, 0, hFile, Addr);
			SetLightMapPatch(0, 1, hFile, Addr);
			SetLightMapPatch(0, 2, hFile, Addr);
			break;
		}
	case DIR_WARP:
		{
			SetLightMapPatch(0, 0, hFile, Addr);
			SetLightMapPatch(1, 0, hFile, Addr);
			SetLightMapPatch(2, 0, hFile, Addr);

			SetLightMapPatch(0, 1, hFile, Addr);
			SetLightMapPatch(1, 1, hFile, Addr);
			SetLightMapPatch(2, 1, hFile, Addr);

			SetLightMapPatch(0, 2, hFile, Addr);
			SetLightMapPatch(1, 2, hFile, Addr);
			SetLightMapPatch(2, 2, hFile, Addr);
			break;
		}
	case DIR_RM:
		{
			ReplaceLightMapPatch(0, 0, m_LightMapPatch[1][0]);
			ReplaceLightMapPatch(0, 1, m_LightMapPatch[1][1]);
			ReplaceLightMapPatch(0, 2, m_LightMapPatch[1][2]);

			ReplaceLightMapPatch(1, 0, m_LightMapPatch[2][0]);
			ReplaceLightMapPatch(1, 1, m_LightMapPatch[2][1]);
			ReplaceLightMapPatch(1, 2, m_LightMapPatch[2][2]);

			SetLightMapPatch(2, 0, hFile, Addr);
			SetLightMapPatch(2, 1, hFile, Addr);
			SetLightMapPatch(2, 2, hFile, Addr);
			break;
		}
	case DIR_LB:
		{
			ReplaceLightMapPatch(2, 2, m_LightMapPatch[1][1]);
			ReplaceLightMapPatch(1, 2, m_LightMapPatch[0][1]);
			SetLightMapPatch(0, 2, hFile, Addr);
			
			ReplaceLightMapPatch(2, 1, m_LightMapPatch[1][0]);
			ReplaceLightMapPatch(1, 1, m_LightMapPatch[0][0]);
			SetLightMapPatch(0, 1, hFile, Addr);

			SetLightMapPatch(0, 0, hFile, Addr);
			SetLightMapPatch(1, 0, hFile, Addr);
			SetLightMapPatch(2, 0, hFile, Addr);
			break;
		}
	case DIR_CB:
		{
			ReplaceLightMapPatch(0, 2, m_LightMapPatch[0][1]);
			ReplaceLightMapPatch(1, 2, m_LightMapPatch[1][1]);
			ReplaceLightMapPatch(2, 2, m_LightMapPatch[2][1]);

			ReplaceLightMapPatch(0, 1, m_LightMapPatch[0][0]);
			ReplaceLightMapPatch(1, 1, m_LightMapPatch[1][0]);
			ReplaceLightMapPatch(2, 1, m_LightMapPatch[2][0]);

			SetLightMapPatch(0, 0, hFile, Addr);
			SetLightMapPatch(1, 0, hFile, Addr);
			SetLightMapPatch(2, 0, hFile, Addr);
			break;
		}
	case DIR_RB:
		{
			ReplaceLightMapPatch(0, 2, m_LightMapPatch[1][1]);
			ReplaceLightMapPatch(1, 2, m_LightMapPatch[2][1]);
			SetLightMapPatch(2, 2, hFile, Addr);
			
			ReplaceLightMapPatch(0, 1, m_LightMapPatch[1][0]);
			ReplaceLightMapPatch(1, 1, m_LightMapPatch[2][0]);
			SetLightMapPatch(2, 1, hFile, Addr);

			SetLightMapPatch(0, 0, hFile, Addr);
			SetLightMapPatch(1, 0, hFile, Addr);
			SetLightMapPatch(2, 0, hFile, Addr);
			break;
		}
	}

	delete[] Addr;
	CloseHandle(hFile);
#endif
}

void CN3Terrain::ReplaceLightMapPatch(int x, int z, stlMap_N3Tex& LightMapPatch)
{
	stlMap_N3TexIt itBegin = m_LightMapPatch[x][z].begin();
	stlMap_N3TexIt itEnd = m_LightMapPatch[x][z].end();
	stlMap_N3TexIt it;

	for(it=itBegin; it!=itEnd; it++)
	{
		CN3Texture* pTex = (*it).second;
		if(pTex) delete pTex;
	}
	m_LightMapPatch[x][z].clear();
	m_LightMapPatch[x][z] = LightMapPatch;
	LightMapPatch.clear();
}

void CN3Terrain::SetLightMapPatch(int x, int z, HANDLE hFile, int* pAddr)
{
	stlMap_N3TexIt itBegin = m_LightMapPatch[x][z].begin();
	stlMap_N3TexIt itEnd = m_LightMapPatch[x][z].end();
	stlMap_N3TexIt it;

	for(it=itBegin; it!=itEnd; it++)
	{
		CN3Texture* pTex = (*it).second;
		if(pTex) delete pTex;
	}
	m_LightMapPatch[x][z].clear();

	DWORD dwRWC;
	int px, pz;
	px = m_pat_CenterPos.x-1 + x;
	pz = m_pat_CenterPos.y-1 + z;

	if(px<0 || px>=m_pat_MapSize || pz<0 || pz>=m_pat_MapSize) return;

	int jump = pAddr[px + (m_pat_MapSize*pz)];
	if(jump<=0) return;
	uint32_t dwPtr = SetFilePointer (hFile, jump, NULL, FILE_BEGIN);	

	int TexCount;
	ReadFile(hFile, &TexCount, sizeof(int), &dwRWC, NULL);
	
	int tx, tz;
	int rtx, rtz;
	for(int i=0;i<TexCount;i++)
	{
		ReadFile(hFile, &tx, sizeof(int), &dwRWC, NULL);
		ReadFile(hFile, &tz, sizeof(int), &dwRWC, NULL);

		CN3Texture* pTex = new CN3Texture;
		pTex->Load(hFile);
		rtx = px*PATCH_TILE_SIZE + tx;
		rtz = pz*PATCH_TILE_SIZE + tz;

		uint32_t key = rtx*10000+rtz;
		m_LightMapPatch[x][z].insert(stlMap_N3TexValue(key,pTex));
	}	
}

bool CN3Terrain::CheckBound()
{
	RECT prevPatRc = m_pat_BoundRect;

	RECT rc;
	rc.left = rc.right = Real2Patch(CN3Base::s_CameraData.vEye.x);
	rc.top = rc.bottom = Real2Patch(CN3Base::s_CameraData.vEye.z);

	float fS = sinf(CN3Base::s_CameraData.fFOV / 2.0f);
	float fPL = CN3Base::s_CameraData.fFP;
	float fAspect = CN3Base::s_CameraData.fAspect;
	
	__Vector3 vFPs[4] = {	__Vector3(fPL * -fS * fAspect, fPL * fS, fPL),
							__Vector3(fPL * fS * fAspect, fPL * fS, fPL),
							__Vector3(fPL * fS * fAspect, fPL * -fS, fPL),
							__Vector3(fPL * -fS * fAspect, fPL * -fS, fPL) };
	for(int i = 0; i < 4; i++)
		vFPs[i] = vFPs[i] * CN3Base::s_CameraData.mtxViewInverse;

	for(int i=0;i<4;i++)
	{
		POINT FarPoint;
		FarPoint.x = Real2Patch(vFPs[i].x);
		FarPoint.y = Real2Patch(vFPs[i].z);

		if( FarPoint.x < rc.left ) rc.left = FarPoint.x;
		if( FarPoint.x > rc.right ) rc.right = FarPoint.x;
		if( FarPoint.y < rc.top ) rc.top = FarPoint.y;
		if( FarPoint.y > rc.bottom ) rc.bottom = FarPoint.y;
	}

	rc.left = rc.left - m_pat_LBPos.x - 1;
	rc.right = rc.right - m_pat_LBPos.x + 1;
	rc.top = rc.top - m_pat_LBPos.y - 1;
	rc.bottom = rc.bottom - m_pat_LBPos.y + 1;

	if(rc.left < 0) rc.left = 0;
	if(rc.left >= m_iNumPatch) rc.left = m_iNumPatch - 1;
	if(rc.right < 0) rc.right= 0;
	if(rc.right >= m_iNumPatch) rc.right= m_iNumPatch - 1;
	if(rc.top < 0) rc.top= 0;
	if(rc.top >= m_iNumPatch) rc.top= m_iNumPatch - 1;
	if(rc.bottom < 0) rc.bottom= 0;
	if(rc.bottom >= m_iNumPatch) rc.bottom= m_iNumPatch - 1;
	
	m_pat_BoundRect = rc;

	bool bChangeRender = CheckRenderablePatch();
	
	if(!bChangeRender && EqualRect(&m_pat_BoundRect, &prevPatRc)) return false;

	return true;
}

bool CN3Terrain::CheckRenderablePatch()
{
	bool bChange = false;
	__Vector3 CenterPoint;
	int px, pz;
	int x,z;
	BOOL PrevState;
	for(x=m_pat_BoundRect.left; x<=m_pat_BoundRect.right; x++)
	{
		for(z=m_pat_BoundRect.top; z<=m_pat_BoundRect.bottom; z++)
		{
			if(x<0 || z<0) continue;

			PrevState = m_ppPatch[x][z].m_bIsRender;
			m_ppPatch[x][z].m_bIsRender = TRUE;

			px = m_pat_LBPos.x + x;
			pz = m_pat_LBPos.y + z;

			if(px<0 || pz<0 || px >= m_pat_MapSize || pz >= m_pat_MapSize)
			{
				m_ppPatch[x][z].m_bIsRender = FALSE;
				continue;
			}
			
			CenterPoint.Set((float)( (m_ppPatch[x][z].m_ti_LBPoint.x + (PATCH_TILE_SIZE>>1)) * TILE_SIZE),
							m_ppPatchMiddleY[px][pz],
							(float)( (m_ppPatch[x][z].m_ti_LBPoint.y + (PATCH_TILE_SIZE>>1)) * TILE_SIZE) );

			m_ppPatch[x][z].m_bIsRender = (!(CN3Base::s_CameraData.IsOutOfFrustum(CenterPoint, m_ppPatchRadius[px][pz] * 2.0f)));
			if(m_ppPatch[x][z].m_bIsRender != PrevState) bChange = true;
		}
	}
	return bChange;
}

void CN3Terrain::Render()
{
	s_RenderStateMgr.SetRasterizerState(m_FillMode == D3DFILL_WIREFRAME ? "Wireframe" : "Default");
	s_RenderStateMgr.SetDepthStencilState("Default");

	int x,z;
	for(x=m_pat_BoundRect.left; x<=m_pat_BoundRect.right; x++)
	{
		for(z=m_pat_BoundRect.top; z<=m_pat_BoundRect.bottom; z++)
		{
			if(x<0 || z<0) continue;
			m_ppPatch[x][z].Render();
		}
	}

	ID3D11ShaderResourceView* pNullSRV[3] = { nullptr, nullptr, nullptr };
	s_pd3dDeviceContext->PSSetShaderResources(0, 3, pNullSRV);

	s_RenderStateMgr.SetRasterizerState("Default");

	if(m_pRiver) m_pRiver->Render();
	if(m_pPond) m_pPond->Render();
}

inline int CN3Terrain::Log2(int x)
{
	int l = 0; 
	while(x!=1)
	{
		x = x >> 1;
		l++;
	}
	return l;
}

float CN3Terrain::GetHeight(float x, float z)
{
	int ix, iz;
	ix = ((int)x) / (int)TILE_SIZE;
	iz = ((int)z) / (int)TILE_SIZE;

	if(ix<0 || ix>(m_ti_MapSize-2)) return -FLT_MAX;
	if(iz<0 || iz>(m_ti_MapSize-2)) return -FLT_MAX;

	float dX, dZ;
	dX = (x - (ix*TILE_SIZE)) / TILE_SIZE;
	dZ = (z - (iz*TILE_SIZE)) / TILE_SIZE;

	float y;
	float h1, h2, h3, h12, h13;

	if((ix+iz)%2==0)
	{
		h1 = m_pMapData[ix*m_ti_MapSize + iz].fHeight;
		h3 = m_pMapData[(ix+1)*m_ti_MapSize + (iz+1)].fHeight;
		if (dZ > dX)
		{
			h2 = m_pMapData[ix*m_ti_MapSize + (iz+1)].fHeight;
						
			h12 = h1 + (h2-h1) * dZ;
			h13 = h1 + (h3-h1) * dZ;

			y = h12 + ((h13-h12) * (dX/dZ));
			return y;
		}
		else
		{
			if(dX==0.0f) return h1;

			h2 = m_pMapData[(ix+1)*m_ti_MapSize + iz].fHeight;
			
			h12 = h1 + (h2-h1) * dX;
			h13 = h1 + (h3-h1) * dX;
			
			y = h12 + ((h13-h12) * (dZ/dX));
			return y;
		}
	}
	
	else if ((ix+iz)%2==1)
	{
		h1 = m_pMapData[(ix+1)*m_ti_MapSize + iz].fHeight;
		h3 = m_pMapData[ix*m_ti_MapSize + (iz+1)].fHeight;

		if ((dX+dZ) > 1.0f)
		{
			if(dZ==0.0f) return h1;
			h2 = m_pMapData[(ix+1)*m_ti_MapSize + (iz+1)].fHeight;
			
			h12 = h1 + (h2-h1) * dZ;
			h13 = h1 + (h3-h1) * dZ;

			y = h12 + ((h13-h12) * ((1.0f-dX)/dZ));
			return y;
		}
		else
		{
			if(dX==1.0f) return h1;
			h2 = m_pMapData[ix*m_ti_MapSize + iz].fHeight;

			h12 = h2+(h1-h2)*dX;
			h13 = h3+(h1-h3)*dX;
			
			y = h12 + ((h13-h12) * (dZ/(1.0f-dX)));
			return y;
		}
	}
	
	return -FLT_MAX;
}

void CN3Terrain::GetNormal(float x, float z, __Vector3& vNormal)
{
	if(x<10.0f || x>((m_ti_MapSize-1)*TILE_SIZE - 10.0f) || z<10.0f || z>((m_ti_MapSize-1)*TILE_SIZE - 10.0f))
	{
		vNormal.Set(0.0f, 1.0f, 0.0f);
		return;
	}

	int ix, iz;
	ix = ((int)x) / (int)TILE_SIZE;
	iz = ((int)z) / (int)TILE_SIZE;

	float dX, dZ;
	dX = (x - ix*TILE_SIZE)/TILE_SIZE;
	dZ = (z - iz*TILE_SIZE)/TILE_SIZE;

	__Vector3 v1,v2;
	vNormal.Set(0,1,0);
	float Height;
	if ((ix+iz)%2==1)
	{
		if ((dX+dZ) < 1.0f)
		{
			Height = m_pMapData[ix*m_ti_MapSize + (iz+1)].fHeight - m_pMapData[ix*m_ti_MapSize + iz].fHeight;
			v1.Set(0, Height, TILE_SIZE);

			Height = m_pMapData[(ix+1)*m_ti_MapSize + iz].fHeight - m_pMapData[ix*m_ti_MapSize + iz].fHeight;
			v2.Set(TILE_SIZE, Height, 0);

			vNormal.Cross(v1, v2);
			return;
		}
		else
		{
			Height = m_pMapData[(ix+1)*m_ti_MapSize + iz].fHeight - m_pMapData[(ix+1)*m_ti_MapSize + (iz+1)].fHeight;
			v1.Set(0.0f, Height, (-1)*TILE_SIZE);

			Height = m_pMapData[ix*m_ti_MapSize + (iz+1)].fHeight - m_pMapData[(ix+1)*m_ti_MapSize + (iz+1)].fHeight;
			v2.Set((-1)*TILE_SIZE, Height, 0.0f);

			vNormal.Cross(v1, v2);
			return;
		}
	}
	else
	{
		if (dZ > dX)
		{
			Height = m_pMapData[(ix+1)*m_ti_MapSize + (iz+1)].fHeight - m_pMapData[ix*m_ti_MapSize + (iz+1)].fHeight;
			v1.Set(TILE_SIZE, Height, 0.0f);

			Height = m_pMapData[ix*m_ti_MapSize + iz].fHeight - m_pMapData[ix*m_ti_MapSize + (iz+1)].fHeight;
			v2.Set(0.0f ,Height, (-1)*TILE_SIZE);

			vNormal.Cross(v1, v2);
			return;
		}
		else
		{
			Height = m_pMapData[ix*m_ti_MapSize + iz].fHeight - m_pMapData[(ix+1)*m_ti_MapSize + iz].fHeight;
			v1.Set((-1)*TILE_SIZE, Height, 0.0f);

			Height = m_pMapData[(ix+1)*m_ti_MapSize + (iz+1)].fHeight - m_pMapData[(ix+1)*m_ti_MapSize + iz].fHeight;
			v2.Set(0.0f ,Height, TILE_SIZE);

			vNormal.Cross(v1, v2);
			return;
		}
	}
	return;
}

bool CN3Terrain::IsInTerrain(float x, float z)
{

	if(x<30.0f || x>((m_ti_MapSize-1)*TILE_SIZE - 30.0f) || z<30.0f || z>((m_ti_MapSize-1)*TILE_SIZE - 30.0f)) return false;
	return true;
}

#define OFFSET_COLLISION_TERRAIN 0.5f

BOOL CN3Terrain::Pick(int x, int y, __Vector3& vPick)
{
	__Vector3 vTmp;
	vTmp.x =  ( ( ( 2.0f * x ) / (CN3Base::s_CameraData.vp.Width) ) - 1 ) / CN3Base::s_CameraData.mtxProjection._11;
	vTmp.y = -( ( ( 2.0f * y ) / (CN3Base::s_CameraData.vp.Height) ) - 1 ) / CN3Base::s_CameraData.mtxProjection._22;
	vTmp.z =  1.0f;

	__Matrix44* pMtxVI = &CN3Base::s_CameraData.mtxViewInverse;
	__Vector3 vDir;
	vDir.x  = vTmp.x * pMtxVI->_11 + vTmp.y * pMtxVI->_21 + vTmp.z * pMtxVI->_31;
	vDir.y  = vTmp.x * pMtxVI->_12 + vTmp.y * pMtxVI->_22 + vTmp.z * pMtxVI->_32;
	vDir.z  = vTmp.x * pMtxVI->_13 + vTmp.y * pMtxVI->_23 + vTmp.z * pMtxVI->_33;
	__Vector3 vPos = pMtxVI->Pos();
	__Vector3 vPosCur = vPos;

	bool bCollision = FALSE;
	__Vector3 A, B, C;
	float t, u, v;
	
	int ix = ((int)vPosCur.x) / (int)TILE_SIZE;
	int iz = ((int)vPosCur.z) / (int)TILE_SIZE;

	if((ix+iz)%2==1)
	{
		A.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
		C.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
		B.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);
		A.y += OFFSET_COLLISION_TERRAIN;
		C.y += OFFSET_COLLISION_TERRAIN;
		B.y += OFFSET_COLLISION_TERRAIN;
	}
	if((ix+iz)%2==0)
	{
		A.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);
		C.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
		B.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);
		A.y += OFFSET_COLLISION_TERRAIN;
		C.y += OFFSET_COLLISION_TERRAIN;
		B.y += OFFSET_COLLISION_TERRAIN;
	}
	bCollision = ::_IntersectTriangle(vPos, vDir, A, B, C, t, u, v, &vPick);
	
	if(FALSE == bCollision)
	{
		vPick.Set(0,0,0);

		__Vector3	AA[8];
		int			pIndex[36];
		int*		pIdx = pIndex;

		AA[0] = __Vector3( vPos.x-COLLISION_BOX,	vPos.y-COLLISION_BOX, vPos.z+COLLISION_BOX );
		AA[1] = __Vector3( vPos.x+COLLISION_BOX,	vPos.y-COLLISION_BOX, vPos.z+COLLISION_BOX );
		AA[2] = __Vector3( vPos.x+COLLISION_BOX,	vPos.y-COLLISION_BOX, vPos.z-COLLISION_BOX );
		AA[3] = __Vector3( vPos.x-COLLISION_BOX,	vPos.y-COLLISION_BOX, vPos.z-COLLISION_BOX );
		AA[4] = __Vector3( vPos.x-COLLISION_BOX,	vPos.y+COLLISION_BOX, vPos.z+COLLISION_BOX );
		AA[5] = __Vector3( vPos.x+COLLISION_BOX,	vPos.y+COLLISION_BOX, vPos.z+COLLISION_BOX );
		AA[6] = __Vector3( vPos.x+COLLISION_BOX,	vPos.y+COLLISION_BOX, vPos.z-COLLISION_BOX );
		AA[7] = __Vector3( vPos.x-COLLISION_BOX,	vPos.y+COLLISION_BOX, vPos.z-COLLISION_BOX );

		*pIdx++ = 0;  *pIdx++ = 1;  *pIdx++ = 3;
		*pIdx++ = 2;  *pIdx++ = 3;  *pIdx++ = 1;

		*pIdx++ = 7;  *pIdx++ = 3;  *pIdx++ = 6;
		*pIdx++ = 2;  *pIdx++ = 6;  *pIdx++ = 3;

		*pIdx++ = 4;  *pIdx++ = 0;  *pIdx++ = 7;
		*pIdx++ = 3;  *pIdx++ = 7;  *pIdx++ = 0;

		*pIdx++ = 6;  *pIdx++ = 2;  *pIdx++ = 5;
		*pIdx++ = 1;  *pIdx++ = 5;  *pIdx++ = 2;

		*pIdx++ = 5;  *pIdx++ = 1;  *pIdx++ = 4;
		*pIdx++ = 0;  *pIdx++ = 4;  *pIdx++ = 1;

		*pIdx++ = 7;  *pIdx++ = 6;  *pIdx++ = 4;
		*pIdx++ = 5;  *pIdx++ = 4;  *pIdx++ = 6;

		for ( int i = 0; FALSE == bCollision && i < 36; i += 3 )
		{
			float t, u, v;
			bCollision = ::_IntersectTriangle( vPos, vDir, AA[pIndex[i]], AA[pIndex[i+1]], AA[pIndex[i+2]], t, u, v, &vPick);
		}
	}

	return bCollision;
}

BOOL CN3Terrain::PickWide(int x, int y, __Vector3& vPick)
{
	__Vector3 vTmp;
	vTmp.x =  ( ( ( 2.0f * x ) / (CN3Base::s_CameraData.vp.Width) ) - 1 ) / CN3Base::s_CameraData.mtxProjection._11;
	vTmp.y = -( ( ( 2.0f * y ) / (CN3Base::s_CameraData.vp.Height) ) - 1 ) / CN3Base::s_CameraData.mtxProjection._22;
	vTmp.z =  1.0f;

	__Matrix44* pMtxVI = &CN3Base::s_CameraData.mtxViewInverse;
	__Vector3 vDir;
	vDir.x  = vTmp.x * pMtxVI->_11 + vTmp.y * pMtxVI->_21 + vTmp.z * pMtxVI->_31;
	vDir.y  = vTmp.x * pMtxVI->_12 + vTmp.y * pMtxVI->_22 + vTmp.z * pMtxVI->_32;
	vDir.z  = vTmp.x * pMtxVI->_13 + vTmp.y * pMtxVI->_23 + vTmp.z * pMtxVI->_33;
	__Vector3 vPos = pMtxVI->Pos();
	__Vector3 vPosCur = vPos;

	vDir.Normalize();

	bool bCollision = FALSE;
	__Vector3 A, B, C;
	float t, u, v;

	while ( (vPosCur.x >= 0.0f ) && ( vPosCur.z >= 0.0f ) && ( IsInTerrain(vPosCur.x, vPosCur.z) ) )
	{
		if ( bCollision )	return bCollision;
	
		int ix = ((int)vPosCur.x) / (int)TILE_SIZE;
		int iz = ((int)vPosCur.z) / (int)TILE_SIZE;

		for ( int i = 0; i < 10; i++ )
		{
			switch( i )
			{
				case 0:
					break;
				case 1:
					ix--;
					break;
				case 2:
					ix++;
					iz--;
					break;
				case 3:
					ix--;
					break;
				case 4:
					ix++;
					ix++;
					break;
				case 5:
					ix--;
					ix--;
					iz++;
					iz++;
					break;
				case 6:
					ix++;
					break;
				case 7:
					ix++;
					break;
				case 8:
					iz--;
					break;
				case 9:
					ix--;
					break;
			};

			if((ix+iz)%2==1)
			{
				A.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
				C.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
				B.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);

				bCollision = ::_IntersectTriangle(vPos, vDir, A, B, C, t, u, v, &vPick);
				if ( bCollision == TRUE )		break;

				A.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);
				B.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
				C.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);

				bCollision = ::_IntersectTriangle(vPos, vDir, A, B, C, t, u, v, &vPick);
				if ( bCollision == TRUE )		break;
			}
			if((ix+iz)%2==0)
			{
				A.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);
				C.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
				B.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);

				bCollision = ::_IntersectTriangle(vPos, vDir, A, B, C, t, u, v, &vPick);
				if ( bCollision == TRUE )		break;

				A.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
				B.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
				C.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);

				bCollision = ::_IntersectTriangle(vPos, vDir, A, B, C, t, u, v, &vPick);
				if ( bCollision == TRUE )		break;
			}
		}
		vPosCur += (vDir*TILE_SIZE);
	}
	
	if(FALSE == bCollision)
	{
		vPick.Set(0,0,0);

		__Vector3	AA[8];
		int			pIndex[36];
		int*		pIdx = pIndex;

#define COL_BOX_OFF 2000

		AA[0] = __Vector3( vPos.x-COL_BOX_OFF,	vPos.y-COL_BOX_OFF, vPos.z+COL_BOX_OFF );
		AA[1] = __Vector3( vPos.x+COL_BOX_OFF,	vPos.y-COL_BOX_OFF, vPos.z+COL_BOX_OFF );
		AA[2] = __Vector3( vPos.x+COL_BOX_OFF,	vPos.y-COL_BOX_OFF, vPos.z-COL_BOX_OFF );
		AA[3] = __Vector3( vPos.x-COL_BOX_OFF,	vPos.y-COL_BOX_OFF, vPos.z-COL_BOX_OFF );
		AA[4] = __Vector3( vPos.x-COL_BOX_OFF,	vPos.y+COL_BOX_OFF, vPos.z+COL_BOX_OFF );
		AA[5] = __Vector3( vPos.x+COL_BOX_OFF,	vPos.y+COL_BOX_OFF, vPos.z+COL_BOX_OFF );
		AA[6] = __Vector3( vPos.x+COL_BOX_OFF,	vPos.y+COL_BOX_OFF, vPos.z-COL_BOX_OFF );
		AA[7] = __Vector3( vPos.x-COL_BOX_OFF,	vPos.y+COL_BOX_OFF, vPos.z-COL_BOX_OFF );

		*pIdx++ = 0;  *pIdx++ = 1;  *pIdx++ = 3;
		*pIdx++ = 2;  *pIdx++ = 3;  *pIdx++ = 1;

		*pIdx++ = 7;  *pIdx++ = 3;  *pIdx++ = 6;
		*pIdx++ = 2;  *pIdx++ = 6;  *pIdx++ = 3;

		*pIdx++ = 4;  *pIdx++ = 0;  *pIdx++ = 7;
		*pIdx++ = 3;  *pIdx++ = 7;  *pIdx++ = 0;

		*pIdx++ = 6;  *pIdx++ = 2;  *pIdx++ = 5;
		*pIdx++ = 1;  *pIdx++ = 5;  *pIdx++ = 2;

		*pIdx++ = 5;  *pIdx++ = 1;  *pIdx++ = 4;
		*pIdx++ = 0;  *pIdx++ = 4;  *pIdx++ = 1;

		*pIdx++ = 7;  *pIdx++ = 6;  *pIdx++ = 4;
		*pIdx++ = 5;  *pIdx++ = 4;  *pIdx++ = 6;

		for ( int i = 0; FALSE == bCollision && i < 36; i += 3 )
		{
			float t, u, v;
			bCollision = ::_IntersectTriangle( vPos, vDir, AA[pIndex[i]], AA[pIndex[i+1]], AA[pIndex[i+2]], t, u, v, &vPick);
		}
	}

	return bCollision;
}

#define __MAX_DISTANCE 6000

void CN3Terrain::CalcCollisionTerrainByOTPlayer(__Vector3 vOrig, __Vector3 vAt, __Vector3& Vec)
{
	bool boo = FALSE;
	__Vector3 vec2, vec3, vec4, vDir;
	__Vector3 A, B, C, AB, AC;
	float ftx, fty, ftz;
	vec2 = vOrig;
	vec3 = vAt;
	vOrig = vec2;
	vec3.Normalize(); vec3 *= TILE_SIZE;
	vDir  = vec3;
	vec4 = vec2;

	int ix = ((int)vec2.x) / (int)TILE_SIZE;
	int iz = ((int)vec2.z) / (int)TILE_SIZE;

	if((ix+iz)%2==1)
	{
		A.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
		C.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
		B.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);

		boo = ::_IntersectTriangle( vOrig, vDir, A, B, C, ftx, fty, ftz );
		if ( boo == TRUE ) 
		{
			Vec = vOrig + ftx*vDir;	
			return;
		}

		A.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);
		B.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
		C.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);

		boo = ::_IntersectTriangle( vOrig, vDir, A, B, C, ftx, fty, ftz );
		if ( boo == TRUE ) 
		{
			Vec = vOrig + ftx*vDir;	
			return;
		}
	}
	if((ix+iz)%2==0)
	{
		A.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);
		C.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
		B.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);

		boo = ::_IntersectTriangle( vOrig, vDir, A, B, C, ftx, fty, ftz );
		if ( boo == TRUE ) 
		{
			Vec = vOrig + ftx*vDir;	
			return;
		}

		A.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
		B.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
		C.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);

		boo = ::_IntersectTriangle( vOrig, vDir, A, B, C, ftx, fty, ftz );
		if ( boo == TRUE ) 
		{
			Vec = vOrig + ftx*vDir;	
			return;
		}
	}

	__Vector3	AA[8];
	int			pIndex[36];
	int*		pIdx = pIndex;

	AA[0] = __Vector3( vec4.x-COLLISION_BOX,	vec4.y-COLLISION_BOX, vec4.z+COLLISION_BOX );
	AA[1] = __Vector3( vec4.x+COLLISION_BOX,	vec4.y-COLLISION_BOX, vec4.z+COLLISION_BOX );
	AA[2] = __Vector3( vec4.x+COLLISION_BOX,	vec4.y-COLLISION_BOX, vec4.z-COLLISION_BOX );
	AA[3] = __Vector3( vec4.x-COLLISION_BOX,	vec4.y-COLLISION_BOX, vec4.z-COLLISION_BOX );
	AA[4] = __Vector3( vec4.x-COLLISION_BOX,	vec4.y+COLLISION_BOX, vec4.z+COLLISION_BOX );
	AA[5] = __Vector3( vec4.x+COLLISION_BOX,	vec4.y+COLLISION_BOX, vec4.z+COLLISION_BOX );
	AA[6] = __Vector3( vec4.x+COLLISION_BOX,	vec4.y+COLLISION_BOX, vec4.z-COLLISION_BOX );
	AA[7] = __Vector3( vec4.x-COLLISION_BOX,	vec4.y+COLLISION_BOX, vec4.z-COLLISION_BOX );

	*pIdx++ = 0;  *pIdx++ = 1;  *pIdx++ = 3;
	*pIdx++ = 2;  *pIdx++ = 3;  *pIdx++ = 1;

	*pIdx++ = 7;  *pIdx++ = 3;  *pIdx++ = 6;
	*pIdx++ = 2;  *pIdx++ = 6;  *pIdx++ = 3;

	*pIdx++ = 4;  *pIdx++ = 0;  *pIdx++ = 7;
	*pIdx++ = 3;  *pIdx++ = 7;  *pIdx++ = 0;

	*pIdx++ = 6;  *pIdx++ = 2;  *pIdx++ = 5;
	*pIdx++ = 1;  *pIdx++ = 5;  *pIdx++ = 2;

	*pIdx++ = 5;  *pIdx++ = 1;  *pIdx++ = 4;
	*pIdx++ = 0;  *pIdx++ = 4;  *pIdx++ = 1;

	*pIdx++ = 7;  *pIdx++ = 6;  *pIdx++ = 4;
	*pIdx++ = 5;  *pIdx++ = 4;  *pIdx++ = 6;

	for ( int i = 0; i < 36; i += 3 )
	{
		boo = ::_IntersectTriangle( vOrig, vDir, AA[pIndex[i]], AA[pIndex[i+1]], AA[pIndex[i+2]], ftx, fty, ftz );
		if ( boo == TRUE )
			break;
	}
	Vec = vOrig + ftx*vDir;
}

bool CN3Terrain::CheckIncline(const __Vector3& vPos, const __Vector3& vDir, float fIncline)
{
	__Vector3 vNormal;
	this->GetNormal(vPos.x, vPos.z, vNormal);
	vNormal.Normalize();
	vNormal.y	= 0.0f;
	if ( vNormal.Magnitude() > fIncline && vNormal.Dot(vDir) <= 0.0f ) return true;
	return false;
}

bool CN3Terrain::CheckCollisionCamera(__Vector3& vEyeResult, const __Vector3& vAt, float fNP)
{
	float fHeight = this->GetHeight(vEyeResult.x, vEyeResult.z);
	float fDelta = fHeight - vEyeResult.y + fNP;
	if(fDelta < 0) return false;
	
	__Vector3 vDir = vAt - vEyeResult;
	vDir.Normalize();
	vDir.Set(0,1,0);

	vEyeResult += vDir * fDelta;
	return true;
}

bool CN3Terrain::CheckCollision(__Vector3& vPos, __Vector3& vDir, float fVelocity, __Vector3* vCol)
{
	float fHeight1, fHeight2;
	vDir.Normalize();

	fHeight1 = vPos.y - this->GetHeight(vPos.x, vPos.z);
	__Vector3 vNextPos = vPos + (fVelocity*CN3Base::s_fSecPerFrm*vDir);
	fHeight2 = vNextPos.y - this->GetHeight(vNextPos.x, vNextPos.z);
	if(fHeight1<=0) 
	{
		(*vCol) = vPos;
		(*vCol).y = this->GetHeight(vPos.x, vPos.z)+0.1f;
		return true;
	}
	if(fHeight1*fHeight2>0) return false;

	(*vCol) = vPos;
	(*vCol).y = this->GetHeight(vPos.x, vPos.z)+0.1f;
	return true;

	RECT rt;
	rt.left = Real2Tile(vPos.x);
	rt.bottom = Real2Tile(vPos.z);
	rt.right = Real2Tile(vNextPos.x);
	rt.top = Real2Tile(vNextPos.z);

	if(rt.left > rt.right) 
	{
		int tmp = rt.left;
		rt.left =rt.right;
		rt.right = rt.left;
	}
	if(rt.bottom > rt.top)
	{
		int tmp = rt.top;
		rt.top =rt.bottom;
		rt.bottom = rt.top;
	}

	__Vector3 A,B,C;
	BOOL bCollision;
	__Vector3 vPick;
	float t,u,v;
	for(int ix=rt.left; ix<=rt.right;ix++)
	{
		for(int iz=rt.bottom; iz<=rt.top;iz++)
		{
			if((ix+iz)%2==1)
			{
				A.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
				C.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
				B.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);

				bCollision = ::_IntersectTriangle(vPos, vDir, A, B, C, t, u, v, &vPick);
				if ( bCollision == TRUE )
				{
					(*vCol) = vPick;
					return true;
				}

				A.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);
				B.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
				C.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);

				bCollision = ::_IntersectTriangle(vPos, vDir, A, B, C, t, u, v, &vPick);
				if ( bCollision == TRUE )
				{
					(*vCol) = vPick;
					return true;
				}
			}
			if((ix+iz)%2==0)
			{
				A.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);
				C.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
				B.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);

				bCollision = ::_IntersectTriangle(vPos, vDir, A, B, C, t, u, v, &vPick);
				if ( bCollision == TRUE )
				{
					(*vCol) = vPick;
					return true;
				}

				A.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
				B.Set((float)ix*TILE_SIZE, GetHeight(ix*TILE_SIZE, iz*TILE_SIZE), (float)iz*TILE_SIZE);
				C.Set((float)(ix+1)*TILE_SIZE, GetHeight((ix+1)*TILE_SIZE, (iz+1)*TILE_SIZE), (float)(iz+1)*TILE_SIZE);

				bCollision = ::_IntersectTriangle(vPos, vDir, A, B, C, t, u, v, &vPick);
				if ( bCollision == TRUE )
				{
					(*vCol) = vPick;
					return true;
				}
			}
		}
	}

	(*vCol) = vPos;
	(*vCol).y = this->GetHeight(vPos.x, vPos.z);
	return true;
}

bool CN3Terrain::LoadColorMap(const std::string& szFN)
{
	CUILoading* pUILoading = NULL;
#ifdef _N3GAME
	pUILoading = CGameProcedure::s_pUILoading;
#endif

	int temp1 = PATCH_PIXEL_SIZE;
	int temp2 = COLORMAPTEX_SIZE;
	m_iNumColorMap = (m_pat_MapSize * PATCH_PIXEL_SIZE) / COLORMAPTEX_SIZE;
	m_ppColorMapTex = new CN3Texture* [m_iNumColorMap];
	for(int x=0;x<m_iNumColorMap;x++)
	{
		m_ppColorMapTex[x] = new CN3Texture [m_iNumColorMap];

		for(int i=0; i<m_iNumColorMap; ++i) {
			m_ppColorMapTex[x][i].m_iFileFormatVersion = m_iFileFormatVersion;
		}
	}

	HANDLE hColorMapFile = CreateFile(szFN.c_str(), GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if(INVALID_HANDLE_VALUE == hColorMapFile)
	{
#ifdef _N3GAME
		CLogWriter::Write("Failed to load ColorMap - %s", szFN.c_str());
#endif
		return false;
	}

	char szBuff[128];
	for(int x=0;x<m_iNumColorMap;x++)
	{
		for(int z=0;z<m_iNumColorMap;z++)
		{
			m_ppColorMapTex[x][z].m_iLOD = s_Options.iTexLOD_Terrain;
			m_ppColorMapTex[x][z].Load(hColorMapFile);
		}

		sprintf(szBuff, "Loading colormap %d %%", x * 100 / m_iNumColorMap);
		if(pUILoading) pUILoading->Render(szBuff, 60 + 15 * x / m_iNumColorMap);
	}

	CloseHandle(hColorMapFile);
	return true;
}

CN3Texture* CN3Terrain::GetTileTex(int x, int z)
{
	if(x<0 || x>=m_ti_MapSize || z<0 || z>=m_ti_MapSize) return NULL;

	MAPDATA MapData;
	MapData = m_pMapData[(x*m_ti_MapSize) + z];
	return &(m_pTileTex[MapData.Tex1Idx]);
}

bool CN3Terrain::GetTileTexInfo(float x, float z, TERRAINTILETEXINFO& TexInfo1, TERRAINTILETEXINFO& TexInfo2)
{
	int tx, tz;
	tx = (int)x / (int)TILE_SIZE;
	tz = (int)z / (int)TILE_SIZE;

	if(tx<0 || tx>=m_ti_MapSize || tz<0 || tz>=m_ti_MapSize) return false;

	MAPDATA MapData = m_pMapData[(tx*m_ti_MapSize) + tz];


	if (MapData.Tex1Idx >= m_NumTileTex)
	{
		TexInfo1.pTex = NULL;
		TexInfo1.u = TexInfo1.v = 0.0f;
	}
	else
	{
		TexInfo1.pTex = &(m_pTileTex[MapData.Tex1Idx]);
		TexInfo1.u = TexInfo1.v = 0.0f;
	}

	if (MapData.Tex2Idx >= m_NumTileTex)
	{
		TexInfo2.pTex = NULL;
		TexInfo2.u = TexInfo2.v = 0.0f;
	}
	else
	{
		TexInfo2.pTex = &(m_pTileTex[MapData.Tex2Idx]);
		TexInfo2.u = TexInfo2.v = 0.0f;
	}

	return true;
}
