#pragma once

#include <list>
#include <vector>
#include <cstdint>

#ifdef _3DSERVER
#include "My_3DStruct.h"
#else
#include "N3BaseFileAccess.h"
#endif

constexpr int CELL_MAIN_DEVIDE = 4;
constexpr int CELL_SUB_SIZE = 4;
constexpr int CELL_MAIN_SIZE = CELL_MAIN_DEVIDE * CELL_SUB_SIZE;
constexpr int MAX_CELL_MAIN = 4096 / CELL_MAIN_SIZE;
constexpr int MAX_CELL_SUB = MAX_CELL_MAIN * CELL_MAIN_DEVIDE;

#ifdef _3DSERVER
class CN3ShapeMgr
#else
typedef std::list<class CN3Shape*>::iterator it_Shp;
typedef std::list<__Vector3>::iterator it_Vector3;
class CN3ShapeMgr : public CN3BaseFileAccess
#endif
{
public:
	struct __CellSub
	{
		int nCCPolyCount;
		uint32_t m_iFileFormatVersion;
		uint32_t* pdwCCVertIndices;

		void Load(HANDLE hFile)
		{
			DWORD dwRWC = 0;

			ReadFile(hFile, &nCCPolyCount, 4, &dwRWC, NULL);

			if(nCCPolyCount > 0)
			{
				if(pdwCCVertIndices) delete [] pdwCCVertIndices;
				pdwCCVertIndices = new uint32_t[nCCPolyCount * 3];
				__ASSERT(pdwCCVertIndices, "New memory failed");

				ReadFile(hFile, pdwCCVertIndices, nCCPolyCount * 3 * 4, &dwRWC, NULL);

#if _DEBUG
				static char szTrace[256];
				sprintf(szTrace, "CollisionCheckPolygon : %d\n", nCCPolyCount);
				OutputDebugString(szTrace);
#endif
			}
		}
#ifdef _N3TOOL
		void Save(HANDLE hFile)
		{
			DWORD dwRWC = 0;
			WriteFile(hFile, &nCCPolyCount, 4, &dwRWC, NULL);
			if(nCCPolyCount > 0)
				WriteFile(hFile, pdwCCVertIndices, nCCPolyCount * 3 * 4, &dwRWC, NULL);
		}
#endif

		__CellSub() { memset(this, 0, sizeof(__CellSub)); m_iFileFormatVersion = N3FORMAT_VER_DEFAULT; }
		~__CellSub() { delete [] pdwCCVertIndices; }
	};

	struct __CellMain
	{
		int nShapeCount;
		uint32_t m_iFileFormatVersion;
		uint16_t* pwShapeIndices;
		__CellSub SubCells[CELL_MAIN_DEVIDE][CELL_MAIN_DEVIDE];

		void Load(HANDLE hFile)
		{
			DWORD dwRWC = 0;

			ReadFile(hFile, &nShapeCount, 4, &dwRWC, NULL);

			if(nShapeCount > 0)
			{
				if(pwShapeIndices) delete [] pwShapeIndices;
				pwShapeIndices = new uint16_t[nShapeCount];
				ReadFile(hFile, pwShapeIndices, nShapeCount * 2, &dwRWC, NULL);
			}
			for(int z = 0; z < CELL_MAIN_DEVIDE; z++)
			{
				for(int x = 0; x < CELL_MAIN_DEVIDE; x++)
				{
					SubCells[x][z].m_iFileFormatVersion = m_iFileFormatVersion;
					SubCells[x][z].Load(hFile);
				}
			}
		}

#ifdef _N3TOOL
		void Save(HANDLE hFile)
		{
			DWORD dwRWC = 0;
			WriteFile(hFile, &nShapeCount, 4, &dwRWC, NULL);
			if(nShapeCount > 0) WriteFile(hFile, pwShapeIndices, nShapeCount * 2, &dwRWC, NULL);
			for(int z = 0; z < CELL_MAIN_DEVIDE; z++)
			{
				for(int x = 0; x < CELL_MAIN_DEVIDE; x++)
				{
					SubCells[x][z].Save(hFile);
				}
			}
		}
#endif

		__CellMain() { m_iFileFormatVersion = N3FORMAT_VER_DEFAULT; nShapeCount = 0; pwShapeIndices = NULL; }
		~__CellMain() { delete [] pwShapeIndices; }
	};

	__Vector3* m_pvCollisions;

protected:
#ifndef _3DSERVER
	std::vector<CN3Shape*> m_Shapes;
	std::list<CN3Shape*> m_ShapesToRender;
	std::list<CN3Shape*> m_ShapesHaveID;
#endif

	float m_fMapWidth;
	float m_fMapLength;
	int m_nCollisionFaceCount;
	__CellMain* m_pCells[MAX_CELL_MAIN][MAX_CELL_MAIN];

#ifdef _N3TOOL
	std::list<__Vector3> m_CollisionExtras;
#endif

public:
#ifndef _3DSERVER
	CN3Shape* ShapeGetByID(int iID);
	CN3Shape* Pick(int iXScreen, int iYScreen, bool bMustHaveEvent, __Vector3* pvPick = NULL);
	CN3Shape* PickMovable(int iXScreen, int iYScreen, __Vector3* pvPick);
#endif
	void SubCell(const __Vector3& vPos, __CellSub** ppSubCell);
	__CellSub* SubCell(float fX, float fZ)
	{
		int x = (int)(fX / CELL_MAIN_SIZE);
		int z = (int)(fZ / CELL_MAIN_SIZE);

		__ASSERT(x >= 0 && x < MAX_CELL_MAIN && z >= 0 && z < MAX_CELL_MAIN, "Invalid cell number");
		if(x < 0 || x >= MAX_CELL_MAIN || z < 0 || z >= MAX_CELL_MAIN) return NULL;
		if(NULL == m_pCells[x][z]) return NULL;

		int xx = (((int)fX)%CELL_MAIN_SIZE)/CELL_SUB_SIZE;
		int zz = (((int)fZ)%CELL_MAIN_SIZE)/CELL_SUB_SIZE;

		return &(m_pCells[x][z]->SubCells[xx][zz]);
	}
	float GetHeightNearstPos(const __Vector3& vPos, float fDist, __Vector3* pvNormal = NULL);
	float GetHeight(float fX, float fZ, __Vector3* pvNormal = NULL);
	int SubCellPathThru(const __Vector3& vFrom, const __Vector3& vAt, int iMaxSubCell, __CellSub** ppSubCells);
	float Width() { return m_fMapWidth; }
	float Height() { return m_fMapWidth; }

#ifndef _3DSERVER
	void ReleaseShapes();
	void RenderCollision(__Vector3& vPos);
	void Tick();
	void Render();
	bool Load(HANDLE hFile);
	bool CheckCollisionCamera(__Vector3& vEye, const __Vector3& vAt, float fNP);
	static int SortByCameraDistance(const void* pArg1, const void* pArg2);
#endif

	bool CheckCollision(const __Vector3& vPos,
						const __Vector3& vDir,
						float fSpeedPerSec,
						__Vector3* pvCol = NULL,
						__Vector3* pvNormal = NULL,
						__Vector3* pVec = NULL);

	bool Create(float fMapWidth, float fMapLength);
	bool LoadCollisionData(HANDLE hFile);

#ifdef _N3TOOL
	void MakeMoveTable(int16_t** pMoveArray);
	int Add(CN3Shape* pShape);
	bool AddCollisionTriangle(const __Vector3& v1, const __Vector3& v2, const __Vector3& v3);
	void GenerateCollisionData();
	bool Save(HANDLE hFile);
	bool SaveCollisionData(HANDLE hFile);
#endif

	void Release();
	CN3ShapeMgr();
	virtual ~CN3ShapeMgr();
};
