#include "StdAfxBase.h"
#include "N3Shape.h"

CN3SPart::CN3SPart()
{
	m_dwType |= OBJ_SHAPE_PART;

	m_vPivot.Set(0,0,0);
	m_Matrix.Identity();
	m_bOutOfCameraRange = TRUE;
	m_Mtl.Init();
	m_fTexFPS = 10.0f;
	m_fTexIndex = 0;

	m_fTimeToSetWind = 0;
	m_fWindFactorCur = 0;
	m_fWindFactorToReach = 0;
}

CN3SPart::~CN3SPart()
{
	int iTC = (int)m_TexRefs.size();
	for(int i = 0; i < iTC; i++) s_MngTex.Delete(&m_TexRefs[i]);
}

void CN3SPart::Release()
{
	m_vPivot.Set(0,0,0);
	m_Matrix.Identity();
	m_bOutOfCameraRange = TRUE;
	m_Mtl.Init();
	m_fTexFPS = 10.0f;
	m_fTexIndex = 0;

	m_fTimeToSetWind = 0;
	m_fWindFactorCur = 0;
	m_fWindFactorToReach = 0;

	int iTC = (int)m_TexRefs.size();
	for(int i = 0; i < iTC; i++) s_MngTex.Delete(&m_TexRefs[i]);
	m_TexRefs.clear();
	m_PMInst.Release();
}

void CN3SPart::MeshSet(const std::string& szFN)
{
	m_PMInst.Create(szFN);
}

void CN3SPart::TexAlloc(int nCount)
{
	if(nCount <= 0) return;

	int iTC = (int)m_TexRefs.size();
	for(int i = 0; i < iTC; i++) s_MngTex.Delete(&m_TexRefs[i]);
	m_TexRefs.clear();

	m_TexRefs.assign(nCount, NULL);
}

void CN3SPart::Tick(const __Matrix44& mtxParent, const __Quaternion& qRot, float fScale)
{
	CN3PMesh* pPMesh = m_PMInst.GetMesh();
	if(NULL == pPMesh) return;

	m_bOutOfCameraRange = FALSE;

	__Vector3 vCenter = (this->Min() + this->Max()) * 0.5f;
	if(s_CameraData.IsOutOfFrustum(vCenter, this->Radius() * fScale))
	{
		m_bOutOfCameraRange = TRUE;
		return;
	}
	
	float fDist = (vCenter - s_CameraData.vEye).Magnitude();
	float fLOD = fDist * s_CameraData.fFOV / fScale;

	m_PMInst.SetLOD(fLOD);
	
	int iTC = (int)m_TexRefs.size();
	if(iTC > 1)
	{
		m_fTexIndex += CN3Base::s_fSecPerFrm * m_fTexFPS;
		if(m_fTexIndex >= iTC) m_fTexIndex -= (iTC * m_fTexIndex) / iTC;
	}

	if(m_Mtl.nRenderFlags & RF_BOARD_Y)
	{
		__Vector3 vPos = m_vPivot * mtxParent;
		__Vector3 vDir = s_CameraData.vEye - vPos;
		if( vDir.x > 0.0f ) m_Matrix.RotationY(-atanf(vDir.z/vDir.x) - (D3DX_PI * 0.5f));
		else m_Matrix.RotationY(-atanf(vDir.z/vDir.x) + (D3DX_PI * 0.5f));

		float fAngle;
		qRot.AxisAngle(vDir, fAngle);
		if(fAngle != 0)
		{
			__Quaternion qRotI;
			qRotI.RotationAxis(vDir, -fAngle);
			m_Matrix *= qRotI;
		}

		m_Matrix *= mtxParent;
		m_Matrix.PosSet(vPos);
	}

	if(m_Mtl.nRenderFlags & RF_WINDY)
	{
		m_fTimeToSetWind -= CN3Base::s_fSecPerFrm;

		if(m_fTimeToSetWind <= 0)
		{
			m_fWindFactorToReach = (rand()%100)/100.0f;
			m_fTimeToSetWind = 3.0f * ((rand()%100)/100.0f);
		}
		else if(m_fWindFactorToReach != m_fWindFactorCur)
		{
			float fFactor = s_fSecPerFrm * T_Abs(m_fWindFactorToReach - m_fWindFactorCur);

			if(m_fWindFactorCur < m_fWindFactorToReach) m_fWindFactorCur += fFactor;
			if(m_fWindFactorCur > m_fWindFactorToReach) m_fWindFactorCur -= fFactor;

			if(T_Abs(m_fWindFactorToReach - m_fWindFactorCur) < fFactor) m_fWindFactorCur = m_fWindFactorToReach;
			
			__Vector3 vPos = m_vPivot * mtxParent;
			m_Matrix.Rotation(__Vector3(0.05f, 0.02f, 0.05f) * m_fWindFactorCur);
			m_Matrix *= mtxParent;
			m_Matrix.PosSet(vPos);
		}
	}
}

void CN3SPart::Render()
{
	if(m_bOutOfCameraRange || m_PMInst.GetNumVertices() <= 0) return;

#ifdef _DEBUG
	CN3Base::s_RenderInfo.nShape_Part++;
#endif

	ID3D11ShaderResourceView* pSRV = nullptr;
	int iTC = (int)m_TexRefs.size();
	if(iTC > 0)
	{
		int iTexIndex = (int)m_fTexIndex;
		if(iTexIndex >= 0 && iTexIndex < iTC && m_TexRefs[iTexIndex]) 
			pSRV = m_TexRefs[iTexIndex]->GetShaderResourceView();
	}

	if(m_Mtl.nRenderFlags & RF_ALPHABLENDING)
	{
		__AlphaPrimitive* pAP = s_AlphaMgr.Add();
		if(pAP)
		{
			pAP->bUseVB = FALSE;
			pAP->dwBlendDest = m_Mtl.dwDestBlend;
			pAP->dwBlendSrc = m_Mtl.dwSrcBlend;
			pAP->fCameraDistance = (s_CameraData.vEye - m_Matrix.Pos()).Magnitude();
			pAP->lpSRV = pSRV;
			pAP->nPrimitiveCount = m_PMInst.GetNumIndices() / 3;
			pAP->nRenderFlags = m_Mtl.nRenderFlags;
			pAP->nVertexCount = m_PMInst.GetNumVertices();
			pAP->MtxWorld = m_Matrix;
			pAP->pVertices = m_PMInst.GetVertices();
			pAP->pwIndices = m_PMInst.GetIndices();
		}
		return;
	}

#ifdef _DEBUG
	CN3Base::s_RenderInfo.nShape_Polygon += m_PMInst.GetNumIndices() / 3;
#endif

	if(m_Mtl.nRenderFlags & RF_NOTUSEFOG)
	{
	}
	if(m_Mtl.nRenderFlags & RF_DOUBLESIDED)
	{
		s_RenderStateMgr.SetRasterizerState("NoCull");
	}

	if(pSRV)
		s_lpD3DDevContext->PSSetShaderResources(0, 1, &pSRV);

	m_PMInst.Render();

	if((m_Mtl.nRenderFlags & RF_DOUBLESIDED))
	{
		s_RenderStateMgr.SetRasterizerState("Default");
	}
}

#ifdef _N3TOOL
void CN3SPart::RenderSelected(bool bWireFrame)
{
	if(m_bOutOfCameraRange || m_PMInst.GetNumVertices() <= 0) return;

#ifdef _DEBUG
	CN3Base::s_RenderInfo.nShape_Part++;
	CN3Base::s_RenderInfo.nShape_Polygon += m_PMInst.GetNumIndices() / 3;
#endif

	ID3D11ShaderResourceView* pSRV = nullptr;
	int iTC = (int)m_TexRefs.size();
	if(iTC > 0)
	{
		int iTexIndex = (int)m_fTexIndex;
		if(iTexIndex >= 0 && iTexIndex < iTC && m_TexRefs[iTexIndex]) 
			pSRV = m_TexRefs[iTexIndex]->GetShaderResourceView();
	}

	if(pSRV)
		s_lpD3DDevContext->PSSetShaderResources(0, 1, &pSRV);

	if(bWireFrame)
	{
		__Vector3 vLines[4];
		
		int nFC = m_PMInst.GetNumIndices() / 3;
		uint16_t* pwIndices = m_PMInst.GetIndices();
		__VertexT1* pVs = m_PMInst.GetVertices();

		for(int i = 0; i < nFC; i++)
		{
			vLines[0] = pVs[pwIndices[i*3+0]];
			vLines[1] = pVs[pwIndices[i*3+1]];
			vLines[2] = pVs[pwIndices[i*3+2]];
			vLines[3] = vLines[0];
			CN3Base::RenderLines(vLines, 3, 0xff00ff00);
		}
	}
	else m_PMInst.Render();
}
#endif

#ifdef _N3TOOL
void CN3SPart::RenderAxis()
{
	float fRadius = 1.0f;
	if(m_PMInst.GetMesh()) fRadius = m_PMInst.GetMesh()->Radius();
	static CN3Transform TTmp;
	TTmp.m_Matrix = m_Matrix;
	TTmp.Render(&m_Matrix, fRadius * 1.5f);
}
#endif

bool CN3SPart::Load(HANDLE hFile)
{
	DWORD dwRWC;
	int nL = 0;
	char szFN[256];

	ReadFile(hFile, &m_vPivot, sizeof(__Vector3), &dwRWC, NULL);

	ReadFile(hFile, &nL, 4, &dwRWC, NULL);
	ReadFile(hFile, szFN, nL, &dwRWC, NULL); szFN[nL] = NULL;
	this->MeshSet(szFN);

	ReadFile(hFile, &m_Mtl, sizeof(__Material), &dwRWC, NULL);

	int iTC = 0;
	ReadFile(hFile, &iTC, 4, &dwRWC, NULL);
	ReadFile(hFile, &m_fTexFPS, 4, &dwRWC, NULL);
	m_TexRefs.clear();
	this->TexAlloc(iTC);
	for(int j = 0; j < iTC; j++)
	{
		ReadFile(hFile, &nL, 4, &dwRWC, NULL);
		if(nL > 0)
		{
			ReadFile(hFile, szFN, nL, &dwRWC, NULL); szFN[nL] = NULL;
			m_TexRefs[j] = s_MngTex.Get(szFN, true, s_Options.iTexLOD_Shape);
		}
	}

	return true;
}

#ifdef _N3TOOL
bool CN3SPart::Save(HANDLE hFile)
{
	DWORD dwRWC;

	WriteFile(hFile, &m_vPivot, sizeof(__Vector3), &dwRWC, NULL);

	CN3PMesh* pPMesh = m_PMInst.GetMesh();
	__ASSERT(pPMesh, "Progressive mesh pointer is NULL!");
	int nL = 0;
	if (pPMesh) nL = (int)pPMesh->FileName().size();

	WriteFile(hFile, &nL, 4, &dwRWC, NULL);
	if(nL > 0)
	{
		WriteFile(hFile, pPMesh->FileName().c_str(), nL, &dwRWC, NULL);
	}

	WriteFile(hFile, &m_Mtl, sizeof(__Material), &dwRWC, NULL);

	int iTC = (int)m_TexRefs.size();
	WriteFile(hFile, &iTC, 4, &dwRWC, NULL);
	WriteFile(hFile, &m_fTexFPS, 4, &dwRWC, NULL);
	for(int j = 0; j < iTC; j++)
	{
		if(m_TexRefs[j]) nL = (int)m_TexRefs[j]->FileName().size();
		else nL = 0;

		WriteFile(hFile, &nL, 4, &dwRWC, NULL);
		if(nL > 0)
		{
			WriteFile(hFile, m_TexRefs[j]->FileName().c_str(), nL, &dwRWC, NULL);
		}
	}

	return true;
}
#endif

void CN3SPart::PartialRender(int iCount, uint16_t* pIndices)
{
	if(m_bOutOfCameraRange || m_PMInst.GetNumVertices() <= 0) return;

#ifdef _DEBUG
	CN3Base::s_RenderInfo.nShape_Part++;
#endif

	ID3D11ShaderResourceView* pSRV = nullptr;
	int iTC = (int)m_TexRefs.size();
	if(iTC > 0)
	{
		int iTexIndex = (int)m_fTexIndex;
		if(iTexIndex >= 0 && iTexIndex < iTC && m_TexRefs[iTexIndex]) 
			pSRV = m_TexRefs[iTexIndex]->GetShaderResourceView();
	}

	if(m_Mtl.nRenderFlags & RF_ALPHABLENDING)
	{
		__AlphaPrimitive* pAP = s_AlphaMgr.Add();
		if(pAP)
		{
			pAP->bUseVB = FALSE;
			pAP->dwBlendDest = m_Mtl.dwDestBlend;
			pAP->dwBlendSrc = m_Mtl.dwSrcBlend;
			pAP->fCameraDistance = (s_CameraData.vEye - m_Matrix.Pos()).Magnitude();
			pAP->lpSRV = pSRV;
			pAP->nPrimitiveCount = m_PMInst.GetNumIndices() / 3;
			pAP->nRenderFlags = m_Mtl.nRenderFlags;
			pAP->nVertexCount = m_PMInst.GetNumVertices();
			pAP->MtxWorld = m_Matrix;
			pAP->pVertices = m_PMInst.GetVertices();
			pAP->pwIndices = m_PMInst.GetIndices();
		}
		return;
	}

#ifdef _DEBUG
	CN3Base::s_RenderInfo.nShape_Polygon += m_PMInst.GetNumIndices() / 3;
#endif

	if(m_Mtl.nRenderFlags & RF_NOTUSEFOG)
	{
	}
	if(m_Mtl.nRenderFlags & RF_DOUBLESIDED)
	{
		s_RenderStateMgr.SetRasterizerState("NoCull");
	}

	if(pSRV)
		s_lpD3DDevContext->PSSetShaderResources(0, 1, &pSRV);

	m_PMInst.PartialRender(iCount, pIndices);

	if((m_Mtl.nRenderFlags & RF_DOUBLESIDED))
	{
		s_RenderStateMgr.SetRasterizerState("Default");
	}
}

CN3Shape::CN3Shape()
{
	m_dwType |= OBJ_SHAPE;

	m_bDontRender = false;
	m_bVisible = true;

	m_iBelong = 0;
	m_iEventID = 0;
	m_iEventType = 0;
	m_iNPC_ID = 0;
	m_iNPC_Status = 0;
}

CN3Shape::~CN3Shape()
{
	int iPC = (int)m_Parts.size();
	for(int i = 0; i < iPC; i++) delete m_Parts[i];
	m_Parts.clear();
}

void CN3Shape::Release()
{
	m_bDontRender = false;
	m_bVisible = true;
	
	int iPC = (int)m_Parts.size();
	for(int i = 0; i < iPC; i++) delete m_Parts[i];
	m_Parts.clear();
	
	m_iBelong = 0;
	m_iEventID = 0;
	m_iEventType = 0;
	m_iNPC_ID = 0;
	m_iNPC_Status = 0;

	CN3TransformCollision::Release();
}

void CN3Shape::Tick(float fFrm)
{
	if(false == m_bVisible) return;

	float fScale = m_vScale.x;
	if(fScale < m_vScale.y) fScale = m_vScale.y;
	if(fScale < m_vScale.z) fScale = m_vScale.z;

	float fDist = (m_vPos - s_CameraData.vEye).Magnitude();
	if(fDist > s_CameraData.fFP + m_fRadius * fScale * 2.0f)
	{
		m_bDontRender = true;
		return;
	}

	__Vector3 vCenter = (this->Min() + this->Max()) * 0.5f;
	if(s_CameraData.IsOutOfFrustum(vCenter, this->Radius()))
	{
		m_bDontRender = true;
		return;
	}

	m_bDontRender = false;

	CN3TransformCollision::Tick(fFrm);

	int iPC = (int)m_Parts.size();
	for(int i = 0; i < iPC; i++)
	{
		if(NULL == m_Parts[i]) continue;
		m_Parts[i]->Tick(m_Matrix, m_qRot, fScale);
	}
}

void CN3Shape::Render()
{
	if(false == m_bVisible) return;
	if(true == m_bDontRender) return;

#ifdef _DEBUG
	CN3Base::s_RenderInfo.nShape++;
#endif

	int iPC = (int)m_Parts.size();
	for(int i = 0; i < iPC; i++)
	{
		if(NULL == m_Parts[i]) continue;
		m_Parts[i]->Render();
	}
}

#ifdef _N3TOOL
void CN3Shape::RenderSelected(bool bWireFrame)
{
	CN3Transform::Render(NULL, m_fRadius * 3.0f);

	int iPC = (int)m_Parts.size();
	for(int i = 0; i < iPC; i++)
	{
		m_Parts[i]->RenderSelected(bWireFrame);
	}
}
#endif

bool CN3Shape::Load(HANDLE hFile)
{
	CN3TransformCollision::Load(hFile);

	DWORD dwRWC = 0;
	
	int iPC = (int)m_Parts.size();
	for(int i = 0; i < iPC; i++) delete m_Parts[i];
	m_Parts.clear();

	ReadFile(hFile, &iPC, 4, &dwRWC, NULL);
	if(iPC > 0)
	{
		m_Parts.assign(iPC, NULL);
		for(int i = 0; i < iPC; i++)
		{
			m_Parts[i] = new CN3SPart();
			m_Parts[i]->Load(hFile);
			m_Parts[i]->ReCalcMatrix(m_Matrix);
		}
	}
		
	ReadFile(hFile, &m_iBelong, 4, &dwRWC, NULL);
	ReadFile(hFile, &m_iEventID, 4, &dwRWC, NULL);
	ReadFile(hFile, &m_iEventType, 4, &dwRWC, NULL);
	ReadFile(hFile, &m_iNPC_ID, 4, &dwRWC, NULL);
	ReadFile(hFile, &m_iNPC_Status, 4, &dwRWC, NULL);

	this->FindMinMax();

	return true;
}

bool CN3Shape::LoadTransformOnly(HANDLE hFile)
{
	return CN3Transform::Load(hFile);
}

#ifdef _N3TOOL
bool CN3Shape::Save(HANDLE hFile)
{
	CN3TransformCollision::Save(hFile);
	
	DWORD dwRWC = 0;
	
	int iPC = (int)m_Parts.size();
	WriteFile(hFile, &iPC, 4, &dwRWC, NULL);
	for(int i = 0; i < iPC; i++)
	{
		m_Parts[i]->Save(hFile);
	}

	WriteFile(hFile, &m_iBelong, 4, &dwRWC, NULL);
	WriteFile(hFile, &m_iEventID, 4, &dwRWC, NULL);
	WriteFile(hFile, &m_iEventType, 4, &dwRWC, NULL);
	WriteFile(hFile, &m_iNPC_ID, 4, &dwRWC, NULL);
	WriteFile(hFile, &m_iNPC_Status, 4, &dwRWC, NULL);

	return true;
}
#endif

void CN3Shape::PartDelete(size_t iIndex)
{
	if (iIndex >= m_Parts.size())
		return;

	auto it = m_Parts.begin();
	std::advance(it, iIndex);
	delete *it;
	m_Parts.erase(it);
}

#ifdef _N3TOOL
void CN3Shape::RenderSelected(int iPart, bool bWireFrame)
{
	if(iPart < 0 || iPart >= (int)m_Parts.size()) return;
	m_Parts[iPart]->RenderSelected(bWireFrame);
}

bool CN3Shape::IsPMeshProcessed()
{
	int iPC = (int)m_Parts.size();
	if(iPC <= 0) return false;

	for(int i = 0; i < iPC; i++)
	{
		CN3SPart* pPD = m_Parts[i];
		if(NULL == pPD || NULL == pPD->MeshInstance()) continue;

		if(false == pPD->MeshInstance()->IsLOD())
		{
			return false;
		}
	}

	return true;
}
#endif

void CN3Shape::ReCalcMatrix()
{
	CN3Transform::ReCalcMatrix();
	ReCalcPartMatrix();
}

void CN3Shape::ReCalcPartMatrix()
{
	int iPC = (int)m_Parts.size();
	for(int i = 0; i < iPC; i++)
	{
		m_Parts[i]->ReCalcMatrix(m_Matrix);
	}
}

void CN3Shape::FindMinMax()
{
	m_vMin.Zero();
	m_vMax.Zero();
	m_fRadius = 0;

	int iPC = (int)m_Parts.size();
	if(iPC <= 0) return;

	m_vMin.Set(FLT_MAX, FLT_MAX, FLT_MAX);
	m_vMax.Set(-FLT_MAX, -FLT_MAX, -FLT_MAX);
	__Vector3 vMinTmp(0,0,0);
	__Vector3 vMaxTmp(0,0,0);

	static __Matrix44 mtxWI;
	XMStoreFloat4x4(&mtxWI, XMMatrixInverse(nullptr, XMLoadFloat4x4(&m_Matrix)));
	for(int i = 0; i < iPC; i++)
	{
		vMinTmp = m_Parts[i]->Min() * mtxWI;
		vMaxTmp = m_Parts[i]->Max() * mtxWI;

		if(vMinTmp.x < m_vMin.x) m_vMin.x = vMinTmp.x;
		if(vMinTmp.y < m_vMin.y) m_vMin.y = vMinTmp.y;
		if(vMinTmp.z < m_vMin.z) m_vMin.z = vMinTmp.z;
		if(vMaxTmp.x > m_vMax.x) m_vMax.x = vMaxTmp.x;
		if(vMaxTmp.y > m_vMax.y) m_vMax.y = vMaxTmp.y;
		if(vMaxTmp.z > m_vMax.z) m_vMax.z = vMaxTmp.z;
	}

	m_fRadius = (m_vMax - m_vMin).Magnitude() * 0.5f;
}

int CN3Shape::CheckCollisionPrecisely(bool bIgnoreBoxCheck, int ixScreen, int iyScreen, __Vector3* pVCol, __Vector3* pVNormal)
{
	__Vector3 vTmp;

	vTmp.x =  ( ( ( 2.0f * ixScreen ) / (CN3Base::s_CameraData.vp.Width) ) - 1 ) / CN3Base::s_CameraData.mtxProjection._11;
	vTmp.y = -( ( ( 2.0f * iyScreen ) / (CN3Base::s_CameraData.vp.Height) ) - 1 ) / CN3Base::s_CameraData.mtxProjection._22;
	vTmp.z =  1.0f;

	__Matrix44* pMtxVI = &CN3Base::s_CameraData.mtxViewInverse;
	__Vector3 vPos, vDir;
	vDir.x  = vTmp.x * pMtxVI->_11 + vTmp.y * pMtxVI->_21 + vTmp.z * pMtxVI->_31;
	vDir.y  = vTmp.x * pMtxVI->_12 + vTmp.y * pMtxVI->_22 + vTmp.z * pMtxVI->_32;
	vDir.z  = vTmp.x * pMtxVI->_13 + vTmp.y * pMtxVI->_23 + vTmp.z * pMtxVI->_33;
	vPos = pMtxVI->Pos();

	return this->CheckCollisionPrecisely(bIgnoreBoxCheck, vPos, vDir, pVCol, pVNormal);
}

int CN3Shape::CheckCollisionPrecisely(bool bIgnoreBoxCheck, const __Vector3& vPos, const __Vector3& vDir, __Vector3* pVCol, __Vector3* pVNormal)
{
	if(false == bIgnoreBoxCheck && false == ::_CheckCollisionByBox(vPos, vDir, m_vMin * m_Matrix, m_vMax * m_Matrix)) return -1;

	__Vector3 vPos2 = vPos, vDir2 = vDir;
	int iPC = (int)m_Parts.size();
	for(int i = 0; i < iPC; i++)
	{
		CN3PMeshInstance* pPMI = m_Parts[i]->MeshInstance();
		if(NULL == pPMI) continue;

		__VertexT1* pVs = pPMI->GetVertices();
		uint16_t* pwIs = pPMI->GetIndices();
		int nIndexCount = pPMI->GetNumIndices();

		int nFC = nIndexCount / 3;
		if(nFC > 64 && false == ::_CheckCollisionByBox(vPos, vDir, m_Parts[i]->Min(), m_Parts[i]->Max())) continue;
		
		static __Matrix44 mtxWI;
		XMStoreFloat4x4(&mtxWI, XMMatrixInverse(nullptr, XMLoadFloat4x4(&(m_Parts[i]->m_Matrix))));

		vPos2 = vPos * mtxWI;
		mtxWI.PosSet(0,0,0);
		vDir2 = vDir * mtxWI;

		int nCI0, nCI1, nCI2;
		for(int j = 0; j < nFC; j++)
		{
			nCI0 = pwIs[j*3+0];
			nCI1 = pwIs[j*3+1];
			nCI2 = pwIs[j*3+2];

			if(false == ::_IntersectTriangle(vPos2, vDir2, pVs[nCI0], pVs[nCI1], pVs[nCI2])) continue;

			float fT, fU, fV;
			::_IntersectTriangle(vPos2, vDir2, pVs[nCI0], pVs[nCI1], pVs[nCI2], fT, fU, fV, pVCol);
			if(pVCol) (*pVCol) *= m_Parts[i]->m_Matrix; 
			if(pVNormal)
			{
				(*pVNormal).Cross(pVs[nCI1] - pVs[nCI0], pVs[nCI2] - pVs[nCI1]);
				(*pVNormal).Normalize();

				XMStoreFloat4x4(&mtxWI, XMMatrixInverse(nullptr, XMLoadFloat4x4(&(m_Parts[i]->m_Matrix))));
				mtxWI.PosSet(0,0,0);
				(*pVNormal) *= mtxWI;
			}
			return i;
		}
	}

	return -1;
}

bool CN3Shape::MakeCollisionMeshByParts()
{
	int iPC = (int)m_Parts.size();
	int iVC = 0, iIC = 0;
	for(int i = 0; i < iPC; i++)
	{
		CN3PMesh* pPMesh = m_Parts[i]->Mesh();
		if(NULL == pPMesh) continue;

		iVC += 8;
		iIC += 36;
	}

	if(iVC <= 0 || iIC <= 0) return false;

	CN3VMesh* pVMesh = new CN3VMesh();
	pVMesh->CreateVertices(iVC);
	pVMesh->CreateIndex(iIC);

	__Vector3* pVDest = pVMesh->Vertices();
	uint16_t* pwIDest = pVMesh->Indices();

	__Matrix44 mtxI;
	XMStoreFloat4x4(&mtxI, XMMatrixInverse(nullptr, XMLoadFloat4x4(&m_Matrix)));
	CN3VMesh VMTmp;

	iVC = 0; iIC = 0;
	for(int i = 0; i < iPC; i++)
	{
		CN3PMesh* pPMesh = m_Parts[i]->Mesh();
		if(NULL == pPMesh) continue;

		VMTmp.CreateCube(pPMesh->Min(), pPMesh->Max());

		__Vector3* pVSrc = VMTmp.Vertices();
		uint16_t* pwISrc = VMTmp.Indices();

		m_Parts[i]->Tick(m_Matrix, m_qRot, 1.0f);
		__Matrix44 mtxPart = m_Parts[i]->m_Matrix;
		mtxPart *= mtxI;
		for(int j = 0; j < 8; j++) pVDest[iVC+j] = pVSrc[j] * mtxPart;
		for(int j = 0; j < 36; j++) pwIDest[iIC+j] = pwISrc[j] + iVC;

		iVC += 8;
		iIC += 36;
	}

	if(iVC <= 0 || iIC <= 0)
	{
		delete pVMesh;
		return false;
	}

	int iCount = CN3Base::s_MngVMesh.Count();
	char szBuff[256];
	sprintf(szBuff, "%s_collision_%d.n3vmesh", m_szFileName.c_str(), iCount);

	pVMesh->FileNameSet(szBuff);
	CN3Base::s_MngVMesh.Delete(&m_pMeshCollision);
	CN3Base::s_MngVMesh.Add(pVMesh);
	m_pMeshCollision = s_MngVMesh.Get(pVMesh->FileName());

	this->FindMinMax();

	return true;
}

bool CN3Shape::MakeCollisionMeshByPartsDetail()
{
	int iPC = (int)m_Parts.size();
	int iMaxNumVertices = 0, iMaxNumIndices = 0;
	int iVC = 0, iIC = 0;
	for(int i = 0; i < iPC; i++)
	{
		CN3PMesh* pPMesh = m_Parts[i]->Mesh();
		CN3PMeshInstance* pPMI = m_Parts[i]->MeshInstance();
		if(NULL == pPMesh || NULL == pPMI) continue;

		iMaxNumVertices = pPMesh->GetMaxNumVertices();
		iMaxNumIndices = pPMesh->GetMaxNumIndices();

		iVC += iMaxNumVertices;
		iIC += iMaxNumIndices;
	}

	if(iVC <= 0 || iIC <= 0) return false;

	CN3VMesh* pVMesh = new CN3VMesh();
	pVMesh->CreateVertices(iVC);
	pVMesh->CreateIndex(iIC);

	__Vector3* pVDest = pVMesh->Vertices();
	uint16_t* pwIDest = pVMesh->Indices();

	__VertexT1* pVSrc = NULL;
	uint16_t* pwISrc = NULL;
	
	iVC = 0; iIC = 0;
	__Matrix44 mtxI;
	XMStoreFloat4x4(&mtxI, XMMatrixInverse(nullptr, XMLoadFloat4x4(&m_Matrix)));

	for(int i = 0; i < iPC; i++)
	{
		CN3PMesh* pPMesh = m_Parts[i]->Mesh();
		CN3PMeshInstance* pPMI = m_Parts[i]->MeshInstance();
		if(NULL == pPMesh || NULL == pPMI) continue;

		iMaxNumVertices = pPMesh->GetMaxNumVertices();
		iMaxNumIndices = pPMesh->GetMaxNumIndices();
		pPMI->SetLODByNumVertices(iMaxNumVertices);
		pVSrc = pPMesh->GetVertices();
		pwISrc = pPMI->GetIndices();
		if(NULL == pVSrc || NULL == pwISrc) continue;

		m_Parts[i]->Tick(m_Matrix, m_qRot, 1.0f);
		__Matrix44 mtxPart = m_Parts[i]->m_Matrix;
		mtxPart *= mtxI;
		for(int j = 0; j < iMaxNumVertices; j++) pVDest[iVC+j] = pVSrc[j] * mtxPart;
		for(int j = 0; j < iMaxNumIndices; j++) pwIDest[iIC+j] = pwISrc[j] + iVC;

		iVC += iMaxNumVertices;
		iIC += iMaxNumIndices;
	}

	if(iVC <= 0 || iIC <= 0)
	{
		delete pVMesh;
		return false;
	}

	int iCount = CN3Base::s_MngVMesh.Count();
	char szBuff[256];
	sprintf(szBuff, "%s_collision_%d.n3vmesh", m_szFileName.c_str(), iCount);

	pVMesh->FileNameSet(szBuff);
	CN3Base::s_MngVMesh.Delete(&m_pMeshCollision);
	CN3Base::s_MngVMesh.Add(pVMesh);
	m_pMeshCollision = s_MngVMesh.Get(pVMesh->FileName());

	this->FindMinMax();

	return true;
}

#ifdef _N3TOOL
void CN3Shape::MakeDefaultMaterial()
{
	__Material mtlBasic;
	mtlBasic.Init();

	int iPC = (int)m_Parts.size();
	for(int i = 0; i < iPC; i++)
	{
		memcpy(&(m_Parts[i]->m_Mtl), &mtlBasic, sizeof(_D3DMATERIAL9));
	}
}

void CN3Shape::RemoveRenderFlags(int nFlags)
{
	int iPC = (int)m_Parts.size();
	for(int i = 0; i < iPC; i++)
	{
		m_Parts[i]->m_Mtl.nRenderFlags &= (~nFlags);
	}
}

bool CN3Shape::SaveToSameFolder(const std::string& szFullPath)
{
	if(szFullPath.empty()) return false;
	
	std::string szPath = szFullPath;
	int i;
	for(i = (int)szFullPath.size() - 1; i >= 0; i--)
	{
		if('\\' == szPath[i] || '/' == szPath[i])
		{
			szPath = szPath.substr(0, i+1);
			break;
		}
	}

	char szDrive[_MAX_DRIVE], szDir[_MAX_DIR], szFName[_MAX_FNAME], szExt[_MAX_EXT];
	std::string szNameTmp, szOldFN;

	int iPC = (int)m_Parts.size();
	std::vector<std::string> OldPartFNs;
	std::vector<std::string> OldTexFNs;
	for(i = 0; i < iPC; i++)
	{
		szOldFN = m_Parts[i]->Mesh()->FileName();
		OldPartFNs.push_back(szOldFN);

		_splitpath(szOldFN.c_str(), szDrive, szDir, szFName, szExt);
		szNameTmp = szPath + szFName + szExt;
		m_Parts[i]->Mesh()->SaveToFile(szNameTmp);

		int iTC = m_Parts[i]->TexCount();
		for(int j = 0; j < iTC; j++)
		{
			CN3Texture* pTex = m_Parts[i]->Tex(j);

			szOldFN = pTex->FileName();
			OldTexFNs.push_back(szOldFN);

			_splitpath(szOldFN.c_str(), szDrive, szDir, szFName, szExt);
			szNameTmp = szPath + szFName + szExt;
			pTex->SaveToFile(szNameTmp);
		}
	}

	szOldFN = m_szFileName;
	_splitpath(m_szFileName.c_str(), szDrive, szDir, szFName, szExt);
	szNameTmp = szPath + szFName + szExt;
	this->SaveToFile(szNameTmp);
	m_szFileName = szOldFN;

	iPC = (int)m_Parts.size();
	int iSeq = 0;
	for(i = 0; i < iPC; i++)
	{
		m_Parts[i]->Mesh()->FileNameSet(OldPartFNs[i]);

		int iTC = m_Parts[i]->TexCount();
		for(int j = 0; j < iTC; j++)
		{
			m_Parts[i]->Tex(j)->FileNameSet(OldTexFNs[iSeq]);
			iSeq++;
		}
	}

	return true;
}

bool CN3Shape::SaveToSameFolderAndMore(const std::string& szFullPath, const std::string& szRelativePath)
{
	if(szFullPath.empty()) return false;
	
	std::string szPath = szFullPath;
	int i;
	for(i = (int)szFullPath.size() - 1; i >= 0; i--)
	{
		if('\\' == szPath[i] || '/' == szPath[i])
		{
			szPath = szPath.substr(0, i+1);
			break;
		}
	}

	char szDrive[_MAX_DRIVE], szDir[_MAX_DIR], szFName[_MAX_FNAME], szExt[_MAX_EXT];
	std::string szNameTmp, szOldFN;

	int iPC = (int)m_Parts.size();
	for(i = 0; i < iPC; i++)
	{
		szOldFN = m_Parts[i]->Mesh()->FileName();

		_splitpath(szOldFN.c_str(), szDrive, szDir, szFName, szExt);
		szNameTmp = szPath + szFName + szExt;
		m_Parts[i]->Mesh()->SaveToFile(szNameTmp);
		m_Parts[i]->Mesh()->FileNameSet(szRelativePath + szFName + szExt);

		int iTC = m_Parts[i]->TexCount();
		for(int j = 0; j < iTC; j++)
		{
			CN3Texture* pTex = m_Parts[i]->Tex(j);

			szOldFN = pTex->FileName();

			_splitpath(szOldFN.c_str(), szDrive, szDir, szFName, szExt);
			szNameTmp = szPath + szFName + szExt;
			pTex->SaveToFile(szNameTmp);
			pTex->FileNameSet(szRelativePath + szFName + szExt);
		}
	}

	_splitpath(m_szFileName.c_str(), szDrive, szDir, szFName, szExt);
	szNameTmp = szPath + szFName + szExt;
	this->SaveToFile(szNameTmp);
	m_szFileName = szRelativePath + szFName + szExt;

	if (CollisionMesh())
	{
		_splitpath(CollisionMesh()->FileName().c_str(), szDrive, szDir, szFName, szExt);
		szNameTmp = szPath + szFName + szExt;
		CollisionMesh()->SaveToFile(szNameTmp);
		szOldFN = szFName; szOldFN += szExt; 
		CollisionMesh()->FileNameSet(szRelativePath + szFName + szExt);	
	}

	return true;
}
#endif

void CN3Shape::SetMaxLOD()
{
	m_bDontRender = false;	

	for (auto itr = m_Parts.begin(); itr != m_Parts.end(); ++itr)
	{
		auto part = *itr;
		part->m_bOutOfCameraRange = FALSE;
		part->m_PMInst.SetLOD(0);
	}
}

__Matrix44 CN3Shape::GetPartMatrix(size_t iPartIndex)
{
	return m_Parts[iPartIndex]->m_Matrix;
}

void CN3Shape::PartialRender(size_t iPartIndex, int iCount, uint16_t* pIndices)
{
	if (iPartIndex >= m_Parts.size())
		return;

	m_Parts[iPartIndex]->PartialRender(iCount, pIndices);
}

int CN3Shape::GetIndexbufferCount(size_t iPartIndex)
{
	if (iPartIndex >= m_Parts.size())
		return 0;
	
	return m_Parts[iPartIndex]->MeshInstance()->GetNumIndices();
}

int CN3Shape::GetIndexByiOrder(size_t iPartIndex, int iOrder)
{
	return m_Parts[iPartIndex]->MeshInstance()->GetIndexByiOrder(iOrder);
}

__Vector3 CN3Shape::GetVertexByIndex(size_t iPartIndex, int iIndex)
{
	return m_Parts[iPartIndex]->MeshInstance()->GetVertexByIndex(iIndex);
}

int CN3Shape::GetColIndexbufferCount()
{
	if (CollisionMesh())
		if(CollisionMesh()->IndexCount())
			return CollisionMesh()->IndexCount();
		else
			return CollisionMesh()->VertexCount();
	else
		return -1;
}

int CN3Shape::GetColIndexByiOrder(int iOrder)
{
	return CollisionMesh()->GetColIndexByiOrder(iOrder);
}

__Vector3 CN3Shape::GetColVertexByIndex(int iIndex)
{
	return CollisionMesh()->GetColVertexByIndex(iIndex);
}

void CN3Shape::PartialColRender(int iCount, int* piIndices)
{
	CollisionMesh()->PartialColRender(iCount, piIndices);
}

void CN3Shape::PartialGetCollision(int iIndex, __Vector3& vec)
{
	CollisionMesh()->PartialGetCollision(iIndex, vec);
}
