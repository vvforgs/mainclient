#pragma once

#include "N3BaseFileAccess.h"
#include "N3FXPMesh.h"

class CN3FXPMeshInstance
{
protected:
	CN3FXPMesh*			m_pFXPMesh;
	__VertexXyzColorT1*	m_pColorVertices;
	uint16_t*			m_pIndices;
	int					m_iNumVertices;
	int					m_iNumIndices;
	CN3PMesh::__EdgeCollapse*		m_pCollapseUpTo;
	std::string			m_szName;

public:
	CN3FXPMeshInstance();
	CN3FXPMeshInstance(CN3FXPMesh* pN3FXPMesh);
	CN3FXPMeshInstance(const std::string& szFN);
	~CN3FXPMeshInstance();

	void Release();
	bool Create(CN3FXPMesh* pN3FXPMesh);
	bool Create(const std::string& szFN);
	
	void SetLODByNumVertices(int iNumVertices);
	void SetLOD(float value);
	
	bool CollapseOne();
	bool SplitOne();

	void Render();
	void RenderTwoUV();
	
	__VertexXyzColorT1*	GetVertices() const;
	uint16_t*			GetIndices() const { return m_pIndices; }
	int					GetNumVertices() const { return m_iNumVertices; }
	int					GetNumIndices() const { return m_iNumIndices; }
	
	void				SetColor(uint32_t dwColor = 0xffffffff);
	
	CN3FXPMesh*			GetMesh() { return m_pFXPMesh; }
};
