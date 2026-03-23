#include "StdAfxBase.h"
#include "N3FXPMeshInstance.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3FXPMeshInstance::CN3FXPMeshInstance()
{
	m_pFXPMesh			= nullptr;
	m_pIndices			= nullptr;
	m_pColorVertices	= nullptr;
	m_iNumVertices		= 0;
	m_iNumIndices		= 0;
	m_pCollapseUpTo		= nullptr;
}

CN3FXPMeshInstance::CN3FXPMeshInstance(CN3FXPMesh* pN3FXPMesh)
{
	m_pFXPMesh			= nullptr;
	m_pIndices			= nullptr;
	m_pColorVertices	= nullptr;
	m_iNumVertices		= 0;
	m_iNumIndices		= 0;
	m_pCollapseUpTo		= nullptr;

	CN3FXPMeshInstance::Create(pN3FXPMesh);
}

CN3FXPMeshInstance::CN3FXPMeshInstance(const std::string& szFN)
{
	m_pFXPMesh			= nullptr;
	m_pIndices			= nullptr;
	m_pColorVertices	= nullptr;
	m_iNumVertices		= 0;
	m_iNumIndices		= 0;
	m_pCollapseUpTo		= nullptr;

	this->Create(szFN);
}

CN3FXPMeshInstance::~CN3FXPMeshInstance()
{
	if (m_pColorVertices)	{ delete[] m_pColorVertices;m_pColorVertices = nullptr;}
	if (m_pIndices)			{ delete[] m_pIndices;m_pIndices = nullptr;}

	s_MngFXPMesh.Delete(&m_pFXPMesh);
}

void CN3FXPMeshInstance::Release()
{
	if (m_pColorVertices)	{ delete[] m_pColorVertices;m_pColorVertices = nullptr;}
	if (m_pIndices)			{ delete[] m_pIndices;m_pIndices = nullptr;}

	s_MngFXPMesh.Delete(&m_pFXPMesh);

	m_pCollapseUpTo = nullptr;
	m_iNumVertices = 0;
	m_iNumIndices = 0;
}

bool CN3FXPMeshInstance::Create(CN3FXPMesh* pN3FXPMesh)
{
	if(pN3FXPMesh == nullptr)
	{
		CN3FXPMeshInstance::Release();
		return false;
	}

	m_pFXPMesh = pN3FXPMesh;
	if(m_pFXPMesh == nullptr)
	{
		__ASSERT(m_pFXPMesh, "Failed new CN3FXPMesh");
		return false;
	}

	m_szName = pN3FXPMesh->m_szName;

	int iMaxNumVertices = m_pFXPMesh->GetMaxNumVertices();
	if (iMaxNumVertices>0)
	{
		if(m_pColorVertices) { delete[] m_pColorVertices;m_pColorVertices = nullptr;}
		m_pColorVertices = new __VertexXyzColorT1[iMaxNumVertices];
		__ASSERT(m_pColorVertices, "Failed to create Vertex buffer");
		CopyMemory(m_pColorVertices, m_pFXPMesh->m_pColorVertices, iMaxNumVertices * sizeof(__VertexXyzColorT1));
	}

	int iMaxNumIndices = m_pFXPMesh->GetMaxNumIndices();
	if (iMaxNumIndices>0)
	{
		if(m_pIndices) { delete[] m_pIndices;m_pIndices = nullptr;}
		m_pIndices = new uint16_t[m_pFXPMesh->m_iMaxNumIndices];
		__ASSERT(m_pIndices, "Failed to create index buffer");
		CopyMemory(m_pIndices, m_pFXPMesh->m_pIndices, m_pFXPMesh->m_iMaxNumIndices * sizeof(uint16_t));
	}

	m_iNumVertices = m_pFXPMesh->GetMinNumVertices();
	m_iNumIndices  = m_pFXPMesh->GetMinNumIndices();

	m_pCollapseUpTo = m_pFXPMesh->m_pCollapses;

	return true;
}

bool CN3FXPMeshInstance::Create(const std::string& szFN)
{
	if (m_pFXPMesh && m_pFXPMesh->FileName() == szFN) return true;
	this->Release();

	CN3FXPMesh* pN3FXPMesh = s_MngFXPMesh.Get(szFN);
	return this->Create(pN3FXPMesh);
}

void CN3FXPMeshInstance::SetLODByNumVertices(int iNumVertices)
{
	if(m_pCollapseUpTo == nullptr) return;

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

void CN3FXPMeshInstance::SetLOD(float value)
{
#define _USE_LODCONTROL_VALUE
#ifdef _USE_LODCONTROL_VALUE
	if (m_pFXPMesh == nullptr ) return;

	if (m_pFXPMesh->m_iLODCtrlValueCount == 0)
	{
		SetLODByNumVertices(0x7fffffff);
		return;
	}
	
	__ASSERT(m_pFXPMesh->m_pLODCtrlValues, "LOD control value is NULL!");

	CN3PMesh::__LODCtrlValue* pTmpLODCV = m_pFXPMesh->m_pLODCtrlValues + m_pFXPMesh->m_iLODCtrlValueCount-1;

	if (value < m_pFXPMesh->m_pLODCtrlValues[0].fDist)
	{
		SetLODByNumVertices(m_pFXPMesh->m_pLODCtrlValues[0].iNumVertices);
	}
	else if ( pTmpLODCV->fDist < value)
	{
		SetLODByNumVertices(pTmpLODCV->iNumVertices);
	}
	else
	{
		for (int i=1; i< m_pFXPMesh->m_iLODCtrlValueCount; ++i)
		{
			if (value < m_pFXPMesh->m_pLODCtrlValues[i].fDist)
			{
				CN3PMesh::__LODCtrlValue* pHiValue = m_pFXPMesh->m_pLODCtrlValues + i;
				CN3PMesh::__LODCtrlValue* pLowValue = pHiValue - 1;
				float fVertices = (pHiValue->iNumVertices - pLowValue->iNumVertices)*
									(value - pLowValue->fDist)/(pHiValue->fDist - pLowValue->fDist);
				SetLODByNumVertices(pLowValue->iNumVertices + (int)fVertices);
				break;
			}
		}
	}
#else
	if (m_pCollapseUpTo == nullptr || m_pFXPMesh == nullptr) return;

	const int iLODCtrlValueCount = 5;
	__PMLODCtrlValue LODCtrlValues[iLODCtrlValueCount];
	__PMLODCtrlValue* pTmpLODCV = &(LODCtrlValues[iLODCtrlValueCount-1]);

	int iMaxNumVertices = m_pFXPMesh->GetMaxNumVertices();
	int iMinNumVertices = m_pFXPMesh->GetMinNumVertices();
	int iDiff = iMaxNumVertices - iMinNumVertices;
	
	float fVolume = m_pFXPMesh->GetVolume();
	float fD = (sqrtf(fVolume)*3.0f) / (value * 1.0f);
	fD = 1.0f;
	if(fD > 1.0f) SetLODByNumVertices(iMaxNumVertices);
	else if(fD < 0.1f) SetLODByNumVertices(iMinNumVertices);
	else SetLODByNumVertices(iMinNumVertices + (int)(iDiff * fD));

#endif
}

bool CN3FXPMeshInstance::CollapseOne()
{
	if (m_pCollapseUpTo <= m_pFXPMesh->m_pCollapses) return false;

	m_pCollapseUpTo--;

	m_iNumIndices -= m_pCollapseUpTo->NumIndicesToLose;
	
	for (	int *i = m_pFXPMesh->m_pAllIndexChanges + m_pCollapseUpTo->iIndexChanges;
			i < m_pFXPMesh->m_pAllIndexChanges + m_pCollapseUpTo->iIndexChanges + m_pCollapseUpTo->NumIndicesToChange;
			i++)
	{
		m_pIndices[*i] = m_pCollapseUpTo->CollapseTo;
	}

	m_iNumVertices -= m_pCollapseUpTo->NumVerticesToLose;

	return true;
}

bool CN3FXPMeshInstance::SplitOne()
{
	if (m_pCollapseUpTo >= m_pFXPMesh->m_pCollapses + m_pFXPMesh->m_iNumCollapses) return false;

	m_iNumIndices  += m_pCollapseUpTo->NumIndicesToLose;
	m_iNumVertices += m_pCollapseUpTo->NumVerticesToLose;

	if(m_pFXPMesh->m_pAllIndexChanges)
	{
		for (	int *i = m_pFXPMesh->m_pAllIndexChanges + m_pCollapseUpTo->iIndexChanges;
				i < m_pFXPMesh->m_pAllIndexChanges + m_pCollapseUpTo->iIndexChanges + m_pCollapseUpTo->NumIndicesToChange;
				i++)
		{
			m_pIndices[*i] = m_iNumVertices - 1;
		}
	}

	m_pCollapseUpTo++;
	return true;
}

void CN3FXPMeshInstance::Render()
{
	if (m_pFXPMesh == nullptr) return;
	s_RenderStateMgr.SetInputLayout(FVF_XYZCOLORT1);

	const int iPCToRender = 1000;
	if(m_iNumIndices > 3)
	{
		int iPC = m_iNumIndices / 3;

		int iLC = iPC / iPCToRender;
		int i;
		for (i=0; i<iLC; ++i)
		{
			s_RenderStateMgr.DrawIndexedPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST, 0, m_iNumVertices, iPCToRender, m_pIndices + i*iPCToRender*3, DXGI_FORMAT_R16_UINT, m_pColorVertices, sizeof(__VertexXyzColorT1));
		}

		int iRPC = iPC%iPCToRender;
		if(iRPC > 0) s_RenderStateMgr.DrawIndexedPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST, 0, m_iNumVertices, iRPC, m_pIndices + i*iPCToRender*3, DXGI_FORMAT_R16_UINT, m_pColorVertices, sizeof(__VertexXyzColorT1));
	}
}

void CN3FXPMeshInstance::RenderTwoUV()
{
	if(nullptr == m_pFXPMesh) return;
	if(nullptr == m_pFXPMesh->GetVertices2())
	{
		m_pFXPMesh->GenerateSecondUV();
	}
	if(nullptr == m_pFXPMesh->GetVertices2()) return;
	
	s_RenderStateMgr.SetInputLayout(FVF_VNT2);

	const int iPCToRender = 1000;
	if(m_iNumIndices > 3)
	{
		int iPC = m_iNumIndices / 3;

		int iLC = iPC / iPCToRender;
		int i;
		for (i=0; i<iLC; ++i)
		{
			s_RenderStateMgr.DrawIndexedPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST, 0, m_iNumVertices, iPCToRender, m_pIndices + i*iPCToRender*3, DXGI_FORMAT_R16_UINT, m_pFXPMesh->m_pVertices2, sizeof(__VertexT2));
		}

		int iRPC = iPC%iPCToRender;
		if(iRPC > 0) s_RenderStateMgr.DrawIndexedPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST, 0, m_iNumVertices, iRPC, m_pIndices + i*iPCToRender*3, DXGI_FORMAT_R16_UINT, m_pFXPMesh->m_pVertices2, sizeof(__VertexT2));
	}
}

__VertexXyzColorT1*	CN3FXPMeshInstance::GetVertices() const
{
	return m_pColorVertices;
}

void CN3FXPMeshInstance::SetColor(uint32_t dwColor)
{
	if (m_pColorVertices == nullptr)	return;
	if (m_iNumVertices <= 0)		return;

	for(int i=0;i<m_iNumVertices;i++)
	{
		m_pColorVertices[i].color = dwColor;
	}
}
