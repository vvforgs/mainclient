#pragma once

#include "N3TransformCollision.h"
#include "N3PMeshInstance.h"
#include "N3Texture.h"
#include <vector>

typedef std::vector<CN3Texture*> it_pTex;

class CN3SPart : public CN3BaseFileAccess
{
	friend class CN3Shape;
public:
	__Vector3	m_vPivot;
	__Matrix44	m_Matrix;
	BOOL		m_bOutOfCameraRange;

	__Material	m_Mtl;
	float		m_fTexFPS;

	float		m_fTimeToSetWind;
	float		m_fWindFactorToReach;
	float		m_fWindFactorCur;

protected:
	std::vector<CN3Texture*>	m_TexRefs;
	CN3PMeshInstance			m_PMInst;

	float	m_fTexIndex;

public:
	virtual bool Load(HANDLE hFile);
#ifdef _N3TOOL
	virtual bool Save(HANDLE hFile);
#endif
	
	size_t			TexCount() { return m_TexRefs.size(); }
	CN3Texture* Tex(size_t iIndex)
	{
		if (iIndex >= m_TexRefs.size()) return NULL;
		return m_TexRefs[iIndex];
	}
	void		TexAlloc(int nCount);
	CN3Texture*	TexSet(size_t iIndex, const std::string& szFN)
	{
		if (iIndex >= m_TexRefs.size()) return NULL;
		if (m_TexRefs[iIndex]) { delete m_TexRefs[iIndex]; m_TexRefs[iIndex] = nullptr; }
		m_TexRefs[iIndex] = s_MngTex.Get(szFN);
		if (!m_TexRefs[iIndex]) { m_TexRefs[iIndex] = s_MngTex.Add(szFN); }
		return m_TexRefs[iIndex];
	}
	void	TexSet(size_t iIndex, CN3Texture* pTex)
	{
		if (iIndex >= m_TexRefs.size()) return;
		m_TexRefs[iIndex] = pTex;
	}

	CN3PMeshInstance*	MeshInstance() { return &m_PMInst; } 
	CN3PMesh*			Mesh() { return m_PMInst.GetMesh(); }
	void				MeshSet(const std::string& szFN);

	void ReCalcMatrix(const __Matrix44& mtxParent) { m_Matrix.Identity(); m_Matrix.PosSet(m_vPivot); m_Matrix *= mtxParent; }

	void Tick(const __Matrix44& mtxParent, const __Quaternion& qRot, float fScale);
	void Render();
#ifdef _N3TOOL
	void RenderSelected(bool bWireFrame);
	void RenderAxis();
#endif

	__Vector3 Min() { if(m_PMInst.GetMesh()) return m_PMInst.GetMesh()->Min() * m_Matrix; else return __Vector3(0,0,0); }
	__Vector3 Max() { if(m_PMInst.GetMesh()) return m_PMInst.GetMesh()->Max() * m_Matrix; else return __Vector3(0,0,0); }
	float	Radius() { if(m_PMInst.GetMesh()) return m_PMInst.GetMesh()->Radius(); else return 0.0f; }

	virtual void	Release();
	
	CN3SPart();
	virtual ~CN3SPart();

	void			PartialRender(int iCount, uint16_t* pIndices);
};

typedef std::vector<CN3SPart*>::iterator it_SPart;

class CN3Shape : public CN3TransformCollision
{
public:
	int		m_iBelong;
	int		m_iEventID;
	int		m_iEventType;
	int		m_iNPC_ID;
	int		m_iNPC_Status;

	bool	m_bDontRender;
	bool	m_bVisible;

	std::vector<CN3SPart*>	m_Parts;

public:
#ifdef _N3TOOL
	bool			SaveToSameFolderAndMore(const std::string& szFullPath, const std::string& szRelativePath);
	bool			SaveToSameFolder(const std::string& szFullPath);
	void			RemoveRenderFlags(int nFlags = -1);
	void			MakeDefaultMaterial();
#endif
	int				CheckCollisionPrecisely(bool bIgnoreBoxCheck, int ixScreen, int iyScreen, __Vector3* pVCol = NULL, __Vector3* pVNormal = NULL);
	int				CheckCollisionPrecisely(bool bIgnoreBoxCheck, const __Vector3& vPos, const __Vector3& vDir, __Vector3* pVCol = NULL, __Vector3* pVNormal = NULL);
	bool			MakeCollisionMeshByParts();
	bool			MakeCollisionMeshByPartsDetail();

	void			FindMinMax();
	virtual void	ReCalcMatrix();
	void			ReCalcPartMatrix();
	virtual void	Tick(float fFrm = FRAME_SELFPLAY);
	virtual void	Render();

	CN3SPart*		Part(size_t iIndex) { if (iIndex >= m_Parts.size()) return NULL; return m_Parts[iIndex]; }
	CN3SPart*		PartAdd() { CN3SPart* pPart = new CN3SPart(); m_Parts.push_back(pPart); return pPart; }
	size_t			PartCount() { return m_Parts.size(); }
	void			PartDelete(size_t iIndex);
	
	bool			Load(HANDLE hFile);
#ifdef _N3TOOL
	bool			Save(HANDLE hFile);
	void			RenderSelected(bool bWireFrame);
	void			RenderSelected(int iPart, bool bWireFrame);
	bool			IsPMeshProcessed();
#endif

	virtual void	Release();
	CN3Shape();
	virtual ~CN3Shape();

	void			SetMaxLOD();
	__Matrix44		GetPartMatrix(size_t iPartIndex);
	void			PartialRender(size_t iPartIndex, int iCount, uint16_t* pIndices);
	int				GetIndexbufferCount(size_t iPartIndex);
	int				GetIndexByiOrder(size_t iPartIndex, int iOrder);
	__Vector3		GetVertexByIndex(size_t iPartIndex, int iIndex);
	int				GetColIndexbufferCount();
	int				GetColIndexByiOrder(int iOrder);
	__Vector3		GetColVertexByIndex(int iIndex);
	void			PartialColRender(int iCount, int* piIndices);
	void			PartialGetCollision(int iIndex, __Vector3& vec);
	bool			LoadTransformOnly(HANDLE hFile);
};
