#include "StdAfxBase.h"
#include "N3ShapeMgr.h"

#ifndef _3DSERVER
#include "N3ShapeExtra.h"
#endif

CN3ShapeMgr::CN3ShapeMgr()
{
	m_fMapWidth = 0.0f;
	m_fMapLength = 0.0f;
	m_nCollisionFaceCount = 0;
	m_pvCollisions = NULL;
	memset(m_pCells, 0, sizeof(m_pCells));
}

CN3ShapeMgr::~CN3ShapeMgr()
{
#ifndef _3DSERVER
	int iSC = (int)m_Shapes.size();
	for(int i = 0; i < iSC; i++) delete m_Shapes[i];
	m_Shapes.clear();
#endif

	delete [] m_pvCollisions; m_pvCollisions = NULL;
	for(int z = 0; z < MAX_CELL_MAIN; z++)
	{
		for(int x = 0; x < MAX_CELL_MAIN; x++)
		{
			delete m_pCells[x][z];
		}
	}
}

void CN3ShapeMgr::Release()
{
#ifndef _3DSERVER
	this->ReleaseShapes();
#endif

	m_fMapWidth = 0.0f;
	m_fMapLength = 0.0f;
	m_nCollisionFaceCount = 0;
	delete [] m_pvCollisions; m_pvCollisions = NULL;
	for(int z = 0; z < MAX_CELL_MAIN; z++)
	{
		for(int x = 0; x < MAX_CELL_MAIN; x++)
		{
			delete m_pCells[x][z];
			m_pCells[x][z] = NULL;
		}
	}
	memset(m_pCells, 0, sizeof(MAX_CELL_MAIN));

#ifndef _3DSERVER
	m_ShapesToRender.clear();
#endif

#ifdef _N3TOOL
	m_CollisionExtras.clear();
#endif
}

#ifndef _3DSERVER
void CN3ShapeMgr::ReleaseShapes()
{
	int iSC = (int)m_Shapes.size();
	for(int i = 0; i < iSC; i++) delete m_Shapes[i];
	m_Shapes.clear();
	m_ShapesHaveID.clear();
	m_ShapesToRender.clear();
}
#endif

#ifndef _3DSERVER
bool CN3ShapeMgr::Load(HANDLE hFile)
{
	DWORD dwRWC;
	int nL = 0;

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

	if(false == LoadCollisionData(hFile)) return false;

	char szBuff[128];
	int iSC = 0;
	if(!m_Shapes.empty()) ReleaseShapes();
	m_ShapesHaveID.clear();

	ReadFile(hFile, &iSC, 4, &dwRWC, NULL);
	if(iSC > 0)
	{
		CN3Shape* pShape = NULL;
		m_Shapes.reserve(iSC);
		uint32_t dwType = 0;
		for(int i = 0; i < iSC; i++)
		{
			ReadFile(hFile, &dwType, 4, &dwRWC, NULL);
			if(dwType & OBJ_SHAPE_EXTRA) pShape = new CN3ShapeExtra();
			else pShape = new CN3Shape();

			pShape->m_iFileFormatVersion = m_iFileFormatVersion;

			m_Shapes.push_back(pShape);

			pShape->Load(hFile);
			if(pShape->m_iEventID)
			{
				m_ShapesHaveID.push_back(pShape);
				pShape->MakeCollisionMeshByParts();

				if(	1 == pShape->m_iEventType ||
					2 == pShape->m_iEventType ||
					3 == pShape->m_iEventType )
				{
					pShape->m_bVisible = false;
				}
				else pShape->m_bVisible = true;
			}
		}
	}

	return true;
}
#endif

bool CN3ShapeMgr::LoadCollisionData(HANDLE hFile)
{
	DWORD dwRWC;

	ReadFile(hFile, &m_fMapWidth, 4, &dwRWC, NULL);
	ReadFile(hFile, &m_fMapLength, 4, &dwRWC, NULL);
	this->Create(m_fMapWidth, m_fMapLength);

	ReadFile(hFile, &m_nCollisionFaceCount, 4, &dwRWC, NULL);
	delete [] m_pvCollisions; m_pvCollisions = NULL;
	if(m_nCollisionFaceCount > 0)
	{
		m_pvCollisions = new __Vector3[m_nCollisionFaceCount * 3];
		ReadFile(hFile, m_pvCollisions, sizeof(__Vector3) * m_nCollisionFaceCount * 3, &dwRWC, NULL);
	}

	if (m_iFileFormatVersion == N3FORMAT_VER_HERO) {
		uint8_t* tmp = new uint8_t[0x338];
		ReadFile(hFile, tmp, 0x338, &dwRWC, NULL);
		delete[] tmp;
	}

	BOOL bExist = FALSE;
	int z = 0;
	for(float fZ = 0.0f; fZ < m_fMapLength; fZ += CELL_MAIN_SIZE, z++)
	{
		int x = 0;
		for(float fX = 0.0f; fX < m_fMapWidth;  fX += CELL_MAIN_SIZE, x++)
		{
			delete m_pCells[x][z]; m_pCells[x][z] = NULL;

			ReadFile(hFile, &bExist, 4, &dwRWC, NULL);

			if(FALSE == bExist) continue;

			m_pCells[x][z] = new __CellMain;
			m_pCells[x][z]->m_iFileFormatVersion = m_iFileFormatVersion;
			m_pCells[x][z]->Load(hFile);
		}
	}

	return true;
}

#ifdef _N3TOOL
bool CN3ShapeMgr::Save(HANDLE hFile)
{
	if(false == SaveCollisionData(hFile)) return false;

#ifndef _3DSERVER
	DWORD dwRWC;
	int iSC = (int)m_Shapes.size();
	
	WriteFile(hFile, &iSC, 4, &dwRWC, NULL);
	uint32_t dwType = 0;
	for(int i = 0; i < iSC; i++)
	{
		dwType = m_Shapes[i]->Type();
		if(m_Shapes[i]->m_iEventID || m_Shapes[i]->m_iEventType || m_Shapes[i]->m_iNPC_ID || m_Shapes[i]->m_iNPC_Status)
			dwType |= OBJ_SHAPE_EXTRA;

		WriteFile(hFile, &dwType, 4, &dwRWC, NULL);
		m_Shapes[i]->CollisionMeshSet("");
		m_Shapes[i]->ClimbMeshSet("");
		m_Shapes[i]->Save(hFile);
	}
#endif
	return true;
}
#endif

#ifdef _N3TOOL
bool CN3ShapeMgr::SaveCollisionData(HANDLE hFile)
{
	DWORD dwRWC;

	WriteFile(hFile, &m_fMapWidth, 4, &dwRWC, NULL);
	WriteFile(hFile, &m_fMapLength, 4, &dwRWC, NULL);

	WriteFile(hFile, &m_nCollisionFaceCount, 4, &dwRWC, NULL);
	if(m_nCollisionFaceCount > 0)
	{
		WriteFile(hFile, m_pvCollisions, sizeof(__Vector3) * m_nCollisionFaceCount * 3, &dwRWC, NULL);
	}

	int z = 0;
	for(float fZ = 0.0f; fZ < m_fMapLength; fZ += CELL_MAIN_SIZE, z++)
	{
		int x = 0;
		for(float fX = 0.0f; fX < m_fMapWidth; fX += CELL_MAIN_SIZE, x++)
		{
			BOOL bExist = FALSE;
			if(m_pCells[x][z]) bExist = TRUE;
			WriteFile(hFile, &bExist, 4, &dwRWC, NULL);

			if(NULL == m_pCells[x][z]) continue;

			m_pCells[x][z]->Save(hFile);
		}
	}

	return true;
}
#endif

bool CN3ShapeMgr::Create(float fMapWidth, float fMapLength)
{
	if(	fMapWidth <= 0.0f || fMapWidth > MAX_CELL_MAIN * CELL_MAIN_SIZE ||
		fMapLength <= 0.0f || fMapLength > MAX_CELL_MAIN * CELL_MAIN_SIZE )
	{
		return false;
	}

	m_fMapWidth = fMapWidth;
	m_fMapLength = fMapLength;

	return true;
}

#ifdef _N3TOOL
void CN3ShapeMgr::GenerateCollisionData()
{
	int nFC = 0, iSC = (int)m_Shapes.size();
	int i;
	for(i = 0; i < iSC; i++)
	{
		CN3VMesh* pVM = m_Shapes[i]->CollisionMesh();
		if (NULL == pVM) continue;
		int nIC = pVM->IndexCount();
		if(nIC > 0)
		{
			nFC += nIC/3;
		}
		else 
		{
			int nVC = pVM->VertexCount();
			nFC += nVC/3;
		}
	}

	nFC += (int)m_CollisionExtras.size() / 3;

	if(nFC <= 0) return;
	
	m_nCollisionFaceCount = nFC;
	delete [] m_pvCollisions; m_pvCollisions = NULL;
	m_pvCollisions = new __Vector3[nFC * 3];
	memset(m_pvCollisions, 0, sizeof(__Vector3) * nFC * 3);

	int nCPC = 0;
	for(i = 0; i < iSC; i++)
	{
		CN3VMesh* pVMesh = m_Shapes[i]->CollisionMesh();
		if (NULL == pVMesh) continue;
		__Vector3 *pVSrc = pVMesh->Vertices();
		int nIC = pVMesh->IndexCount();
		if(nIC > 0)
		{
			uint16_t* pwIs = pVMesh->Indices();
			for(int j = 0; j < nIC; j++)
			{
				m_pvCollisions[nCPC++] = pVSrc[pwIs[j]] * m_Shapes[i]->m_Matrix;
			}
		}
		else 
		{
			int nVC = pVMesh->VertexCount();
			for(int j = 0; j < nVC; j++)
			{
				m_pvCollisions[nCPC++] = pVSrc[j] * m_Shapes[i]->m_Matrix;
			}
		}
	}

	it_Vector3 it = m_CollisionExtras.begin(), itEnd = m_CollisionExtras.end();
	for(; it != itEnd; it++)
	{
		m_pvCollisions[nCPC++] = *it;
	}

	if(nCPC != (nFC * 3))
	{
		__ASSERT(0, "Collision polygon count mismatch");
		this->Release();
		return;
	}

	int xSMax = (int)(m_fMapWidth / CELL_SUB_SIZE);
	int zSMax = (int)(m_fMapLength / CELL_SUB_SIZE);
	for(i = 0; i < nFC; i++)
	{
		__Vector3 vEdge[3][2];

		vEdge[0][0] = m_pvCollisions[i*3];
		vEdge[0][1] = m_pvCollisions[i*3+1];
		vEdge[1][0] = m_pvCollisions[i*3+1];
		vEdge[1][1] = m_pvCollisions[i*3+2];
		vEdge[2][0] = m_pvCollisions[i*3+2];
		vEdge[2][1] = m_pvCollisions[i*3];

		for(int j = 0; j < 3; j++)
		{
			int xx1 = 0, xx2 = 0, zz1 = 0, zz2 = 0;

			if(vEdge[j][0].x < vEdge[j][1].x) 
			{
				xx1 = (int)(vEdge[j][0].x / CELL_SUB_SIZE) - 1;
				xx2 = (int)(vEdge[j][1].x / CELL_SUB_SIZE) + 1;
			}
			else
			{
				xx1 = (int)(vEdge[j][1].x / CELL_SUB_SIZE) - 1;
				xx2 = (int)(vEdge[j][0].x / CELL_SUB_SIZE) + 1;
			}

			if(xx1 < 0) xx1 = 0;
			if(xx1 >= xSMax) xx1 = xSMax - 1;
			if(xx2 < 0) xx2 = 0;
			if(xx2 >= xSMax) xx2 = xSMax - 1;

			if(vEdge[j][0].z < vEdge[j][1].z)
			{
				zz1 = (int)(vEdge[j][0].z / CELL_SUB_SIZE) - 1;
				zz2 = (int)(vEdge[j][1].z / CELL_SUB_SIZE) + 1;
			}
			else
			{
				zz1 = (int)(vEdge[j][1].z / CELL_SUB_SIZE) - 1;
				zz2 = (int)(vEdge[j][0].z / CELL_SUB_SIZE) + 1;
			}

			if(zz1 < 0) zz1 = 0;
			if(zz1 >= zSMax) zz1 = zSMax - 1;
			if(zz2 < 0) zz2 = 0;
			if(zz2 >= zSMax) zz2 = zSMax - 1;

			for(int z = zz1; z <= zz2; z++)
			{
				float fZMin = (float)(z * CELL_SUB_SIZE);
				float fZMax = (float)((z+1) * CELL_SUB_SIZE);
				for(int x = xx1; x <= xx2; x++)
				{
					float fXMin = (float)(x * CELL_SUB_SIZE);
					float fXMax = (float)((x+1) * CELL_SUB_SIZE);

					uint32_t dwOC0 = 0, dwOC1 = 0;
					if(vEdge[j][0].z > fZMax) dwOC0 |= 0xf000;
					if(vEdge[j][0].z < fZMin) dwOC0 |= 0x0f00;
					if(vEdge[j][0].x > fXMax) dwOC0 |= 0x00f0;
					if(vEdge[j][0].x < fXMin) dwOC0 |= 0x000f;
					if(vEdge[j][1].z > fZMax) dwOC1 |= 0xf000;
					if(vEdge[j][1].z < fZMin) dwOC1 |= 0x0f00;
					if(vEdge[j][1].x > fXMax) dwOC1 |= 0x00f0;
					if(vEdge[j][1].x < fXMin) dwOC1 |= 0x000f;
					
					bool bWriteID = false;
					if(dwOC0 & dwOC1) bWriteID = false;
					else if(dwOC0 == 0 && dwOC1 == 0) bWriteID = true;
					else if((dwOC0 == 0 && dwOC1 != 0) || (dwOC0 != 0 && dwOC1 == 0)) bWriteID = true;
					else if((dwOC0 & dwOC1) == 0)
					{
						float fXCross = vEdge[j][0].x + (fZMax - vEdge[j][0].z) * (vEdge[j][1].x - vEdge[j][0].x) / (vEdge[j][1].z - vEdge[j][0].z);
						if(fXCross < fXMin) bWriteID = false;
						else bWriteID = true;
					}

					if(false == bWriteID)
					{
						__Vector3 vPos, vDir;
						vDir.Set(0, -1.0f, 0);
						float zz3 = z * CELL_SUB_SIZE, zz4 = (z+1) * CELL_SUB_SIZE;
						float xx3 = x * CELL_SUB_SIZE, xx4 = (x+1) * CELL_SUB_SIZE;
						for(float fZ = zz3; fZ <= zz4 && false == bWriteID; fZ += 0.25f)
						{
							for(float fX = xx3; fX <= xx4 && false == bWriteID; fX += 0.25f)
							{
								vPos.Set(fX, 10000.0f, fZ);
								if(::_IntersectTriangle(vPos, vDir, m_pvCollisions[i*3], m_pvCollisions[i*3+1], m_pvCollisions[i*3+2]))
								{
									bWriteID = true;
								}
							}
						}
					}
					
					if(false == bWriteID) continue;
					
					int nX = x / CELL_MAIN_DEVIDE;
					int nZ = z / CELL_MAIN_DEVIDE;
					if(nX < 0 || nX >= MAX_CELL_MAIN || nZ < 0 && nZ >= MAX_CELL_MAIN) continue;

					if(NULL == m_pCells[nX][nZ])
					{
						m_pCells[nX][nZ] = new __CellMain;
					}

					int nXSub = x%CELL_MAIN_DEVIDE;
					int nZSub = z%CELL_MAIN_DEVIDE;

					__CellSub* pSubCell = &(m_pCells[nX][nZ]->SubCells[nXSub][nZSub]);
					int nCCPC = pSubCell->nCCPolyCount;

					bool bOverlapped = false;
					for(int k = 0; k < nCCPC; k++)
					{
						if(i * 3 == pSubCell->pdwCCVertIndices[k*3]) 
						{
							bOverlapped = true;
							break;
						}
					}

					if(true == bOverlapped) continue;
					if(0 == nCCPC)
					{
						pSubCell->pdwCCVertIndices = new uint32_t[768];
						memset(pSubCell->pdwCCVertIndices, 0, 768 * 4);
					}
					
					if(nCCPC >= 256)
					{
						__ASSERT(0, "Too many collision polygons");
						continue;
					}

					pSubCell->pdwCCVertIndices[nCCPC*3+0] = i * 3 + 0;
					pSubCell->pdwCCVertIndices[nCCPC*3+1] = i * 3 + 1;
					pSubCell->pdwCCVertIndices[nCCPC*3+2] = i * 3 + 2;
					pSubCell->nCCPolyCount++;
				}
			}
		}
	}
}
#endif

#ifdef _N3TOOL
int CN3ShapeMgr::Add(CN3Shape *pShape)
{
	if(NULL == pShape) return -1;
	__Vector3 vPos = pShape->Pos();
	int nX = (int)(vPos.x / CELL_MAIN_SIZE);
	int nZ = (int)(vPos.z / CELL_MAIN_SIZE);
	if(nX < 0 || nX >= MAX_CELL_MAIN || nZ < 0 || nZ >= MAX_CELL_MAIN) 
	{
		__ASSERT(0, "CN3ShapeMgr::Add - Shape Add Failed. Check position");
		return -1;
	}

	pShape->SaveToFile();
	CN3Shape* pShapeAdd = new CN3Shape();
	if(false == pShapeAdd->LoadFromFile(pShape->FileName()))
	{
		delete pShapeAdd;
		return -1;
	}

	if(NULL == m_pCells[nX][nZ])
	{
		m_pCells[nX][nZ] = new __CellMain;
	}

	int iSC = m_pCells[nX][nZ]->nShapeCount;
	if(0 == iSC)
	{
		m_pCells[nX][nZ]->pwShapeIndices = new uint16_t[iSC+1];
	}
	else
	{
		uint16_t* pwBack = m_pCells[nX][nZ]->pwShapeIndices;
		m_pCells[nX][nZ]->pwShapeIndices = new uint16_t[iSC+1];
		memcpy(m_pCells[nX][nZ]->pwShapeIndices, pwBack, iSC * 2);
		delete [] pwBack;
	}
	
	m_pCells[nX][nZ]->pwShapeIndices[iSC] = (uint16_t)m_Shapes.size();

	m_Shapes.push_back(pShapeAdd);
	m_pCells[nX][nZ]->nShapeCount++;

	return (int)m_Shapes.size() - 1;
}
#endif

#ifdef _N3TOOL
bool CN3ShapeMgr::AddCollisionTriangle(const __Vector3& v1, const __Vector3& v2, const __Vector3& v3)
{
	int count = (int)m_CollisionExtras.size();
	m_CollisionExtras.push_back(v1);
	m_CollisionExtras.push_back(v2);
	m_CollisionExtras.push_back(v3);

	if((count+3)==(int)m_CollisionExtras.size()) return true;

	return false;
}
#endif

#ifdef _N3TOOL
void CN3ShapeMgr::MakeMoveTable(int16_t** pMoveArray)
{
	int ArraySize = (MAX_CELL_MAIN * CELL_MAIN_DEVIDE) + 1;

	for(int bx=0; bx<MAX_CELL_MAIN; bx++)
	{
		for(int bz=0; bz<MAX_CELL_MAIN; bz++)
		{
			if(m_pCells[bx][bz])
			{
				for(int sx=0; sx<CELL_MAIN_DEVIDE; sx++)
				{
					for(int sz=0; sz<CELL_MAIN_DEVIDE; sz++)
					{
						if(m_pCells[bx][bz]->SubCells[sx][sz].nCCPolyCount>0)
						{
							int ix, iz;
							ix = (bx * CELL_MAIN_DEVIDE) + sx;
							iz = (bz * CELL_MAIN_DEVIDE) + sz;
							pMoveArray[ix][iz] = 0;
						}
					}
				}
			}
		}
	}
}
#endif

#ifndef _3DSERVER
void CN3ShapeMgr::Tick()
{
	int xMainS = (int)((s_CameraData.vEye.x - s_CameraData.fFP) / CELL_MAIN_SIZE); if(xMainS < 0) xMainS = 0;
	int xMainE = (int)((s_CameraData.vEye.x + s_CameraData.fFP) / CELL_MAIN_SIZE); if(xMainE > MAX_CELL_MAIN) xMainE = MAX_CELL_MAIN;
	int zMainS = (int)((s_CameraData.vEye.z - s_CameraData.fFP) / CELL_MAIN_SIZE); if(zMainS < 0) zMainS = 0;
	int zMainE = (int)((s_CameraData.vEye.z + s_CameraData.fFP) / CELL_MAIN_SIZE); if(zMainE > MAX_CELL_MAIN) zMainE = MAX_CELL_MAIN;
	
	__CellMain* pCellCur = NULL;
	int i = 0, iShp = 0, iSIndex = 0, iSC = (int)m_Shapes.size();
	m_ShapesToRender.clear();
	
	for(int zM = zMainS; zM < zMainE; zM++)
	{
		for(int xM = xMainS; xM < xMainE; xM++)
		{
			pCellCur = m_pCells[xM][zM];
			if(NULL == pCellCur) continue;

			int iSCC = pCellCur->nShapeCount;
			for(i = 0; i < iSCC; i++)
			{
				iSIndex = pCellCur->pwShapeIndices[i];
				__ASSERT(iSIndex >= 0 && iSIndex < iSC, "Shape Index is invalid");

				m_Shapes[iSIndex]->Tick();
				if(m_Shapes[iSIndex]->m_bDontRender) continue;

				m_ShapesToRender.push_back(m_Shapes[iSIndex]);
			}
		}
	}
}
#endif

#ifndef _3DSERVER
void CN3ShapeMgr::Render()
{
	CN3Shape* pShpCur = NULL;
	it_Shp it = m_ShapesToRender.begin(), itEnd = m_ShapesToRender.end();
	for(; it != itEnd; it++)
	{
		pShpCur = *it;
		__ASSERT(pShpCur, "Shape pointer is null!!!");

		pShpCur->Render();
#if _DEBUG
		pShpCur->RenderCollisionMesh();
#endif
	}
}
#endif

bool CN3ShapeMgr::CheckCollision(	const __Vector3& vPos,
									const __Vector3& vDir,
									float fSpeedPerSec,
									__Vector3* pvCol,
									__Vector3* pvNormal,
									__Vector3* pVec)
{
	if(fSpeedPerSec <= 0) return false;
	static __CellSub* ppCells[128];
	__Vector3 vPosNext = vPos + (vDir * fSpeedPerSec);
	
	int iSubCellCount = 0;
	if(fSpeedPerSec < 4.0f) 
	{
		__Vector3 vPos2 = vPos + (vDir * 4.0f);
		iSubCellCount = this->SubCellPathThru(vPos, vPos2, 128, ppCells);
	}
	else
	{
		iSubCellCount = this->SubCellPathThru(vPos, vPosNext, 128, ppCells);
	}
	if(iSubCellCount <= 0) return false;

	__Vector3 vColTmp(0,0,0);
	int nIndex0, nIndex1, nIndex2;
	static float fT, fU, fV;
	float fDistTmp = FLT_MAX, fDistClosest = FLT_MAX;

	for ( int i = 0; i < iSubCellCount; i++ )
	{
		if ( ppCells[i]->nCCPolyCount <= 0 ) continue;

		for ( int j = 0; j < ppCells[i]->nCCPolyCount; j++ )
		{
			nIndex0 = ppCells[i]->pdwCCVertIndices[j*3];
			nIndex1 = ppCells[i]->pdwCCVertIndices[j*3+1];
			nIndex2 = ppCells[i]->pdwCCVertIndices[j*3+2];
			
			if(false == ::_IntersectTriangle(vPos, vDir, m_pvCollisions[nIndex0], m_pvCollisions[nIndex1], m_pvCollisions[nIndex2], fT, fU, fV, &vColTmp)) continue;
			if(false == ::_IntersectTriangle(vPosNext, vDir, m_pvCollisions[nIndex0], m_pvCollisions[nIndex1], m_pvCollisions[nIndex2]))
			{
				fDistTmp = (vPos - vColTmp).Magnitude();
				if(fDistTmp < fDistClosest) 
				{
					fDistClosest = fDistTmp;
					if(pvCol) *pvCol = vColTmp;
					if(pvNormal)
					{
						(*pvNormal).Cross(m_pvCollisions[nIndex1] - m_pvCollisions[nIndex0], 
							m_pvCollisions[nIndex2] - m_pvCollisions[nIndex0]);
						(*pvNormal).Normalize();
					}
					if ( pVec )
					{
						pVec[0] = m_pvCollisions[nIndex0];
						pVec[1] = m_pvCollisions[nIndex1];
						pVec[2] = m_pvCollisions[nIndex2];
					}
				}
			}
		}
	}
	
	if(fDistClosest != FLT_MAX)
		return true;

#ifndef _3DSERVER
	else
	{
		it_Shp it = m_ShapesToRender.begin(), itEnd = m_ShapesToRender.end();
		int iSC = (int)m_ShapesToRender.size();	

		if(iSC > 0)
		{
			CN3Shape* pShape = NULL;
			std::vector<CN3Shape*> Shapes;
			for(int i = 0; it != itEnd; it++, i++)
			{
				pShape = *it;
				if(NULL == pShape->CollisionMesh()) continue;
				if((pShape->Pos() - vPos).Magnitude() > pShape->Radius() * 2) continue;

				Shapes.push_back(pShape);
			}

			if(Shapes.empty()) return false;

			iSC = (int)Shapes.size();
			if(iSC > 1) qsort(&(Shapes[0]), iSC, 4, SortByCameraDistance);

			CN3VMesh* pVMesh = NULL;
			for(int i = 0; i < iSC; i++)
			{
				pVMesh = Shapes[i]->CollisionMesh();
				if(true == pVMesh->CheckCollision(Shapes[i]->m_Matrix, vPos, vPosNext, pvCol, pvNormal)) return true;
			}

			return false;
		}
		else
		{
			return false;
		}
	}
#else
	return false;
#endif
}

#ifndef _3DSERVER
bool CN3ShapeMgr::CheckCollisionCamera(__Vector3& vEyeResult, const __Vector3& vAt, float fNP)
{
	__Vector3 vDir = vEyeResult - vAt;
	float fD = vDir.Magnitude();
	vDir.Normalize();
	__Vector3 vCol(0,0,0);
	if(false == this->CheckCollision(vAt, vDir, fD, &vCol)) return false;

	float fDelta = (vEyeResult - vCol).Magnitude();
	if(fDelta < fNP * 2.0f) return false;
	
	vEyeResult -= vDir * fDelta;
	return true;
}
#endif

#ifndef _3DSERVER
void CN3ShapeMgr::RenderCollision(__Vector3 &vPos)
{
	int x = (int)(vPos.x / CELL_MAIN_SIZE);
	int z = (int)(vPos.z / CELL_MAIN_SIZE);

	__CellSub* ppCell[9]; memset(ppCell, 0, sizeof(ppCell));
	this->SubCell(vPos, ppCell);

	s_RenderStateMgr.SetRasterizerState("Wireframe");
	s_RenderStateMgr.SetBlendState("Default");
	
	ID3D11ShaderResourceView* pNullSRV = nullptr;
	s_lpD3DDevContext->PSSetShaderResources(0, 1, &pNullSRV);

	for( int i = 0; i < 9; i++ )
	{
		if(NULL == ppCell[i] || ppCell[i]->nCCPolyCount <= 0) continue;
		int nFC = ppCell[i]->nCCPolyCount;
		int n0, n1, n2;
		__VertexColor vCols[4];
		__VertexColor vNormalDir[2];
		__Vector3 vDir;
		for(int j = 0; j < nFC; j++)
		{
			n0 = ppCell[i]->pdwCCVertIndices[j*3+0];
			n1 = ppCell[i]->pdwCCVertIndices[j*3+1];
			n2 = ppCell[i]->pdwCCVertIndices[j*3+2];
			
			vCols[0].Set(m_pvCollisions[n0], 0xffff0000);
			vCols[1].Set(m_pvCollisions[n1], 0xff00ff00);
			vCols[2].Set(m_pvCollisions[n2], 0xff0000ff);

			vDir.Cross((m_pvCollisions[n1] - m_pvCollisions[n0]), (m_pvCollisions[n2] - m_pvCollisions[n1])); vDir.Normalize();
			vNormalDir[0] = (m_pvCollisions[n0] + m_pvCollisions[n1] + m_pvCollisions[n2])/3.0f;
			vNormalDir[1] = vNormalDir[0] + vDir;
			vNormalDir[0].color = 0xffff0000;
			vNormalDir[1].color = 0xffffffff;
			
			CN3Base::RenderLines(vCols, 3, 0xffff0000);
		}
	}

	s_RenderStateMgr.SetRasterizerState("Default");
}
#endif

#ifndef _3DSERVER
CN3Shape* CN3ShapeMgr::Pick(int iXScreen, int iYScreen, bool bMustHaveEvent, __Vector3* pvPick)
{
	if(m_ShapesToRender.empty()) return NULL;

	__Vector3 vPos, vDir;
	::_Convert2D_To_3DCoordinate(iXScreen, iYScreen, s_CameraData.mtxView, s_CameraData.mtxProjection, s_CameraData.vp, vPos, vDir);

	it_Shp it = m_ShapesToRender.begin(), itEnd = m_ShapesToRender.end();
	int iSC = (int)m_ShapesToRender.size();

	std::vector<CN3Shape*> Shapes(iSC, NULL);
	for(int i = 0; it != itEnd; it++, i++) { Shapes[i] = *it; }
	qsort(&(Shapes[0]), iSC, 4, SortByCameraDistance);

	for(int i = 0; i < iSC; i++)
	{
		if(bMustHaveEvent && Shapes[i]->m_iEventID <= 0) continue;
		if(Shapes[i]->CheckCollisionPrecisely(false, vPos, vDir, pvPick) >= 0)
			return Shapes[i];
	}

	return NULL;
}
#endif

#ifndef _3DSERVER
CN3Shape* CN3ShapeMgr::PickMovable(int iXScreen, int iYScreen, __Vector3* pvPick)
{
	if(m_ShapesToRender.empty()) return NULL;

	__Vector3 vPos, vDir;
	::_Convert2D_To_3DCoordinate(iXScreen, iYScreen, s_CameraData.mtxView, s_CameraData.mtxProjection, s_CameraData.vp, vPos, vDir);

	it_Shp it = m_ShapesToRender.begin(), itEnd = m_ShapesToRender.end();
	int iSC = (int)m_ShapesToRender.size();

	std::vector<CN3Shape*> Shapes(iSC, NULL);
	for(int i = 0; it != itEnd; it++, i++) { Shapes[i] = *it; }
	qsort(&(Shapes[0]), iSC, 4, SortByCameraDistance);

	for(int i = 0; i < iSC; i++)
	{
		if(Shapes[i]->CheckCollisionPrecisely(false, vPos, vDir, pvPick) >= 0)
			return Shapes[i];
	}

	return NULL;
}
#endif

#ifndef _3DSERVER
CN3Shape* CN3ShapeMgr::ShapeGetByID(int iID)
{
	CN3Shape* pShape = NULL;
	it_Shp it = m_ShapesHaveID.begin(), itEnd = m_ShapesHaveID.end();
	for(; it != itEnd; it++)
	{
		pShape = *it;
		if(iID == pShape->m_iEventID) return pShape;
	}

	return NULL;
}
#endif

#ifndef _3DSERVER
int CN3ShapeMgr::SortByCameraDistance(const void* pArg1, const void* pArg2)
{
	CN3Shape* pShape1 = *((CN3Shape**)pArg1);
	CN3Shape* pShape2 = *((CN3Shape**)pArg2);

	float fDist1 = (CN3Base::s_CameraData.vEye - pShape1->Pos()).Magnitude();
	float fDist2 = (CN3Base::s_CameraData.vEye - pShape2->Pos()).Magnitude();

	if(fDist1 < fDist2) return -1;
	else if(fDist1 > fDist2) return 1;
	else return 0;
}
#endif

int CN3ShapeMgr::SubCellPathThru(const __Vector3& vFrom, const __Vector3& vAt, int iMaxSubCell, __CellSub** ppSubCells)
{
	if(NULL == ppSubCells) return 0;

	int xx1 = 0, xx2 = 0, zz1 = 0, zz2 = 0;

	if(vFrom.x < vAt.x) { xx1 = (int)(vFrom.x / CELL_SUB_SIZE); xx2 = (int)(vAt.x / CELL_SUB_SIZE); }
	else { xx1 = (int)(vAt.x / CELL_SUB_SIZE); 	xx2 = (int)(vFrom.x / CELL_SUB_SIZE); }

	if(vFrom.z < vAt.z)	{ zz1 = (int)(vFrom.z / CELL_SUB_SIZE); zz2 = (int)(vAt.z / CELL_SUB_SIZE); }
	else { zz1 = (int)(vAt.z / CELL_SUB_SIZE); zz2 = (int)(vFrom.z / CELL_SUB_SIZE); }

	bool bPathThru;
	float fZMin, fZMax, fXMin, fXMax;
	int iSubCellCount = 0;
	for(int z = zz1; z <= zz2; z++)
	{
		fZMin = (float)(z * CELL_SUB_SIZE);
		fZMax = (float)((z+1) * CELL_SUB_SIZE);
		for(int x = xx1; x <= xx2; x++)
		{
			fXMin = (float)(x * CELL_SUB_SIZE);
			fXMax = (float)((x+1) * CELL_SUB_SIZE);

			uint32_t dwOC0 = 0, dwOC1 = 0;
			if(vFrom.z > fZMax) dwOC0 |= 0xf000;
			if(vFrom.z < fZMin) dwOC0 |= 0x0f00;
			if(vFrom.x > fXMax) dwOC0 |= 0x00f0;
			if(vFrom.x < fXMin) dwOC0 |= 0x000f;
			if(vAt.z > fZMax) dwOC1 |= 0xf000;
			if(vAt.z < fZMin) dwOC1 |= 0x0f00;
			if(vAt.x > fXMax) dwOC1 |= 0x00f0;
			if(vAt.x < fXMin) dwOC1 |= 0x000f;
			
			bPathThru = false;
			if(dwOC0 & dwOC1) bPathThru = false;
			else if(dwOC0 == 0 && dwOC1 == 0) bPathThru = true;
			else if((dwOC0 == 0 && dwOC1 != 0) || (dwOC0 != 0 && dwOC1 == 0)) bPathThru = true;
			else if((dwOC0 & dwOC1) == 0)
			{
				float fXCross = vFrom.x + (fZMax - vFrom.z) * (vAt.x - vFrom.x) / (vAt.z - vFrom.z);
				if(fXCross < fXMin) bPathThru = false;
				else bPathThru = true;
			}

			if(false == bPathThru) continue;

			int nX = x / CELL_MAIN_DEVIDE;
			int nZ = z / CELL_MAIN_DEVIDE;
			if(nX < 0 || nX >= MAX_CELL_MAIN || nZ < 0 && nZ >= MAX_CELL_MAIN) continue;
			if(NULL == m_pCells[nX][nZ]) continue;

			int nXSub = x%CELL_MAIN_DEVIDE;
			int nZSub = z%CELL_MAIN_DEVIDE;

			if(nXSub<0 || nXSub>=(MAX_CELL_MAIN%CELL_MAIN_DEVIDE) || nZSub<0 && nZSub>=(MAX_CELL_MAIN%CELL_MAIN_DEVIDE)) continue;

			ppSubCells[iSubCellCount] = &(m_pCells[nX][nZ]->SubCells[nXSub][nZSub]);
			iSubCellCount++;

			if(iSubCellCount >= iMaxSubCell) return iMaxSubCell;
		}
	}

	return iSubCellCount;
}

float CN3ShapeMgr::GetHeightNearstPos(const __Vector3 &vPos, float fDist, __Vector3* pvNormal)
{
	__CellSub* pCell = this->SubCell(vPos.x, vPos.z);
	if(NULL == pCell || pCell->nCCPolyCount <= 0) return -FLT_MAX;

	__Vector3 vPosV = vPos; vPosV.y = 5000.0f;
	__Vector3 vDir(0,-1, 0);
	__Vector3 vColTmp(0,0,0);

	int nIndex0, nIndex1, nIndex2;
	float fT, fU, fV;
	float fNearst = FLT_MAX, fMinTmp = 0, fHeight = -FLT_MAX;

	for ( int i = 0; i < pCell->nCCPolyCount; i++ )
	{
		nIndex0 = pCell->pdwCCVertIndices[i*3];
		nIndex1 = pCell->pdwCCVertIndices[i*3+1];
		nIndex2 = pCell->pdwCCVertIndices[i*3+2];
		
		if(true == ::_IntersectTriangle(vPosV, vDir, m_pvCollisions[nIndex0], m_pvCollisions[nIndex1], m_pvCollisions[nIndex2], fT, fU, fV, &vColTmp))
		{
			fMinTmp = (vColTmp - vPos).Magnitude();
			if(fMinTmp < fNearst)
			{
				fNearst = fMinTmp;
				fHeight = vColTmp.y;

				if(pvNormal)
				{
					pvNormal->Cross(m_pvCollisions[nIndex1] - m_pvCollisions[nIndex0], m_pvCollisions[nIndex2] - m_pvCollisions[nIndex0]);
					pvNormal->Normalize();
				}
			}
		}
	}

	return fHeight;
}

float CN3ShapeMgr::GetHeight(float fX, float fZ, __Vector3* pvNormal)
{
	__CellSub* pCell = this->SubCell(fX, fZ);
	if(NULL == pCell || pCell->nCCPolyCount <= 0) return -FLT_MAX;

	__Vector3 vPosV(fX, 5000.0f, fZ);
	__Vector3 vDir(0,-1, 0);
	__Vector3 vColTmp(0,0,0);

	int nIndex0, nIndex1, nIndex2;
	float fT, fU, fV;
	float fMaxTmp = -FLT_MAX;;

	for ( int i = 0; i < pCell->nCCPolyCount; i++ )
	{
		nIndex0 = pCell->pdwCCVertIndices[i*3];
		nIndex1 = pCell->pdwCCVertIndices[i*3+1];
		nIndex2 = pCell->pdwCCVertIndices[i*3+2];
		
		if(true == ::_IntersectTriangle(vPosV, vDir, m_pvCollisions[nIndex0], m_pvCollisions[nIndex1], m_pvCollisions[nIndex2], fT, fU, fV, &vColTmp))
		{
			if(vColTmp.y > fMaxTmp)
			{
				fMaxTmp = vColTmp.y;
				if(pvNormal)
				{
					pvNormal->Cross(m_pvCollisions[nIndex1] - m_pvCollisions[nIndex0], m_pvCollisions[nIndex2] - m_pvCollisions[nIndex0]);
					pvNormal->Normalize();
				}
			}
		}
	}

	return fMaxTmp;
}

void CN3ShapeMgr::SubCell(const __Vector3& vPos, __CellSub** ppSubCell)
{
	int x = (int)(vPos.x / CELL_MAIN_SIZE);
	int z = (int)(vPos.z / CELL_MAIN_SIZE);
	
	__ASSERT(x >= 0 && x < MAX_CELL_MAIN && z >= 0 && z < MAX_CELL_MAIN, "Invalid cell number");
	if(x < 0 || x >= MAX_CELL_MAIN || z < 0 || z >= MAX_CELL_MAIN) return;

	int xx = (((int)vPos.x)%CELL_MAIN_SIZE)/CELL_SUB_SIZE;
	int zz = (((int)vPos.z)%CELL_MAIN_SIZE)/CELL_SUB_SIZE;

	for ( int i = 0; i < 9; i++ )
	{
		switch( i )
		{
			case 0:
				if ( m_pCells[x][z] != NULL )
					ppSubCell[i] = &(m_pCells[x][z]->SubCells[xx][zz]);
				else
					ppSubCell[i] = NULL;
				break;

			case 1:
				if ( (x == 0) && (xx == 0) )
				{
					ppSubCell[i] = NULL;
					break;
				}

				if ( (x != 0) && (xx == 0) )
				{
					if ( m_pCells[x-1][z] != NULL )
						ppSubCell[i] = &(m_pCells[x-1][z]->SubCells[CELL_MAIN_DEVIDE-1][zz]);
					else
						ppSubCell[i] = NULL;
					break;
				}

				if ( m_pCells[x][z] != NULL )
					ppSubCell[i] = &(m_pCells[x][z]->SubCells[xx-1][zz]);
				else
					ppSubCell[i] = NULL;
				break;

			case 2:
				if ( (x == 0) && (xx == 0) )
				{
					ppSubCell[i] = NULL;
					break;
				}

				if ( (z == (CELL_MAIN_SIZE-1)) && ( zz == (CELL_MAIN_DEVIDE-1) ) )
				{
					ppSubCell[i] = NULL;
					break;
				}

				if ( (x != 0) && (xx == 0) )
				{
					if ( (z != (MAX_CELL_MAIN-1)) && ( zz == (CELL_MAIN_DEVIDE-1)) )
						if ( m_pCells[x-1][z+1] != NULL )
							ppSubCell[i] = &(m_pCells[x-1][z+1]->SubCells[CELL_MAIN_DEVIDE-1][0]);
						else
							ppSubCell[i] = NULL;
					else
						if ( m_pCells[x-1][z] != NULL )
							ppSubCell[i] = &(m_pCells[x-1][z]->SubCells[CELL_MAIN_DEVIDE-1][zz+1]);
						else
							ppSubCell[i] = NULL;
					break;
				}

				if ( (z != (MAX_CELL_MAIN-1)) && (zz == (CELL_MAIN_DEVIDE-1) ) )
				{
					if ( (x != 0) && (xx == 0) )
						if ( m_pCells[x-1][z+1] != NULL )
							ppSubCell[i] = &(m_pCells[x-1][z+1]->SubCells[CELL_MAIN_DEVIDE-1][0]);	
						else
							ppSubCell[i] = NULL;
					else
						if ( m_pCells[x][z+1] != NULL )
							ppSubCell[i] = &(m_pCells[x][z+1]->SubCells[xx-1][0]);	
						else
							ppSubCell[i] = NULL;
					break;
				}
							
				if ( m_pCells[x][z] != NULL )
					ppSubCell[i] = &(m_pCells[x][z]->SubCells[xx-1][zz+1]);						
				else
					ppSubCell[i] = NULL;					
					break;

			case 3:
				if ( (z == (MAX_CELL_MAIN-1)) && (zz == (CELL_MAIN_DEVIDE-1)) )
				{
					ppSubCell[i] = NULL;
					break;
				}

				if ( (z != (MAX_CELL_MAIN-1)) && (zz == (CELL_MAIN_DEVIDE-1)) )
				{
					if ( m_pCells[x-1][z] != NULL )
						ppSubCell[i] = &(m_pCells[x-1][z]->SubCells[xx][0]);
					else
						ppSubCell[i] = NULL;
					break;
				}

				if ( m_pCells[x][z] != NULL )
					ppSubCell[i] = &(m_pCells[x][z]->SubCells[xx][zz+1]);
				else
					ppSubCell[i] = NULL;					
				break;

			case 4:
				if ( (x == (MAX_CELL_MAIN-1)) && (xx == (CELL_MAIN_DEVIDE-1)) )
				{
					ppSubCell[i] = NULL;
					break;
				}

				if ( (z == (MAX_CELL_MAIN-1)) && ( zz == (CELL_MAIN_DEVIDE-1)) )
				{
					ppSubCell[i] = NULL;
					break;
				}

				if ( (x != (MAX_CELL_MAIN-1)) && (xx == (CELL_MAIN_DEVIDE-1)) )
				{
					if ( (z != (MAX_CELL_MAIN-1)) && ( zz == (CELL_MAIN_DEVIDE-1)) )
						if ( m_pCells[x+1][z+1] != NULL )
							ppSubCell[i] = &(m_pCells[x+1][z+1]->SubCells[0][0]);
						else
							ppSubCell[i] = NULL;
					else
						if ( m_pCells[x+1][z] != NULL )
							ppSubCell[i] = &(m_pCells[x+1][z]->SubCells[0][zz+1]);
						else
							ppSubCell[i] = NULL;
					break;
				}

				if ( (z != (MAX_CELL_MAIN-1)) && (zz == (CELL_MAIN_DEVIDE-1)) )
				{
					if ( (x != (MAX_CELL_MAIN-1)) && (xx == (CELL_MAIN_DEVIDE-1)) )
						if ( m_pCells[x+1][z+1] != NULL )
							ppSubCell[i] = &(m_pCells[x+1][z+1]->SubCells[0][0]);	
						else
							ppSubCell[i] = NULL;
					else
						if ( m_pCells[x][z+1] != NULL )
							ppSubCell[i] = &(m_pCells[x][z+1]->SubCells[xx+1][0]);	
						else
							ppSubCell[i] = NULL;
					break;
				}

				if ( m_pCells[x][z] != NULL )								
					ppSubCell[i] = &(m_pCells[x][z]->SubCells[xx+1][zz+1]);						
				else
					ppSubCell[i] = NULL;					
				break;

			case 5:
				if ( (x == (MAX_CELL_MAIN-1)) && (xx == (CELL_MAIN_DEVIDE-1)) )
				{
					ppSubCell[i] = NULL;
					break;
				}

				if ( (x != (MAX_CELL_MAIN-1)) && (xx == (CELL_MAIN_DEVIDE-1)) )
				{
					if ( m_pCells[x+1][z] != NULL )
						ppSubCell[i] = &(m_pCells[x+1][z]->SubCells[0][zz]);
					else
						ppSubCell[i] = NULL;
					break;
				}

				if ( m_pCells[x][z] != NULL )								
					ppSubCell[i] = &(m_pCells[x][z]->SubCells[xx+1][zz]);
				else
					ppSubCell[i] = NULL;					
				break;

			case 6:
				if ( (x == (MAX_CELL_MAIN-1)) && (xx == (CELL_MAIN_DEVIDE-1)) )
				{
					ppSubCell[i] = NULL;
					break;
				}

				if ( (z == 0) && (zz == 0) )
				{
					ppSubCell[i] = NULL;
					break;
				}

				if ( (x != (MAX_CELL_MAIN-1)) && (xx == (CELL_MAIN_DEVIDE-1)) )			
				{
					if ( (z != 0) && (zz == 0) )
						if ( m_pCells[x+1][z-1] != NULL )								
							ppSubCell[i] = &(m_pCells[x+1][z-1]->SubCells[0][CELL_MAIN_DEVIDE-1]);
						else
							ppSubCell[i] = NULL;
					else
						if ( m_pCells[x+1][z] != NULL )								
							ppSubCell[i] = &(m_pCells[x+1][z]->SubCells[0][zz-1]);
						else
							ppSubCell[i] = NULL;
					break;
				}

				if ( (z != 0) && (zz == 0) )
				{
					if ( (x != (CELL_MAIN_SIZE-1)) && (xx == (CELL_MAIN_DEVIDE-1) ) )
						if ( m_pCells[x+1][z-1] != NULL )								
							ppSubCell[i] = &(m_pCells[x+1][z-1]->SubCells[0][CELL_MAIN_DEVIDE-1]);
						else
							ppSubCell[i] = NULL;
					else
						if ( m_pCells[x][z-1] != NULL )								
							ppSubCell[i] = &(m_pCells[x][z-1]->SubCells[xx+1][CELL_MAIN_DEVIDE-1]);	
						else
							ppSubCell[i] = NULL;
					break;
				}
							
				if ( m_pCells[x][z] != NULL )								
					ppSubCell[i] = &(m_pCells[x][z]->SubCells[xx+1][zz-1]);						
				else
					ppSubCell[i] = NULL;
				break;

			case 7:
				if ( (z == 0) && (zz == 0) )	
				{
					ppSubCell[i] = NULL;
					break;
				}

				if ( (z != 0) && (zz == 0) )
				{
					if ( m_pCells[x][z-1] != NULL )								
						ppSubCell[i] = &(m_pCells[x][z-1]->SubCells[xx][CELL_MAIN_DEVIDE-1]);
					else
						ppSubCell[i] = NULL;					
					break;
				}

				if ( m_pCells[x][z] != NULL )								
					ppSubCell[i] = &(m_pCells[x][z]->SubCells[xx][zz-1]);
				else
					ppSubCell[i] = NULL;					
				break;

			case 8:
				if ( (x == 0) && (xx == 0) )
				{
					ppSubCell[i] = NULL;
					break;
				}

				if ( (z == 0) && (zz == 0) )
				{
					ppSubCell[i] = NULL;
					break;
				}

				if ( (x != 0) && (xx == 0) )
				{
					if ( (z != 0) && (zz == 0) )
						if ( m_pCells[x-1][z-1] != NULL )								
							ppSubCell[i] = &(m_pCells[x-1][z-1]->SubCells[CELL_MAIN_DEVIDE-1][CELL_MAIN_DEVIDE-1]);
						else
							ppSubCell[i] = NULL;
					else
						if ( m_pCells[x-1][z] != NULL )								
							ppSubCell[i] = &(m_pCells[x-1][z]->SubCells[CELL_MAIN_DEVIDE-1][zz-1]);
						else
							ppSubCell[i] = NULL;
					break;
				}

				if ( (z != 0) && (zz == 0) )
				{
					if ( (x != 0) && (xx == 0) )
						if ( m_pCells[x-1][z-1] != NULL )								
							ppSubCell[i] = &(m_pCells[x-1][z-1]->SubCells[CELL_MAIN_DEVIDE-1][CELL_MAIN_DEVIDE-1]);
						else
							ppSubCell[i] = NULL;
					else
						if ( m_pCells[x][z-1] != NULL )								
							ppSubCell[i] = &(m_pCells[x][z-1]->SubCells[xx-1][CELL_MAIN_DEVIDE-1]);	
						else
							ppSubCell[i] = NULL;
					break;
				}
							
				if ( m_pCells[x][z] != NULL )								
					ppSubCell[i] = &(m_pCells[x][z]->SubCells[xx-1][zz-1]);						
				else
					ppSubCell[i] = NULL;
				break;
		}
	}
}
