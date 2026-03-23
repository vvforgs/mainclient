#include "StdAfxBase.h"
#include "N3PMeshInstance.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3PMeshInstance::CN3PMeshInstance()
{
	m_pPMesh = NULL;
	m_pIndices = NULL;
	m_iNumVertices = 0;
	m_iNumIndices  = 0;
	m_pCollapseUpTo = NULL;
}

CN3PMeshInstance::CN3PMeshInstance(CN3PMesh *pN3PMesh)
{
	m_pPMesh = NULL;

	m_pIndices = NULL;
	m_iNumVertices = 0;
	m_iNumIndices  = 0;
	m_pCollapseUpTo = NULL;

	CN3PMeshInstance::Create(pN3PMesh);
}

CN3PMeshInstance::CN3PMeshInstance(const std::string& szFN)
{
	m_pPMesh = NULL;

	m_pIndices = NULL;
	m_iNumVertices = 0;
	m_iNumIndices  = 0;
	m_pCollapseUpTo = NULL;

	this->Create(szFN);
}

CN3PMeshInstance::~CN3PMeshInstance()
{
	delete [] m_pIndices; m_pIndices = NULL;
	s_MngPMesh.Delete(&m_pPMesh);
}

void CN3PMeshInstance::Release()
{
	if (m_pIndices)	{ delete[] m_pIndices;m_pIndices = NULL;}

	s_MngPMesh.Delete(&m_pPMesh);
	m_pCollapseUpTo = NULL;
	m_iNumVertices = 0;
	m_iNumIndices = 0;
}

bool CN3PMeshInstance::Create(CN3PMesh* pN3PMesh)
{
	if(pN3PMesh == NULL)
	{
		CN3PMeshInstance::Release();
		return false;
	}

	m_pPMesh = pN3PMesh;
	m_szName = pN3PMesh->m_szName;

	int iMaxNumIndices = m_pPMesh->GetMaxNumIndices();
	if (iMaxNumIndices>0)
	{
		if(m_pIndices) delete [] m_pIndices; m_pIndices = NULL;
		m_pIndices = new uint16_t[m_pPMesh->m_iMaxNumIndices];
		__ASSERT(m_pIndices, "Failed to create index buffer");
		CopyMemory(m_pIndices, m_pPMesh->m_pIndices, m_pPMesh->m_iMaxNumIndices * sizeof(uint16_t));
	}

	m_iNumVertices = m_pPMesh->GetMinNumVertices();
	m_iNumIndices  = m_pPMesh->GetMinNumIndices();

	m_pCollapseUpTo = m_pPMesh->m_pCollapses;

	return true;
}

bool CN3PMeshInstance::Create(const std::string& szFN)
{
	if (m_pPMesh && m_pPMesh->FileName() == szFN) return true;
	this->Release();

	CN3PMesh* pN3PMesh = s_MngPMesh.Get(szFN);
	return this->Create(pN3PMesh);
}

void CN3PMeshInstance::SetLODByNumVertices(int iNumVertices)
{
	if(m_pCollapseUpTo == NULL) return;

	int iDiff = iNumVertices - m_iNumVertices;

	if(iDiff == 0)
	{
		return;
	}
	else if (iDiff > 0)
	{
		while(iNumVertices > m_iNumVertices)
		{
			if (m_pCollapseUpTo->NumVerticesToLose + m_iNumVertices > iNumVertices) break;
			if (SplitOne() == false) break;
		}
	}
	else if (iDiff < 0)
	{
		iDiff = -iDiff;
		while(iNumVertices < m_iNumVertices)
		{
			if (CollapseOne() == false) break;
		}
	}

	while(m_pCollapseUpTo->bShouldCollapse)
	{
		if (SplitOne() == false) break;
	}
}

void CN3PMeshInstance::SetLOD(float value)
{
#define _USE_LODCONTROL_VALUE
#ifdef _USE_LODCONTROL_VALUE
	if (m_pPMesh == NULL ) return;

	if (m_pPMesh->m_iLODCtrlValueCount == 0)
	{
		SetLODByNumVertices(0x7fffffff);
		return;
	}
	
	__ASSERT(m_pPMesh->m_pLODCtrlValues, "LOD control value is NULL!");

	CN3PMesh::__LODCtrlValue* pTmpLODCV = m_pPMesh->m_pLODCtrlValues + m_pPMesh->m_iLODCtrlValueCount-1;

	if (value < m_pPMesh->m_pLODCtrlValues[0].fDist)
	{
		SetLODByNumVertices(m_pPMesh->m_pLODCtrlValues[0].iNumVertices);
	}
	else if ( pTmpLODCV->fDist < value)
	{
		SetLODByNumVertices(pTmpLODCV->iNumVertices);
	}
	else
	{
		for (int i=1; i< m_pPMesh->m_iLODCtrlValueCount; ++i)
		{
			if (value < m_pPMesh->m_pLODCtrlValues[i].fDist)
			{
				CN3PMesh::__LODCtrlValue* pHiValue = m_pPMesh->m_pLODCtrlValues + i;
				CN3PMesh::__LODCtrlValue* pLowValue = pHiValue - 1;
				float fVertices = (pHiValue->iNumVertices - pLowValue->iNumVertices)*
									(value - pLowValue->fDist)/(pHiValue->fDist - pLowValue->fDist);
				SetLODByNumVertices(pLowValue->iNumVertices + (int)fVertices);
				break;
			}
		}
	}
#else
	if (m_pCollapseUpTo == NULL || m_pPMesh == NULL) return;

	const int iLODCtrlValueCount = 5;
	__PMLODCtrlValue LODCtrlValues[iLODCtrlValueCount];
	__PMLODCtrlValue* pTmpLODCV = &(LODCtrlValues[iLODCtrlValueCount-1]);

	int iMaxNumVertices = m_pPMesh->GetMaxNumVertices();
	int iMinNumVertices = m_pPMesh->GetMinNumVertices();
	int iDiff = iMaxNumVertices - iMinNumVertices;
	
	float fVolume = m_pPMesh->GetVolume();
	float fD = (sqrtf(fVolume)*3.0f) / (value * 1.0f);
	fD = 1.0f;
	if(fD > 1.0f) SetLODByNumVertices(iMaxNumVertices);
	else if(fD < 0.1f) SetLODByNumVertices(iMinNumVertices);
	else SetLODByNumVertices(iMinNumVertices + (int)(iDiff * fD));

#endif
}

bool CN3PMeshInstance::CollapseOne()
{
	if (m_pCollapseUpTo <= m_pPMesh->m_pCollapses) return false;

	m_pCollapseUpTo--;

	m_iNumIndices -= m_pCollapseUpTo->NumIndicesToLose;
	
	for (	int *i = m_pPMesh->m_pAllIndexChanges + m_pCollapseUpTo->iIndexChanges;
			i < m_pPMesh->m_pAllIndexChanges + m_pCollapseUpTo->iIndexChanges + m_pCollapseUpTo->NumIndicesToChange;
			i++)
	{
		m_pIndices[*i] = m_pCollapseUpTo->CollapseTo;
	}

	m_iNumVertices -= m_pCollapseUpTo->NumVerticesToLose;

	return true;
}

bool CN3PMeshInstance::SplitOne()
{
	if (m_pCollapseUpTo >= m_pPMesh->m_pCollapses + m_pPMesh->m_iNumCollapses) return false;

	m_iNumIndices  += m_pCollapseUpTo->NumIndicesToLose;
	m_iNumVertices += m_pCollapseUpTo->NumVerticesToLose;

	if(m_pPMesh->m_pAllIndexChanges)
	{
		for (	int *i = m_pPMesh->m_pAllIndexChanges + m_pCollapseUpTo->iIndexChanges;
				i < m_pPMesh->m_pAllIndexChanges + m_pCollapseUpTo->iIndexChanges + m_pCollapseUpTo->NumIndicesToChange;
				i++)
		{
			m_pIndices[*i] = m_iNumVertices - 1;
		}
	}

	m_pCollapseUpTo++;
	return true;
}

void CN3PMeshInstance::Render()
{
	if (m_pPMesh == NULL) return;
	s_RenderStateMgr.SetInputLayout(FVF_VNT1);

	const int iPCToRender = 1000;

	if(m_iNumIndices > 3)
	{
		int iPC = m_iNumIndices / 3;

		int iLC = iPC / iPCToRender;
		int i;
		for (i=0; i<iLC; ++i)
		{
			s_RenderStateMgr.DrawIndexedPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST, 0, m_iNumVertices, iPCToRender, m_pIndices + i*iPCToRender*3, DXGI_FORMAT_R16_UINT, m_pPMesh->m_pVertices, sizeof(__VertexT1));
		}

		int iRPC = iPC%iPCToRender;
		if(iRPC > 0) s_RenderStateMgr.DrawIndexedPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST, 0, m_iNumVertices, iRPC, m_pIndices + i*iPCToRender*3, DXGI_FORMAT_R16_UINT, m_pPMesh->m_pVertices, sizeof(__VertexT1));
	}
}

void CN3PMeshInstance::RenderTwoUV()
{
	if(NULL == m_pPMesh) return;
	if(NULL == m_pPMesh->GetVertices2())
	{
		m_pPMesh->GenerateSecondUV();
	}
	if(NULL == m_pPMesh->GetVertices2()) return;
	
	s_RenderStateMgr.SetInputLayout(FVF_VNT2);

	const int iPCToRender = 1000;

	if(m_iNumIndices > 3)
	{
		int iPC = m_iNumIndices / 3;

		int iLC = iPC / iPCToRender;
		int i;
		for (i=0; i<iLC; ++i)
		{
			s_RenderStateMgr.DrawIndexedPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST, 0, m_iNumVertices, iPCToRender, m_pIndices + i*iPCToRender*3, DXGI_FORMAT_R16_UINT, m_pPMesh->m_pVertices2, sizeof(__VertexT2));
		}

		int iRPC = iPC%iPCToRender;
		if(iRPC > 0) s_RenderStateMgr.DrawIndexedPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST, 0, m_iNumVertices, iRPC, m_pIndices + i*iPCToRender*3, DXGI_FORMAT_R16_UINT, m_pPMesh->m_pVertices2, sizeof(__VertexT2));
	}
}

__VertexT1*	CN3PMeshInstance::GetVertices() const
{
	if (m_pPMesh == NULL) return NULL;
	return m_pPMesh->m_pVertices;
}

void CN3PMeshInstance::PartialRender(int iCount, uint16_t* pIndices)
{
	if (m_pPMesh == NULL) return;
	s_RenderStateMgr.SetInputLayout(FVF_VNT1);
	const int iPCToRender = 1000;

	if(iCount > 3)
	{
		int iPC = iCount / 3;
		int iLC = iPC / iPCToRender;
		int i;
		for (i=0; i<iLC; ++i)
		{
			s_RenderStateMgr.DrawIndexedPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST, 0, m_iNumVertices, iPCToRender, pIndices+i*iPCToRender*3, DXGI_FORMAT_R16_UINT, m_pPMesh->m_pVertices, sizeof(__VertexT1));
		}

		int iRPC = iPC%iPCToRender;
		if(iRPC > 0) s_RenderStateMgr.DrawIndexedPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST, 0, m_iNumVertices, iRPC, pIndices+i*iPCToRender*3, DXGI_FORMAT_R16_UINT, m_pPMesh->m_pVertices, sizeof(__VertexT1));
	}
}

int CN3PMeshInstance::GetIndexByiOrder(int iOrder)
{
	if (iOrder >= GetNumIndices()) 
		return 0;

	return m_pIndices[iOrder];
}

__Vector3 CN3PMeshInstance::GetVertexByIndex(size_t iIndex)
{
	__Vector3 vec; vec.Zero();
	if (iIndex > (size_t)GetNumVertices())
		return vec;

	return GetMesh()->m_pVertices[iIndex];
}
