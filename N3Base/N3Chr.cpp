#include "StdAfxBase.h"
#include "N3SndObj.h"
#include "N3Chr.h"
#include "N3SkyMng.h"
#include "N3Sun.h"
#include "N3FXBundle.h"
#include "N3FXPartBase.h"
#include "N3FXPartBillBoard.h"
#include "N3FXPlug.h"

const float CHR_LOD_CALCULATION_VALUES[MAX_CHR_LOD_DELTA][MAX_CHR_LOD] =
{
	{ 8.0f, 16.0f, 48.0f, 128.0f },
	{ 4.0f, 8.0f, 24.0f, 64.0f },
	{ 2.0f, 4.0f, 12.0f, 32.0f },
	{ 1.0f, 3.0f, 5.0f, 7.0f }
};

CN3CPartSkins::CN3CPartSkins()
{
	m_dwType |= OBJ_CHARACTER_PART_SKINS;
}

CN3CPartSkins::~CN3CPartSkins()
{
}

void CN3CPartSkins::Release()
{
	for(int i = 0; i < MAX_CHR_LOD; i++)
	{
		m_Skins[i].Release();
	}
}

bool CN3CPartSkins::Load(HANDLE hFile)
{
	CN3BaseFileAccess::Load(hFile);
	for(int i = 0; i < MAX_CHR_LOD; i++)
	{
		m_Skins[i].m_iFileFormatVersion = m_iFileFormatVersion;
		m_Skins[i].Load(hFile);
	}

	return true;
}

#ifdef _N3TOOL
bool CN3CPartSkins::Save(HANDLE hFile)
{
	CN3BaseFileAccess::Save(hFile);
	for(int i = 0; i < MAX_CHR_LOD; i++)
	{
		m_Skins[i].Save(hFile);
	}

	return true;
}
#endif

CN3CPart::CN3CPart()
{
	m_dwType |= OBJ_CHARACTER_PART;
	m_pTexRef = nullptr;
	m_pTexOverlapRef = nullptr;
	m_pSkinsRef = nullptr;

	m_bVisible = true;
	m_dwReserved = 0;
	m_Mtl.Init();
	m_MtlOrg.Init();
};

CN3CPart::~CN3CPart()
{
	s_MngTex.Delete(&m_pTexRef);
	s_MngTex.Delete(&m_pTexOverlapRef);
	s_MngSkins.Delete(&m_pSkinsRef);
};

void CN3CPart::Release()
{
	m_bVisible = true;
	m_dwReserved = 0;
	m_Mtl.Init();
	m_MtlOrg.Init();

	s_MngTex.Delete(&m_pTexRef);
	s_MngTex.Delete(&m_pTexOverlapRef);
	m_pTexRef = nullptr;
	m_pTexOverlapRef = nullptr;
	s_MngSkins.Delete(&m_pSkinsRef);

	CN3BaseFileAccess::Release();
}

CN3CPartSkins* CN3CPart::SkinsSet(const std::string& szFN)
{
	s_MngSkins.Delete(&m_pSkinsRef);
	m_pSkinsRef = s_MngSkins.Get(szFN, TRUE);

	return m_pSkinsRef;
}

bool CN3CPart::Load(HANDLE hFile)
{
	CN3BaseFileAccess::Load(hFile);

	DWORD dwRWC = 0;
	int nL = 0;
	char szFN[256] = "";

	ReadFile(hFile, &m_dwReserved, 4, &dwRWC, NULL);
	ReadFile(hFile, &m_MtlOrg, sizeof(__Material), &dwRWC, NULL);
	m_Mtl = m_MtlOrg;

	ReadFile(hFile, &nL, 4, &dwRWC, NULL);
	if(nL > 0) 
	{
		ReadFile(hFile, szFN, nL, &dwRWC, NULL); szFN[nL] = NULL;
		this->TexSet(szFN);
	}

	ReadFile(hFile, &nL, 4, &dwRWC, NULL);
	if(nL > 0) 
	{
		ReadFile(hFile, szFN, nL, &dwRWC, NULL); szFN[nL] = NULL;
		s_MngSkins.Delete(&m_pSkinsRef);
		m_pSkinsRef = s_MngSkins.Get(szFN);
	}

	return true;
}

#ifdef _N3TOOL
bool CN3CPart::Save(HANDLE hFile)
{
	CN3BaseFileAccess::Save(hFile);

	DWORD dwRWC = 0;
	int nL = 0;

	WriteFile(hFile, &m_dwReserved, 4, &dwRWC, NULL);
	WriteFile(hFile, &m_Mtl, sizeof(__Material), &dwRWC, NULL);
	
	if(m_pTexRef) nL = (int)m_pTexRef->FileName().size();
	else nL = 0;
	WriteFile(hFile, &nL, 4, &dwRWC, NULL);
	if(nL > 0) WriteFile(hFile, m_pTexRef->FileName().c_str(), nL, &dwRWC, NULL);

	if(m_pSkinsRef) nL = (int)m_pSkinsRef->FileName().size();
	else nL = 0;
	WriteFile(hFile, &nL, 4, &dwRWC, NULL);
	if(nL > 0) WriteFile(hFile, m_pSkinsRef->FileName().c_str(), nL, &dwRWC, NULL);

	return true;
}
#endif

void CN3CPart::Render(int nLOD)
{
	if(false == m_bVisible) return;
	if(nLOD < 0 || nLOD > MAX_CHR_LOD) return;
	if(nullptr == m_pSkinsRef || m_pSkinsRef->m_Skins[nLOD].VertexCount() <= 0) return;

#ifdef _DEBUG
	CN3Base::s_RenderInfo.nChr_Part++;
	CN3Base::s_RenderInfo.nChr_Polygon += m_pSkinsRef->m_Skins[nLOD].FaceCount();
#endif

	DWORD dwAlpha = 0, dwFog = 0, dwCull = 0;
	if(m_Mtl.nRenderFlags & RF_ALPHABLENDING)
	{
		dwAlpha = s_RenderStateMgr->GetAlphaBlendEnable();
		if(TRUE != dwAlpha) s_RenderStateMgr->SetAlphaBlendEnable(TRUE);
		s_RenderStateMgr->SetBlendState(m_Mtl.dwSrcBlend, m_Mtl.dwDestBlend);
	}
	if(m_Mtl.nRenderFlags & RF_NOTUSEFOG)
	{
		dwFog = s_RenderStateMgr->GetFogEnable();
		if(TRUE == dwFog) s_RenderStateMgr->SetFogEnable(FALSE);
	}
	if(m_Mtl.nRenderFlags & RF_DOUBLESIDED)
	{
		dwCull = s_RenderStateMgr->GetCullMode();
		s_RenderStateMgr->SetCullMode(D3D11_CULL_NONE);
	}

	s_RenderStateMgr->SetMaterial(&m_Mtl);
	ID3D11ShaderResourceView* pSRV = nullptr;
	bool bUseTwoUV = false;
	if(m_pTexRef) pSRV = m_pTexRef->GetSRV();
	if(pSRV)
	{
		s_RenderStateMgr->SetTexture(0, pSRV);
		m_pTexRef->UpdateRenderInfo();

		if(m_pTexOverlapRef && m_pTexOverlapRef->GetSRV())
		{
			bUseTwoUV = true;
			s_RenderStateMgr->SetTexture(1, m_pTexOverlapRef->GetSRV());
			m_pTexOverlapRef->UpdateRenderInfo();
		}
	}
	else
	{
		s_RenderStateMgr->SetTexture(0, nullptr);
	}

	m_pSkinsRef->m_Skins[nLOD].Render(bUseTwoUV);

	if(bUseTwoUV)
	{
		s_RenderStateMgr->SetTexture(1, nullptr);
	}

	if((m_Mtl.nRenderFlags & RF_ALPHABLENDING) && FALSE == dwAlpha) s_RenderStateMgr->SetAlphaBlendEnable(FALSE);
	if((m_Mtl.nRenderFlags & RF_NOTUSEFOG) && TRUE == dwFog) s_RenderStateMgr->SetFogEnable(TRUE);
	if((m_Mtl.nRenderFlags & RF_DOUBLESIDED) && D3D11_CULL_NONE != dwCull) s_RenderStateMgr->SetCullMode(dwCull);
}

CN3Texture* CN3CPart::TexOverlapSet(const std::string& szFN)
{
	if(	m_pTexOverlapRef && 0 == lstrcmpiA(m_pTexOverlapRef->FileName().c_str(), szFN.c_str()))
		return m_pTexOverlapRef;

	s_MngTex.Delete(&m_pTexOverlapRef);
	m_pTexOverlapRef = s_MngTex.Get(szFN, true, s_Options.iTexLOD_Chr);
	return m_pTexOverlapRef;
}

void CN3CPart::TexOverlapSet(CN3Texture* pTex)
{
	if(pTex == m_pTexOverlapRef) return;
	
	s_MngTex.Delete(&m_pTexOverlapRef);
	m_pTexOverlapRef = pTex;
}


#ifdef _N3TOOL
void CN3CPart::RenderSelected(int nLOD)
{
	if(nLOD < 0 || nLOD > MAX_CHR_LOD) return;
	if(nullptr == m_pSkinsRef) return;

	m_pSkinsRef->m_Skins[nLOD].RenderSelected();
}
#endif

CN3CPlugBase::CN3CPlugBase()
{
	m_dwType |= OBJ_CHARACTER_PLUG;

	m_ePlugType = PLUGTYPE_NORMAL;
	m_nJointIndex = 0;

	m_pTexRef = nullptr;
	m_pTexOverlapRef = nullptr;

	m_bVisible = true;
	m_Mtl.Init();
	m_vPosition.Zero();
	m_MtxRot.Identity();
	m_vScale.Set(1,1,1);
	m_Matrix.Identity();	
};

CN3CPlugBase::~CN3CPlugBase()
{
	s_MngTex.Delete(&m_pTexRef);
	s_MngTex.Delete(&m_pTexOverlapRef);
}

void CN3CPlugBase::Release()
{
	m_ePlugType = PLUGTYPE_NORMAL;
	m_nJointIndex = 0;
	m_PMeshInst.Release();

	s_MngTex.Delete(&m_pTexRef);
	s_MngTex.Delete(&m_pTexOverlapRef);

	m_Mtl.Init();
	m_vPosition.Zero();
	m_MtxRot.Identity();
	m_vScale.Set(1,1,1);
	m_Matrix.Identity();	

	CN3BaseFileAccess::Release();
}

void CN3CPlugBase::ReCalcMatrix()
{
	m_Matrix.Scale(m_vScale);
	m_Matrix *= m_MtxRot;
	m_Matrix.PosSet(m_vPosition * m_vScale);
}

void CN3CPlugBase::PMeshSet(const std::string& szFN)
{
	m_PMeshInst.Create(szFN);
}

void CN3CPlugBase::Render(const __Matrix44& mtxParent, const __Matrix44& mtxJoint)
{
	if(false == m_bVisible) return;
	if(m_PMeshInst.GetNumVertices() <= 0) return;
	
#ifdef _DEBUG
	CN3Base::s_RenderInfo.nChr_Plug++;
	CN3Base::s_RenderInfo.nChr_Plug_Polygon += m_PMeshInst.GetNumIndices() / 3;
#endif

	DWORD dwAlpha = 0, dwFog = 0, dwCull = 0;
	if(m_Mtl.nRenderFlags & RF_ALPHABLENDING)
	{
		dwAlpha = s_RenderStateMgr->GetAlphaBlendEnable();
		if(TRUE != dwAlpha) s_RenderStateMgr->SetAlphaBlendEnable(TRUE);
		s_RenderStateMgr->SetBlendState(m_Mtl.dwSrcBlend, m_Mtl.dwDestBlend);
	}
	if(m_Mtl.nRenderFlags & RF_NOTUSEFOG)
	{
		dwFog = s_RenderStateMgr->GetFogEnable();
		if(TRUE == dwFog) s_RenderStateMgr->SetFogEnable(FALSE);
	}
	if(m_Mtl.nRenderFlags & RF_DOUBLESIDED)
	{
		dwCull = s_RenderStateMgr->GetCullMode();
		s_RenderStateMgr->SetCullMode(D3D11_CULL_NONE);
	}

	static __Matrix44 mtx;
	mtx = m_Matrix;
	mtx *= mtxJoint;
	mtx *= mtxParent;
	s_RenderStateMgr->SetWorldMatrix(mtx);

	s_RenderStateMgr->SetMaterial(&m_Mtl);
	ID3D11ShaderResourceView* pSRV = nullptr;
	bool bUseTwoUV = false;
	if(m_pTexRef) pSRV = m_pTexRef->GetSRV();
	if(pSRV)
	{
		s_RenderStateMgr->SetTexture(0, pSRV);
		m_pTexRef->UpdateRenderInfo();

		if(m_pTexOverlapRef && m_pTexOverlapRef->GetSRV())
		{
			bUseTwoUV = true;
			s_RenderStateMgr->SetTexture(1, m_pTexOverlapRef->GetSRV());
			m_pTexOverlapRef->UpdateRenderInfo();
		}
	}
	else
	{
		s_RenderStateMgr->SetTexture(0, nullptr);
	}

	if((m_Mtl.nRenderFlags & RF_ALPHABLENDING) && FALSE == dwAlpha) s_RenderStateMgr->SetAlphaBlendEnable(FALSE);
	if((m_Mtl.nRenderFlags & RF_NOTUSEFOG) && TRUE == dwFog) s_RenderStateMgr->SetFogEnable(TRUE);
	if((m_Mtl.nRenderFlags & RF_DOUBLESIDED) && D3D11_CULL_NONE != dwCull) s_RenderStateMgr->SetCullMode(dwCull);

	if(bUseTwoUV) m_PMeshInst.RenderTwoUV();
	else m_PMeshInst.Render();

	if(bUseTwoUV)
	{
		s_RenderStateMgr->SetTexture(1, nullptr);
	}
}

CN3Texture* CN3CPlugBase::TexOverlapSet(const std::string& szFN)
{
	if(	m_pTexOverlapRef && 0 == lstrcmpiA(m_pTexOverlapRef->FileName().c_str(), szFN.c_str()))
		return m_pTexOverlapRef;

	s_MngTex.Delete(&m_pTexOverlapRef);
	m_pTexOverlapRef = s_MngTex.Get(szFN, true, s_Options.iTexLOD_Chr);
	return m_pTexOverlapRef;
}

void CN3CPlugBase::TexOverlapSet(CN3Texture* pTex)
{
	if(pTex == m_pTexOverlapRef) return;
	
	s_MngTex.Delete(&m_pTexOverlapRef);
	m_pTexOverlapRef = pTex;
}

bool CN3CPlugBase::Load(HANDLE hFile)
{
	CN3BaseFileAccess::Load(hFile);

	DWORD dwRWC = 0;
	int nL = 0;
	char szFN[512] = "";

	ReadFile(hFile, &m_ePlugType, 4, &dwRWC, NULL);
	if (m_ePlugType > PLUGTYPE_MAX)
	{
		m_ePlugType = PLUGTYPE_NORMAL;
	}
	ReadFile(hFile, &m_nJointIndex, 4, &dwRWC, NULL);

	ReadFile(hFile, &m_vPosition, sizeof(m_vPosition), &dwRWC, NULL);
	ReadFile(hFile, &m_MtxRot, sizeof(m_MtxRot), &dwRWC, NULL);
	ReadFile(hFile, &m_vScale, sizeof(m_vScale), &dwRWC, NULL);

	ReadFile(hFile, &m_Mtl, sizeof(__Material), &dwRWC, NULL);

	ReadFile(hFile, &nL, 4, &dwRWC, NULL);
	if(nL > 0)
	{
		ReadFile(hFile, szFN, nL, &dwRWC, NULL); szFN[nL] = NULL;
		this->PMeshSet(szFN);
	}

	ReadFile(hFile, &nL, 4, &dwRWC, NULL);
	if(nL > 0)
	{
		ReadFile(hFile, szFN, nL, &dwRWC, NULL); szFN[nL] = NULL;
		this->TexSet(szFN);
	}	

	this->ReCalcMatrix();

	return 0;
}

#ifdef _N3TOOL
bool CN3CPlugBase::Save(HANDLE hFile)
{
	CN3BaseFileAccess::Save(hFile);

	DWORD dwRWC = 0;
	int nL = 0;

	WriteFile(hFile, &m_ePlugType, 4, &dwRWC, NULL);
	WriteFile(hFile, &m_nJointIndex, 4, &dwRWC, NULL);

	WriteFile(hFile, &m_vPosition, sizeof(m_vPosition), &dwRWC, NULL);
	WriteFile(hFile, &m_MtxRot, sizeof(m_MtxRot), &dwRWC, NULL);
	WriteFile(hFile, &m_vScale, sizeof(m_vScale), &dwRWC, NULL);

	WriteFile(hFile, &m_Mtl, sizeof(__Material), &dwRWC, NULL);

	nL = 0;
	CN3PMesh* pPMesh = m_PMeshInst.GetMesh();
	if(pPMesh) nL = (int)pPMesh->FileName().size();
	WriteFile(hFile, &nL, 4, &dwRWC, NULL);
	if(nL > 0) WriteFile(hFile, pPMesh->FileName().c_str(), nL, &dwRWC, NULL);

	nL = 0;
	if(m_pTexRef) nL = (int)m_pTexRef->FileName().size();
	WriteFile(hFile, &nL, 4, &dwRWC, NULL);
	if(nL > 0) WriteFile(hFile, m_pTexRef->FileName().c_str(), nL, &dwRWC, NULL);

	return 0;
}
#endif

e_PlugType CN3CPlugBase::GetPlugTypeByFileName(const std::string& szFN)
{
	if(szFN.empty()) return PLUGTYPE_UNDEFINED;
	int nL = (int)szFN.size();
	if (szFN[nL-2] == 'u' && szFN[nL-1] == 'g')
	{
		return PLUGTYPE_NORMAL;
	}
	else if (szFN[nL-2] == 'a' && szFN[nL-1] == 'k')
	{
		return PLUGTYPE_CLOAK;
	}
	else
	{
		return PLUGTYPE_UNDEFINED;
	}
}


CN3CPlug::CN3CPlug()
{
	m_ePlugType = PLUGTYPE_NORMAL;

	m_bRenderTrace = false;
	m_nTraceStep = 0;
	m_crTrace = 0xfffffff;
	m_fTrace0 = 0;
	m_fTrace1 = 0;

	m_pFXMainBundle = nullptr;
	m_pFXPart = nullptr;

	for(int i=0;i<MAX_FXTAIL;i++) m_pFXTailBundle[i] = nullptr;
}

CN3CPlug::~CN3CPlug()
{
	if(m_pFXMainBundle) { delete m_pFXMainBundle; m_pFXMainBundle = nullptr; }

	for(int i=0;i<MAX_FXTAIL;i++)
	{
		if(m_pFXTailBundle[i]) { delete m_pFXTailBundle[i]; m_pFXTailBundle[i] = nullptr; }
	}
}

void CN3CPlug::Release()
{
	CN3CPlugBase::Release();

	m_bRenderTrace = false;
	m_nTraceStep = 0;
	m_crTrace = 0xffffffff;
	m_fTrace0 = 0;
	m_fTrace1 = 0;

	m_PMeshInstFX.Release();

	if(m_pFXMainBundle) { delete m_pFXMainBundle; m_pFXMainBundle = nullptr; }

	for(int i=0;i<MAX_FXTAIL;i++)
	{
		if(m_pFXTailBundle[i]) { delete m_pFXTailBundle[i]; m_pFXTailBundle[i] = nullptr; }
	}
}

bool CN3CPlug::Load(HANDLE hFile)
{
	CN3CPlugBase::Load(hFile);
	DWORD dwRWC = 0;

	ReadFile(hFile, &m_nTraceStep, 4, &dwRWC, NULL);
	if(m_nTraceStep > 0)
	{
		ReadFile(hFile, &m_crTrace, 4, &dwRWC, NULL);
		ReadFile(hFile, &m_fTrace0, 4, &dwRWC, NULL);
		ReadFile(hFile, &m_fTrace1, 4, &dwRWC, NULL);
	}
	else m_nTraceStep = 0;

	int iUseVMesh = 0;
	ReadFile(hFile, &iUseVMesh, 4, &dwRWC, NULL);
	if(iUseVMesh)
	{
		CN3PMesh* pPMesh = new CN3PMesh();
		pPMesh->m_iFileFormatVersion = m_iFileFormatVersion;

		pPMesh->Load(hFile);
		static int iSN = 0;
		char szFNTmp[256]; sprintf_s(szFNTmp, "Temp_Plug_%d.N3PMesh", iSN++);
		pPMesh->FileNameSet(szFNTmp);
		s_MngPMesh.Add(pPMesh);
		m_PMeshInstFX.Create(pPMesh);
	}

	m_strFXMainName = "";
	m_strFXTailName = "";
	InitFX(m_strFXMainName, m_strFXTailName, 0xffffffff);
	
	return true;
}

void CN3CPlug::InitFX(std::string& szFXMain, std::string& szFXTail, D3DCOLOR TraceCR)
{
	if(szFXMain.empty())
	{
		if(m_pFXMainBundle) delete m_pFXMainBundle;
		m_pFXMainBundle = nullptr;
		m_strFXMainName = szFXMain;
	}
	else if(!m_pFXMainBundle || szFXMain!=m_pFXMainBundle->FileName())
	{
		m_strFXMainName = szFXMain;
		if(m_pFXMainBundle) delete m_pFXMainBundle;
		m_pFXMainBundle = new CN3FXBundle;
		if(!m_pFXMainBundle->LoadFromFile(m_strFXMainName.c_str()))
		{
			delete m_pFXMainBundle;
			m_pFXMainBundle = nullptr;
			m_strFXMainName = "";

			m_crTrace = 0xffffffff;
		}
		else
		{
			m_pFXMainBundle->Trigger(0, -1, -1);
			m_pFXPart = (CN3FXPartBillBoard*)m_pFXMainBundle->GetPart(0);
			m_pFXPart->m_fCurrLife = (float)(rand() % 1000) / 100.0f;

			m_crTrace = TraceCR;
		}
	}

	if(szFXTail.empty())
	{
		m_strFXTailName = szFXTail;
		for(int i=0;i<MAX_FXTAIL;i++)
		{
			if(m_pFXTailBundle[i]) delete m_pFXTailBundle[i];
			m_pFXTailBundle[i] = nullptr;
		}
	}
	else if(!m_pFXTailBundle[0] || szFXTail!=m_pFXTailBundle[0]->FileName())
	{
		m_strFXTailName = szFXTail;
		if(m_pFXTailBundle[0]) delete m_pFXTailBundle[0];
		m_pFXTailBundle[0] = new CN3FXBundle;
		if(!m_pFXTailBundle[0]->LoadFromFile(m_strFXTailName.c_str()))
		{
			delete m_pFXTailBundle[0];
			m_pFXTailBundle[0] = nullptr;
			m_strFXTailName = "";
			return;			
		}
		else
		{
			CN3PMesh* pMesh = m_PMeshInstFX.GetMesh();
			__Vector3 vInterval(1.0f,1.0f,1.0f);
			if(pMesh) vInterval = m_PMeshInstFX.GetMesh()->Max() - m_PMeshInstFX.GetMesh()->Min();
			m_pFXTailBundle[0]->Trigger(0, -1, -1);
			for(int i=1;i<MAX_FXTAIL;i++)
			{
				if(m_pFXTailBundle[i]) delete m_pFXTailBundle[i];
				m_pFXTailBundle[i] = new CN3FXBundle;
				m_pFXTailBundle[0]->Duplicate(m_pFXTailBundle[i]);
				m_pFXTailBundle[i]->Trigger(0, -1, -1);
				m_pFXTailBundle[i]->m_fTargetScale = (vInterval.z + vInterval.y) * 0.7f;
			}
		}
	}
}

#ifdef _N3TOOL
bool CN3CPlug::Save(HANDLE hFile)
{
	CN3CPlugBase::Save(hFile);
	DWORD dwRWC = 0;

	WriteFile(hFile, &m_nTraceStep, 4, &dwRWC, NULL);
	if(m_nTraceStep > 0 && m_nTraceStep <= MAX_PLUG_TRACE_VERTEX/2 - 1)
	{
		WriteFile(hFile, &m_crTrace, 4, &dwRWC, NULL);
		WriteFile(hFile, &m_fTrace0, 4, &dwRWC, NULL);
		WriteFile(hFile, &m_fTrace1, 4, &dwRWC, NULL);
	}
	else m_nTraceStep = 0;
	
	int iUseVMesh = (m_PMeshInstFX.GetMesh()) ? true : false;
	WriteFile(hFile, &iUseVMesh, 4, &dwRWC, NULL);
	if(iUseVMesh) m_PMeshInstFX.GetMesh()->Save(hFile);

	return 0;
}
#endif

#ifdef _N3TOOL
void CN3CPlug::ImportPMesh(const std::string& szFileName)
{
	if(szFileName.empty()) return;
	m_PMeshInstFX.Release();
	m_PMeshInstFX.Create(szFileName);
}
#endif

#ifdef _N3TOOL
void CN3CPlug::RenderFXLines(const __Matrix44& mtxParent, const __Matrix44& mtxJoint)
{
	static __Matrix44 mtx;
	mtx = m_Matrix;
	mtx *= mtxJoint;
	mtx *= mtxParent;
	s_RenderStateMgr->SetWorldMatrix(mtx);

	DWORD dwCull = s_RenderStateMgr->GetCullMode();
	s_RenderStateMgr->SetCullMode(D3D11_CULL_NONE);
	m_PMeshInstFX.SetLOD((s_CameraData.vEye - mtx.Pos()).Magnitude() * s_CameraData.fFOV);
	m_PMeshInstFX.Render();
	s_RenderStateMgr->SetCullMode(dwCull);
}
#endif

void CN3CPlug::Render(const __Matrix44& mtxParent, const __Matrix44& mtxJoint)
{
	if(false == m_bVisible) return;

	CN3CPlugBase::Render(mtxParent, mtxJoint);

	RenderFX(mtxParent, mtxJoint);
}

void CN3CPlug::RenderFX(const __Matrix44& mtxParent, const __Matrix44& mtxJoint)
{
	if(!m_pFXMainBundle || !m_pFXPart) return;
	if(!m_PMeshInstFX.GetVertices()) return;
	__VertexT1* pvAxis = m_PMeshInstFX.GetVertices();

	m_pFXMainBundle->Tick();

	static __Matrix44 mtx;

	__Vector3 vMax = m_PMeshInstFX.GetMesh()->Max();
	__Vector3 vMin = m_PMeshInstFX.GetMesh()->Min();
	__Vector3 vInterval = vMax - vMin;
	__Vector3 vTmp;
	float fHeight = vMax.y - vMin.y;
	if(m_pFXTailBundle[0])
	{
		mtx.Identity();
		mtx *= m_Matrix;
		mtx *= mtxJoint;
		mtx *= mtxParent;

		for(int i=1;i<MAX_FXTAIL;i++)
		{
			if(m_pFXTailBundle[i])
			{
				vTmp.Set( vMin.x + (vInterval.x * 0.25f) + (vInterval.x * (float)(rand()%50) / 100.0f),
					vMin.y + (vInterval.y * 0.25f) + (vInterval.y * (float)(rand()%50) / 100.0f),
					vMin.z + (vInterval.z * 0.25f) + (vInterval.z * (float)(rand()%50) / 100.0f));
				
				m_pFXTailBundle[i]->m_vPos = vTmp * mtx;
				m_pFXTailBundle[i]->Tick();
				m_pFXTailBundle[i]->Render();
			}
		}
	}

	if(m_pFXPart->m_dwRenderFlag & RF_ALPHABLENDING)
	{
		int iTexIdx = m_pFXPart->m_iTexIdx;
		mtx = m_Matrix;
		mtx *= mtxJoint;
		mtx *= mtxParent;

		float fCameraDist = (s_CameraData.vEye - mtx.Pos()).Magnitude();

		m_PMeshInstFX.SetLOD(fCameraDist*s_CameraData.fFOV);
		
		__AlphaPrimitive* pAP = s_AlphaMgr.Add();
		if(pAP)
		{
			pAP->bUseVB				= FALSE;
			pAP->dwBlendDest		= m_pFXPart->m_dwDestBlend;
			pAP->dwBlendSrc			= m_pFXPart->m_dwSrcBlend;
			pAP->dwFVF				= FVF_VNT1;
			pAP->dwPrimitiveSize	= sizeof(__VertexT1);
			pAP->fCameraDistance	= fCameraDist + fHeight;

			pAP->pSRV				= nullptr;
			if(m_pFXPart->m_ppRefTex[iTexIdx])
				pAP->pSRV = m_pFXPart->m_ppRefTex[iTexIdx]->GetSRV();
			
			pAP->ePrimitiveType		= D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
			pAP->nPrimitiveCount	= m_PMeshInstFX.GetNumIndices() / 3;
			pAP->nRenderFlags		= m_pFXPart->m_dwRenderFlag;
			pAP->nVertexCount		= m_PMeshInstFX.GetNumVertices();
			pAP->MtxWorld			= mtx;
			pAP->pVertices			= m_PMeshInstFX.GetVertices();
			pAP->pwIndices			= m_PMeshInstFX.GetIndices();
		}

		float fArg1 = m_pFXMainBundle->m_fLife * 1.2f;
		float fArg2 = (0.07f * (fArg1 - (int)fArg1)) - 0.035f;
		__Vector3 vArg2 = pvAxis[0].n * fArg2;

		mtx.Identity();
		mtx.RotationY(-__PI / 36.0f);
		mtx += vArg2;
		mtx *= m_Matrix;
		mtx *= mtxJoint;
		mtx *= mtxParent;

		pAP = s_AlphaMgr.Add();
		if(pAP)
		{
			pAP->bUseVB				= FALSE;
			pAP->dwBlendDest		= m_pFXPart->m_dwDestBlend;
			pAP->dwBlendSrc			= m_pFXPart->m_dwSrcBlend;
			pAP->dwFVF				= FVF_VNT1;
			pAP->dwPrimitiveSize	= sizeof(__VertexT1);
			pAP->fCameraDistance	= (s_CameraData.vEye - mtx.Pos()).Magnitude() + fHeight;

			pAP->pSRV				= nullptr;
			iTexIdx = (iTexIdx+1) % m_pFXPart->m_iNumTex;
			if(m_pFXPart->m_ppRefTex[iTexIdx])
				pAP->pSRV = m_pFXPart->m_ppRefTex[iTexIdx]->GetSRV();
			
			pAP->ePrimitiveType		= D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
			pAP->nPrimitiveCount	= m_PMeshInstFX.GetNumIndices() / 3;
			pAP->nRenderFlags		= m_pFXPart->m_dwRenderFlag;
			pAP->nVertexCount		= m_PMeshInstFX.GetNumVertices();
			pAP->MtxWorld			= mtx;
			pAP->pVertices			= m_PMeshInstFX.GetVertices();
			pAP->pwIndices			= m_PMeshInstFX.GetIndices();
		}

		mtx.Identity();
		mtx.RotationY(__PI / 36.0f);
		mtx -= vArg2;
		mtx *= m_Matrix;
		mtx *= mtxJoint;
		mtx *= mtxParent;

		pAP = s_AlphaMgr.Add();
		if(pAP)
		{
			pAP->bUseVB			= FALSE;
			pAP->dwBlendDest		= m_pFXPart->m_dwDestBlend;
			pAP->dwBlendSrc		= m_pFXPart->m_dwSrcBlend;
			pAP->dwFVF				= FVF_VNT1;
			pAP->dwPrimitiveSize	= sizeof(__VertexT1);
			pAP->fCameraDistance	= (s_CameraData.vEye - mtx.Pos()).Magnitude() + fHeight;

			pAP->pSRV				= nullptr;
			iTexIdx = (iTexIdx+1) % m_pFXPart->m_iNumTex;
			if(m_pFXPart->m_ppRefTex[iTexIdx])
				pAP->pSRV = m_pFXPart->m_ppRefTex[iTexIdx]->GetSRV();
			
			pAP->ePrimitiveType	= D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
			pAP->nPrimitiveCount	= m_PMeshInstFX.GetNumIndices() / 3;
			pAP->nRenderFlags		= m_pFXPart->m_dwRenderFlag;
			pAP->nVertexCount		= m_PMeshInstFX.GetNumVertices();
			pAP->MtxWorld			= mtx;
			pAP->pVertices			= m_PMeshInstFX.GetVertices();
			pAP->pwIndices			= m_PMeshInstFX.GetIndices();
		}
	}
	return;
}

CN3CPlug_Cloak::CN3CPlug_Cloak()
{
	CN3CPlugBase::CN3CPlugBase();
}

CN3CPlug_Cloak::~CN3CPlug_Cloak()
{
	Release();
}

void CN3CPlug_Cloak::Release()
{
	CN3CPlugBase::Release();
}

bool CN3CPlug_Cloak::Load(HANDLE hFile)
{
	CN3CPlugBase::Load(hFile);
#ifdef _N3GAME
	m_Cloak.Init(this);
#endif
	return 0;
}

#ifdef _N3TOOL
bool CN3CPlug_Cloak::Save(HANDLE hFile)
{
	CN3CPlugBase::Save(hFile);
	return 0;
}
#endif
void CN3CPlug_Cloak::Render(const __Matrix44& mtxParent, const __Matrix44& mtxJoint)
{
#ifdef _N3TOOL
	CN3CPlugBase::Render(mtxParent, mtxJoint);
#endif
#ifdef _N3GAME
	static __Matrix44 mtx;
	mtx = m_Matrix;
	mtx *= mtxJoint;
	mtx *= mtxParent;
	m_Cloak.Render(mtx);
#endif
}

void CN3CPlug_Cloak::SetLOD(int nLOD)
{
#ifdef _N3GAME
	m_Cloak.SetLOD(nLOD);
#endif
}

int CN3Chr::s_iLODDelta = 0;

CN3Chr::CN3Chr()
{
	m_dwType |= OBJ_CHARACTER;

	m_pRootJointRef = nullptr;
	m_pRootJointRef = nullptr;

	m_pAniCtrlRef = nullptr;
	m_pMeshCollision = nullptr;
	m_pFXPlug = nullptr;

	m_fAniSpeedDelta = 1.0f;

	this->Release();
}

CN3Chr::~CN3Chr()
{
	s_MngJoint.Delete(&m_pRootJointRef);

	for (auto itr = m_Parts.begin(); itr != m_Parts.end(); ++itr)
		delete *itr;
	m_Parts.clear();

	for (auto itr = m_Plugs.begin(); itr != m_Plugs.end(); ++itr)
		delete *itr;
	m_Plugs.clear();

	for (auto itr = m_vTraces.begin(); itr != m_vTraces.end(); ++itr)
		delete *itr;
	m_vTraces.clear();

	s_MngAniCtrl.Delete(&m_pAniCtrlRef);

	delete m_pMeshCollision; m_pMeshCollision = nullptr;

	delete m_pFXPlug;
}

void CN3Chr::Release()
{
	m_nLOD = 0;

	s_MngJoint.Delete(&m_pRootJointRef);

	m_JointRefs.clear();
	m_MtxJoints.clear();
	m_MtxInverses.clear();

	for (auto itr = m_Parts.begin(); itr != m_Parts.end(); ++itr)
		delete *itr;
	m_Parts.clear();

	for (auto itr = m_Plugs.begin(); itr != m_Plugs.end(); ++itr)
		delete *itr;
	m_Plugs.clear();

	for (auto itr = m_vTraces.begin(); itr != m_vTraces.end(); ++itr)
		delete *itr;
	m_vTraces.clear();

	s_MngAniCtrl.Delete(&m_pAniCtrlRef);

	for(int i = 0; i < MAX_CHR_ANI_PART; i++)
	{
		m_nJointPartStarts[i] = -1;
		m_nJointPartEnds[i] = -1;

		m_FrmCtrl.Init();
		m_FrmCtrlUpper.Init();
	}

	m_fAniSpeedDelta = 1.0f;

	delete m_pMeshCollision; m_pMeshCollision = nullptr;

	if (m_pFXPlug) {delete m_pFXPlug; m_pFXPlug = nullptr;}

	CN3TransformCollision::Release();
}

bool CN3Chr::Load(HANDLE hFile)
{
	if(m_pRootJointRef != nullptr) CN3Chr::Release();

	CN3TransformCollision::Load(hFile);

	DWORD dwRWC = 0;
	
	int nL = 0;
	char szFN[512] = "";

	ReadFile(hFile, &nL, 4, &dwRWC, NULL);
	ReadFile(hFile, szFN, nL, &dwRWC, NULL); szFN[nL] = NULL;
	this->JointSet(szFN);

	int iPC = 0;
	ReadFile(hFile, &iPC, 4, &dwRWC, NULL);
	this->PartAlloc(iPC);
	for(int i = 0; i < iPC; i++)
	{
		nL = 0;
		ReadFile(hFile, &nL, 4, &dwRWC, NULL);
		if(nL > 0)
		{
			ReadFile(hFile, szFN, nL, &dwRWC, NULL); szFN[nL] = NULL;
			m_Parts[i]->LoadFromFile(szFN);
		}
	}
	
	m_Plugs.clear();
	ReadFile(hFile, &iPC, 4, &dwRWC, NULL);
	this->PlugAlloc(iPC);
	for(int i = 0; i < iPC; i++)
	{
		nL = 0;
		ReadFile(hFile, &nL, 4, &dwRWC, NULL);
		if(nL > 0)
		{
			ReadFile(hFile, szFN, nL, &dwRWC, NULL); szFN[nL] = NULL;
			m_Plugs[i]->LoadFromFile(szFN);
		}
	}

	nL = 0;
	ReadFile(hFile, &nL, 4, &dwRWC, NULL);
	if(nL > 0)
	{
		ReadFile(hFile, szFN, nL, &dwRWC, NULL); szFN[nL] = NULL;
		this->AniCtrlSet(szFN);
	}

	ReadFile(hFile, m_nJointPartStarts, sizeof(m_nJointPartStarts), &dwRWC, NULL);
	ReadFile(hFile, m_nJointPartEnds, sizeof(m_nJointPartEnds), &dwRWC, NULL);

	nL = 0;
	ReadFile(hFile, &nL, sizeof(nL), &dwRWC, NULL);
	if (nL > 0)
	{
		ReadFile(hFile, szFN, nL, &dwRWC, NULL); szFN[nL] = NULL;
		FXPlugSet(szFN);
	}
	

	this->Init();

	return 0;
}

__AnimData* CN3Chr::AniDataCur()
{
	if(nullptr == m_pAniCtrlRef) return nullptr;
	return m_pAniCtrlRef->DataGet(m_FrmCtrl.iAni);
}

#ifdef _N3TOOL
__AnimData* CN3Chr::AniDataUpper()
{
	if(nullptr == m_pAniCtrlRef) return nullptr;
	return m_pAniCtrlRef->DataGet(m_FrmCtrlUpper.iAni);
}

bool CN3Chr::Save(HANDLE hFile)
{
	CN3TransformCollision::Save(hFile);

	DWORD dwRWC = 0;
	int nL = 0;

	if(m_pRootJointRef) nL = (int)m_pRootJointRef->FileName().size();
	WriteFile(hFile, &nL, 4, &dwRWC, NULL);
	if(nL > 0) WriteFile(hFile, m_pRootJointRef->FileName().c_str(), nL, &dwRWC, NULL);

	std::vector<CN3CPart*> PartsTmp = m_Parts;
	m_Parts.clear();
	m_Parts.resize(64);

	it_CPart it = PartsTmp.begin(), itEnd = PartsTmp.end();
	CN3CPart* pPart = nullptr;
	for(; it != itEnd; it++)
	{
		pPart = *it;
		
		bool bHaveData = false;
		if(pPart->m_pSkinsRef)
		{
			for(int j = 0; j < MAX_CHR_LOD; j++)
			{
				if(pPart->m_pSkinsRef->m_Skins[j].VertexCount() > 0)
				{
					bHaveData = true;
					break;
				}
			}
		}

		if(bHaveData)
		{
			m_Parts.push_back(pPart);
		}
		else
		{
			delete pPart;
			*it = nullptr;
		}
	}

	int iPC = (int)m_Parts.size();
	WriteFile(hFile, &iPC, 4, &dwRWC, NULL);
	int i;
	for(i = 0; i < iPC; i++)
	{
		nL = (int)m_Parts[i]->FileName().size();
		if(nL <= 0)
		{
			char szFNTmp[256];
			wsprintfA(szFNTmp, "%s_Default%d.N3CPart", m_szName.c_str(), i);
			m_Parts[i]->FileNameSet(szFNTmp);
		}
		nL = (int)m_Parts[i]->FileName().size();
		WriteFile(hFile, &nL, 4, &dwRWC, NULL);
		WriteFile(hFile, m_Parts[i]->FileName().c_str(), nL, &dwRWC, NULL);
		m_Parts[i]->SaveToFile();
	}
	
	iPC = (int)m_Plugs.size();
	WriteFile(hFile, &iPC, 4, &dwRWC, NULL);
	for(i = 0; i < iPC; i++)
	{
		nL = (int)m_Plugs[i]->FileName().size();
		if(nL <= 0)
		{
			char szFNTmp[256];
			wsprintfA(szFNTmp, "%s_Default%d.N3CPlug", m_szName.c_str(), i);
			m_Plugs[i]->FileNameSet(szFNTmp);
			i++;
		}

		nL = (int)m_Plugs[i]->FileName().size();
		WriteFile(hFile, &nL, 4, &dwRWC, NULL);
		WriteFile(hFile, m_Plugs[i]->FileName().c_str(), nL, &dwRWC, NULL);
		m_Plugs[i]->SaveToFile();
	}
	
	nL = 0;
	if(m_pAniCtrlRef) nL = (int)m_pAniCtrlRef->FileName().size();
	WriteFile(hFile, &nL, 4, &dwRWC, NULL);
	if(nL > 0)
	{
		WriteFile(hFile, m_pAniCtrlRef->FileName().c_str(), nL, &dwRWC, NULL);
	}

	WriteFile(hFile, m_nJointPartStarts, sizeof(m_nJointPartStarts), &dwRWC, NULL);
	WriteFile(hFile, m_nJointPartEnds, sizeof(m_nJointPartEnds), &dwRWC, NULL);

	nL = 0;
	if (m_pFXPlug) nL = (int)m_pFXPlug->FileName().size();
	WriteFile(hFile, &nL, sizeof(nL), &dwRWC, NULL);
	if (nL>0)
	{
		WriteFile(hFile, m_pFXPlug->FileName().c_str(), nL, &dwRWC, NULL);
		m_pFXPlug->SaveToFile();
	}

	return true;
}
#endif

void CN3Chr::Tick(float fFrm)
{
	if(nullptr == m_pRootJointRef)
	{
		m_nLOD = -1;
		return;
	}

	float fDist = (m_vPos - s_CameraData.vEye).Magnitude();
	if(fDist > s_CameraData.fFP + m_fRadius * 2.0f)
	{
		m_nLOD = -1;
		return;
	}

	m_nLOD = MAX_CHR_LOD;
	float fLOD = fDist * s_CameraData.fFOV / (m_fRadius * m_vScale.x);
	for(int i = 0; i < MAX_CHR_LOD; i++)
	{
		if(fLOD < CHR_LOD_CALCULATION_VALUES[0][i])
		{
			m_nLOD = i;
			break;
		}
	}
	if(m_nLOD < 0 && m_nLOD >= MAX_CHR_LOD) return;

	static __Vector3 vPos2;
	vPos2 = m_vPos;
	vPos2.y += 1.8f;
	float fOffset = m_fRadius * 3.0f + 2.0f;
	if(	s_CameraData.IsOutOfFrustum(m_vPos, fOffset) &&
		s_CameraData.IsOutOfFrustum(vPos2, fOffset) )
	{
		m_nLOD = -1;
		return;
	}

	m_FrmCtrl.fFrmPrev = m_FrmCtrl.fFrmCur;
	m_FrmCtrlUpper.fFrmPrev = m_FrmCtrlUpper.fFrmCur;

	if(fFrm == FRAME_SELFPLAY) this->TickAnimationFrame();
	else
	{
		int iJC = (int)m_JointRefs.size();
		for(int i = 0; i < iJC; i++)
		{
			m_JointRefs[i]->TickAnimationKey(fFrm);
			m_JointRefs[i]->ReCalcMatrix();
			m_MtxJoints[i] = m_JointRefs[i]->m_Matrix;
		}

		m_FrmCtrl.fFrmCur = fFrm;
		m_FrmCtrl.fBlendFrm = fFrm;
		m_FrmCtrl.fBlendTime = 0;
	}

	if(!m_Plugs.empty()) this->TickPlugs(fLOD);

	if (m_pFXPlug) m_pFXPlug->Tick(this);

}

void CN3Chr::TickAnimationFrame()
{
	if(nullptr == m_FrmCtrl.pAniData) return;

	if(	(m_FrmCtrl.pAniData->iBlendFlags & 1) &&
		m_FrmCtrl.iAniLoop > 0 && 
		m_FrmCtrl.bProcessingDelayNow && 
		m_FrmCtrl.fBlendTime == 0)
	{
		m_FrmCtrl.fBlendTime = m_FrmCtrl.pAniData->fTimeBlend;
		m_FrmCtrl.fBlendTimeCur = 0.0f;
		m_FrmCtrl.fBlendFrm = m_FrmCtrl.pAniData->fFrmEnd;
		m_FrmCtrl.fFrmCur = m_FrmCtrl.pAniData->fFrmStart;
		m_FrmCtrl.iAniLoop = 0;
	}

	float fDelta = s_fSecPerFrm * m_fAniSpeedDelta;

	if(0.0f != m_FrmCtrl.fBlendTime)
	{
		m_FrmCtrl.fBlendTimeCur += fDelta;
		if(m_FrmCtrl.fBlendTimeCur > m_FrmCtrl.fBlendTime)
		{
			m_FrmCtrl.fBlendTime = 0.0f;
			m_FrmCtrl.fBlendTimeCur = 0.0f;
			m_FrmCtrl.bProcessingDelayNow = false;
		}
	}
	else
	{
		m_FrmCtrl.fFrmCur += m_FrmCtrl.pAniData->fFrmPerSec * fDelta;
		if(m_FrmCtrl.fFrmCur < m_FrmCtrl.pAniData->fFrmStart) m_FrmCtrl.fFrmCur = m_FrmCtrl.pAniData->fFrmStart;
		if(m_FrmCtrl.fFrmCur > m_FrmCtrl.pAniData->fFrmEnd)
		{
			if(m_FrmCtrl.fFreezeTime > 0)
			{
				m_FrmCtrl.fFrmCur = m_FrmCtrl.pAniData->fFrmEnd;
				m_FrmCtrl.fFreezeTime -= fDelta;
				if(m_FrmCtrl.fFreezeTime < 0)
				{
					m_FrmCtrl.fFreezeTime = 0;
					m_FrmCtrl.iAniLoop++;
				}
			}
			else
			{
				m_FrmCtrl.fFreezeTime = 0;
				m_FrmCtrl.iAniLoop++;

				if(m_FrmCtrl.bOnceAndFreeze) m_FrmCtrl.fFrmCur = m_FrmCtrl.pAniData->fFrmEnd;
				else if(m_FrmCtrl.pAniData->iBlendFlags & 1)
				{
					m_FrmCtrl.fFrmCur = m_FrmCtrl.pAniData->fFrmEnd;
					m_FrmCtrl.bProcessingDelayNow = true;
				}
				else
				{
					float fFrmDiff = m_FrmCtrl.pAniData->fFrmEnd - m_FrmCtrl.pAniData->fFrmStart;
					if(fFrmDiff > 0) m_FrmCtrl.fFrmCur -= m_FrmCtrl.pAniData->fFrmEnd - m_FrmCtrl.pAniData->fFrmStart;
					else m_FrmCtrl.fFrmCur = m_FrmCtrl.pAniData->fFrmStart;
				}
			}
		}
	}

	if(m_FrmCtrlUpper.pAniData)
	{
		if(0.0f != m_FrmCtrlUpper.fBlendTime)
		{
			m_FrmCtrlUpper.fBlendTimeCur += fDelta;
			if(	m_FrmCtrlUpper.fBlendTimeCur > m_FrmCtrlUpper.fBlendTime)
			{
				if( m_FrmCtrlUpper.iAniLoop > 0)
					m_FrmCtrlUpper.Init();
				else
					m_FrmCtrlUpper.fBlendTime = 0;
			}
		}
		else
		{
			m_FrmCtrlUpper.fFrmCur += m_FrmCtrlUpper.pAniData->fFrmPerSec * fDelta;
			if(m_FrmCtrlUpper.fFrmCur < m_FrmCtrlUpper.pAniData->fFrmStart) m_FrmCtrlUpper.fFrmCur = m_FrmCtrlUpper.pAniData->fFrmStart;
			if(m_FrmCtrlUpper.fFrmCur > m_FrmCtrlUpper.pAniData->fFrmEnd)
			{
				if(m_FrmCtrlUpper.fFreezeTime > 0)
				{
					m_FrmCtrlUpper.fFrmCur = m_FrmCtrlUpper.pAniData->fFrmEnd;

					m_FrmCtrlUpper.fFreezeTime -= fDelta;
					if(m_FrmCtrlUpper.fFreezeTime < 0) m_FrmCtrlUpper.fFreezeTime = 0;
				}
				else
				{
					m_FrmCtrlUpper.iAniLoop++;
					m_FrmCtrlUpper.fBlendFrm = m_FrmCtrlUpper.pAniData->fFrmEnd;
					m_FrmCtrlUpper.fBlendTime = m_FrmCtrlUpper.pAniData->fTimeBlend;
					m_FrmCtrlUpper.fBlendTimeCur = 0;
				}
			}
		}
	}
}

void CN3Chr::TickJoints()
{
	if(nullptr == m_FrmCtrlUpper.pAniData)
	{
		int iJC = (int)m_JointRefs.size();
		for(int i = 0; i < iJC; i++)
		{
			if(m_FrmCtrl.fBlendTime > 0)
			{
				float fBlendFactor = m_FrmCtrl.fBlendTimeCur / m_FrmCtrl.fBlendTime;
				m_JointRefs[i]->ReCalcMatrixBlended(m_FrmCtrl.fFrmCur, m_FrmCtrl.fBlendFrm, fBlendFactor);
			}
			else
			{
				m_JointRefs[i]->TickAnimationKey(m_FrmCtrl.fFrmCur);
				m_JointRefs[i]->ReCalcMatrix();
			}
			m_MtxJoints[i] = m_JointRefs[i]->m_Matrix;
		}
	}
	else
	{
		__FrmCtrl* pFrmCtrls[2] = { &m_FrmCtrl, &m_FrmCtrlUpper };
		for(int i = 0; i < MAX_CHR_ANI_PART; i++)
		{
			if(0 == i)
			{
				if(pFrmCtrls[i]->fBlendTime > 0)
				{
					float fBlendFactor = pFrmCtrls[i]->fBlendTimeCur / pFrmCtrls[i]->fBlendTime;
					m_pRootJointRef->ReCalcMatrixBlended(pFrmCtrls[i]->fFrmCur, pFrmCtrls[i]->fBlendFrm, fBlendFactor);
				}
				else
				{
					m_pRootJointRef->TickAnimationKey(pFrmCtrls[i]->fFrmCur);
					m_pRootJointRef->ReCalcMatrix();
				}
				m_MtxJoints[i] = m_pRootJointRef->m_Matrix;
			}

			if(m_nJointPartStarts[i] > 0)
			{
				float fBlendFactor = pFrmCtrls[i]->fBlendTimeCur / pFrmCtrls[i]->fBlendTime;
				for(int j = m_nJointPartStarts[i]; j <= m_nJointPartEnds[i]; j++)
				{
					if(pFrmCtrls[i]->fBlendTime > 0)
						m_JointRefs[j]->ReCalcMatrixBlended(pFrmCtrls[i]->fFrmCur, pFrmCtrls[i]->fBlendFrm, fBlendFactor);
					else
					{
						m_JointRefs[j]->TickAnimationKey(pFrmCtrls[i]->fFrmCur);
						m_JointRefs[j]->ReCalcMatrix();
					}

					m_MtxJoints[j] = m_JointRefs[j]->m_Matrix;
				}
			}
		}
	}
}

void CN3Chr::TickPlugs(float fLOD)
{
	if(nullptr == this->m_pRootJointRef) return;

	CN3CPlug*	pPlug = nullptr;
	
	float fFrmCur = m_FrmCtrl.fFrmCur;

	int iPC = (int)m_Plugs.size();
	for(int i = 0; i < iPC; i++)
	{
		pPlug = m_Plugs[i];
		pPlug->m_PMeshInst.SetLOD(fLOD);
		if (pPlug->m_ePlugType== PLUGTYPE_NORMAL)
		{
			__AnimData* pAniData = m_FrmCtrlUpper.pAniData;
			if(nullptr == pAniData) pAniData = m_FrmCtrl.pAniData;
			if(nullptr == pAniData) continue;
			if(pPlug->m_nTraceStep <= 0) continue;
			
			pPlug->m_bRenderTrace = false;
			if(!(pAniData->fFrmPlugTraceEnd - pAniData->fFrmPlugTraceStart)) continue;
			
			if(	pPlug->m_nTraceStep > 0 && 
				fFrmCur >= pAniData->fFrmPlugTraceStart &&
				fFrmCur <= pAniData->fFrmPlugTraceEnd)
			{
				pPlug->m_bRenderTrace = true;

				int iJTmp = 0;
				float fFrmTmp = fFrmCur;
				__Vector3	vTrace0, vTrace1;
				D3DCOLOR crTraceU = pPlug->m_crTrace;
				D3DCOLOR crTraceL = pPlug->m_crTrace;

				for(int j = 0, k = pPlug->m_nTraceStep; j < pPlug->m_nTraceStep; j++, k--)
				{
					fFrmTmp = fFrmCur - (j*0.2f);
					iJTmp = 0;
					if(fFrmTmp < pAniData->fFrmStart) fFrmTmp = pAniData->fFrmStart;
					
					m_pRootJointRef->Tick(fFrmTmp);

					vTrace0.Set(0,pPlug->m_fTrace0, 0);
					vTrace1.Set(0,pPlug->m_fTrace1, 0);

					vTrace0 *= pPlug->m_Matrix;
					vTrace0 *= m_JointRefs[pPlug->m_nJointIndex]->m_Matrix;
					vTrace1 *= pPlug->m_Matrix;
					vTrace1 *= m_JointRefs[pPlug->m_nJointIndex]->m_Matrix;

					crTraceU =	(pPlug->m_crTrace & 0xff000000) |
								((((pPlug->m_crTrace & 0x00ff0000) >> 16) * k / pPlug->m_nTraceStep) << 16) |
								((((pPlug->m_crTrace & 0x0000ff00) >> 8) * k / pPlug->m_nTraceStep) << 8) |
								((pPlug->m_crTrace & 0x000000ff) * k / pPlug->m_nTraceStep);
					crTraceL =	(crTraceU & 0xff000000) | ((crTraceU & 0x00fcfcfc) >> 2);

					m_vTraces[i][j*2+0].Set(vTrace0, crTraceL);
					m_vTraces[i][j*2+1].Set(vTrace1, crTraceU);
				}
			}
		}
	}
}

void CN3Chr::RemakePlugTracePolygons()
{
	for (auto itr = m_vTraces.begin(); itr != m_vTraces.end(); ++itr)
		delete *itr;
	m_vTraces.clear();

	if (m_Plugs.empty())
		return;

	size_t iPC = m_Plugs.size();
	m_vTraces.assign(iPC, nullptr);
	for(size_t i = 0; i < iPC; i++)
	{
		int iTS = m_Plugs[i]->m_nTraceStep;
		if(iTS <= 0) continue;

		m_vTraces[i] = new __VertexColor[iTS * 2];
	}
}

void CN3Chr::Render()
{
	if(nullptr == m_pRootJointRef) return;
	if(m_nLOD < 0 || m_nLOD >= MAX_CHR_LOD) return;


#ifdef _DEBUG
	CN3Base::s_RenderInfo.nChr++;
#endif

	if(s_iLODDelta > 0)
	{
		m_nLOD = MAX_CHR_LOD;
		float fDist = (m_vPos - s_CameraData.vEye).Magnitude();
		float fLOD = fDist * s_CameraData.fFOV / (m_fRadius * m_vScale.x);
		for(int i = 0; i < MAX_CHR_LOD; i++)
		{
			if(fLOD < CHR_LOD_CALCULATION_VALUES[s_iLODDelta][i])
			{
				m_nLOD = i;
				break;
			}
		}
		if(m_nLOD >= MAX_CHR_LOD) m_nLOD = MAX_CHR_LOD - 1;
	}

	s_RenderStateMgr->SetWorldMatrix(m_Matrix);
	this->TickJoints();
	this->BuildMesh();

	int iPC = (int)m_Parts.size();
	for(int i = 0; i < iPC; i++)
	{
		m_Parts[i]->Render(m_nLOD);
	}

	CN3CPlug* pPlug = nullptr;
	iPC = (int)m_Plugs.size();
	for(int i = 0; i < iPC; i++)
	{
		pPlug = m_Plugs[i];
		
		if(false == pPlug->m_bVisible) continue;

		if(pPlug->m_nJointIndex < 0) {
			continue;
		}

		pPlug->Render(m_Matrix, m_MtxJoints[pPlug->m_nJointIndex]);

		if (pPlug->m_ePlugType == PLUGTYPE_NORMAL)
		{
			if(pPlug->m_nTraceStep <= 1) continue;
			if(false == pPlug->m_bRenderTrace) continue;

			__AlphaPrimitive* pAP = s_AlphaMgr.Add();
			if(pAP)
			{
				pAP->bUseVB				= FALSE;
				pAP->dwBlendDest		= D3D11_BLEND_ONE;
#ifdef _REPENT
				pAP->dwBlendSrc			= D3D11_BLEND_ONE;
#else
				pAP->dwBlendSrc			= D3D11_BLEND_SRC_COLOR;
#endif
				pAP->dwFVF				= FVF_CV;
				pAP->dwPrimitiveSize	= sizeof(__VertexColor);
				pAP->fCameraDistance	= (s_CameraData.vEye - m_Matrix.Pos()).Magnitude();
				pAP->pSRV				= nullptr;
				pAP->ePrimitiveType		= D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP;
				pAP->nPrimitiveCount	= (pPlug->m_nTraceStep-1)*2;
				pAP->nRenderFlags		= RF_DOUBLESIDED | RF_DIFFUSEALPHA | RF_NOTUSELIGHT | RF_NOTZWRITE;
				pAP->nVertexCount		= (pPlug->m_nTraceStep)*2;
				pAP->MtxWorld			= m_Matrix;
				pAP->pVertices			= m_vTraces[i];
				pAP->pwIndices			= nullptr;
			}
		}
		else if (pPlug->m_ePlugType == PLUGTYPE_CLOAK)
		{
		}
	}

	if (m_pFXPlug) m_pFXPlug->Render();
}


void CN3Chr::BuildMesh()
{
	if(m_nLOD < 0 || m_nLOD >= MAX_CHR_LOD) return;
	if(m_MtxJoints.empty() || m_MtxInverses.empty()) return;
	__ASSERT(m_pRootJointRef, "Joint pointer is NULL!");

	float fWeight = 0;
	int nJIndex = 0, nAffect = 0;

	int i = 0, j = 0, k = 0, nVC = 0;
	CN3IMesh* pIMesh = nullptr;
	CN3Skin* pSkin = nullptr;

	__Matrix44* pMtxJs = &(m_MtxJoints[0]);
	__Matrix44* pMtxJIs = &(m_MtxInverses[0]);

	int iPC = (int)m_Parts.size();
	for(i = 0; i < iPC; i++)
	{
		pSkin = m_Parts[i]->Skin(m_nLOD);
		if(nullptr == pSkin) continue;

		__VertexXyzNormal* pVDest = pSkin->Vertices();
		__VertexSkinned* pVSrc = pSkin->SkinVertices();
		if(nullptr == pVDest || nullptr == pVSrc) continue;

		nVC = pSkin->VertexCount();
		__Vector3 vFinal;
		int nAffect = 0;
		float* pfWeights = nullptr;
		for(j = 0; j < nVC; j++)
		{

			nAffect = pVSrc[j].nAffect;
			if(1 == nAffect)
			{
				nJIndex = pVSrc[j].pnJoints[0];
				pVDest[j] = (pVSrc[j].vOrigin * pMtxJIs[nJIndex]) * pMtxJs[nJIndex];
			}
			else if(nAffect > 1) 
			{
				vFinal.Zero();
				pfWeights = pVSrc[j].pfWeights;
				for(k = 0; k < nAffect; k++)
				{
					nJIndex = pVSrc[j].pnJoints[k];
					vFinal += ((pVSrc[j].vOrigin * pMtxJIs[nJIndex]) * pMtxJs[nJIndex]) * pfWeights[k];
				}
				pVDest[j] = vFinal;
			}
		}
	}

}

void CN3Chr::BuildMesh(int nLOD)
{
	if(nLOD < 0 || nLOD >= MAX_CHR_LOD) return;
	if(m_MtxJoints.empty() || m_MtxInverses.empty()) return;
	__ASSERT(m_pRootJointRef, "Joint pointer is NULL!");

	float fWeight = 0;
	int nJIndex = 0, nAffect = 0;

	int i = 0, j = 0, k = 0, nVC = 0;
	CN3IMesh* pIMesh = nullptr;
	CN3Skin* pSkin = nullptr;

	__Matrix44* pMtxJs = &(m_MtxJoints[0]);
	__Matrix44* pMtxJIs = &(m_MtxInverses[0]);

	int iPC = (int)m_Parts.size();
	for(i = 0; i < iPC; i++)
	{
		pSkin = m_Parts[i]->Skin(nLOD);
		if(nullptr == pSkin) continue;

		__VertexXyzNormal* pVDest = pSkin->Vertices();
		__VertexSkinned* pVSrc = pSkin->SkinVertices();
		if(nullptr == pVDest || nullptr == pVSrc) continue;

		nVC = pSkin->VertexCount();
		__Vector3 vFinal;
		int nAffect = 0;
		float* pfWeights = nullptr;
		for(j = 0; j < nVC; j++)
		{

			nAffect = pVSrc[j].nAffect;
			if(1 == nAffect)
			{
				nJIndex = pVSrc[j].pnJoints[0];
				pVDest[j] = (pVSrc[j].vOrigin * pMtxJIs[nJIndex]) * pMtxJs[nJIndex];
			}
			else if(nAffect > 1) 
			{
				vFinal.Zero();
				pfWeights = pVSrc[j].pfWeights;
				for(k = 0; k < nAffect; k++)
				{
					nJIndex = pVSrc[j].pnJoints[k];
					vFinal += ((pVSrc[j].vOrigin * pMtxJIs[nJIndex]) * pMtxJs[nJIndex]) * pfWeights[k];
				}
				pVDest[j] = vFinal;
			}
		}
	}
}

void CN3Chr::Init()
{
	if(nullptr == m_pRootJointRef) return;

	int iJC = 0;
	__Matrix44 mtxTmp; mtxTmp.Identity();
	m_pRootJointRef->NodeCount(iJC);
	m_JointRefs.assign(iJC, nullptr);
	m_MtxJoints.assign(iJC, mtxTmp);
	m_MtxInverses.assign(iJC, mtxTmp);
	
	int nJI = 0;
	m_pRootJointRef->Tick(0);
	for(int i = 0; i < iJC; i++)
	{
		m_JointRefs[i] = nullptr;
		m_pRootJointRef->FindPointerByID(i, m_JointRefs[i]);
		XMMATRIX mtxInv = XMMatrixInverse(nullptr, XMLoadFloat4x4((XMFLOAT4X4*)&(m_JointRefs[i]->m_Matrix)));
		XMStoreFloat4x4((XMFLOAT4X4*)&(m_MtxInverses[i]), mtxInv);
		m_MtxJoints[i] = m_JointRefs[i]->m_Matrix;
	}

	this->RemakePlugTracePolygons();

	this->FindMinMax();
	
	if(nullptr == m_pMeshCollision) m_pMeshCollision = new CN3VMesh();
	m_pMeshCollision->CreateCube(m_vMin, m_vMax);
}

void CN3Chr::JointSet(const std::string& szFN)
{
	bool bNeedInit = false;
	if(nullptr == m_pRootJointRef) bNeedInit = true;
	else if(m_pRootJointRef && m_pRootJointRef->FileName() != szFN) bNeedInit = true;

	if(bNeedInit)
	{
		s_MngJoint.Delete(&m_pRootJointRef);
		m_pRootJointRef = s_MngJoint.Get(szFN);
		this->Init();
	}
}

void CN3Chr::PartAlloc(int iCount)
{
	int iPC = (int)m_Parts.size();
	for(int i = 0; i < iPC; i++) delete m_Parts[i];
	m_Parts.clear();
		
	if(iCount > 0) 
	{
		m_Parts.assign(iCount, nullptr);
		for(int i = 0; i < iCount; i++) m_Parts[i] = new CN3CPart();
	}
}

void CN3Chr::PartDelete(size_t iIndex)
{
	if (iIndex >= m_Parts.size()) return;

	auto it = m_Parts.begin();
	std::advance(it, iIndex);

	delete *it;
	m_Parts.erase(it);
}

CN3CPart* CN3Chr::PartSet(size_t iIndex, const std::string& szFN)
{
	if (iIndex >= m_Parts.size()) return nullptr;
	if (m_Parts[iIndex]->FileName() == szFN) return m_Parts[iIndex];

	if (szFN.empty()) m_Parts[iIndex]->Release();
	else m_Parts[iIndex]->LoadFromFile(szFN);
	
	return m_Parts[iIndex];
}

void CN3Chr::PlugDelete(size_t iIndex)
{
	if (iIndex >= m_Plugs.size())
		return;

	auto it = m_Plugs.begin();
	std::advance(it, iIndex);

	delete *it;
	m_Plugs.erase(it);
}

CN3CPlug* CN3Chr::PlugSet(size_t iIndex, const std::string& szFN)
{
	if (iIndex >= m_Plugs.size()) return nullptr;
		
	if (m_Plugs[iIndex]->FileName() == szFN) return m_Plugs[iIndex];

	 if(szFN.empty()) m_Plugs[iIndex]->Release();
	else m_Plugs[iIndex]->LoadFromFile(szFN);
	
	this->RemakePlugTracePolygons();

	return m_Plugs[iIndex];
}

void CN3Chr::PlugAlloc(int iCount)
{
	for (auto itr = m_Plugs.begin(); itr != m_Plugs.end(); ++itr)
		delete *itr;
	m_Plugs.clear();
		
	if(iCount > 0) 
	{
		m_Plugs.assign(iCount, nullptr);
		for(int i = 0; i < iCount; i++) m_Plugs[i] = new CN3CPlug();
	}
}

void CN3Chr::AniCtrlSet(const std::string& szFN)
{
	s_MngAniCtrl.Delete(&m_pAniCtrlRef);
	m_pAniCtrlRef = s_MngAniCtrl.Get(szFN);
	
	for(int i = 0; i < MAX_CHR_ANI_PART; i++)
	{
		m_FrmCtrl.iAni = -1;
		m_FrmCtrl.bOnceAndFreeze = false;
		m_FrmCtrl.fFrmCur = 0;
		m_FrmCtrl.fFrmPrev = 0;
		m_FrmCtrl.iAniLoop = 0;
		m_FrmCtrl.pAniData = nullptr;
	}
}

int	CN3Chr::AniCurSet(	int iAni,
						bool bOnceAndFreeze,
						float fBlendTime,
						float fFreezeTime,
						bool bStopUpperAnimation)
{
	if(nullptr == m_pAniCtrlRef) return -1;
	if(iAni == m_FrmCtrl.iAni) return -1;
	if(iAni < 0 || iAni >= m_pAniCtrlRef->Count()) return -1;

	int iAniPrev = m_FrmCtrl.iAni;
	float fFrmPrev = m_FrmCtrl.fFrmCur;

	if(bStopUpperAnimation)
		m_FrmCtrlUpper.Init();
	m_FrmCtrl.Init();

	m_FrmCtrl.iAni = iAni;
	m_FrmCtrl.bOnceAndFreeze = bOnceAndFreeze;
	m_FrmCtrl.fFreezeTime = fFreezeTime;
	m_FrmCtrl.pAniData = m_pAniCtrlRef->DataGet(iAni);

	m_FrmCtrl.fFrmCur = m_FrmCtrl.pAniData->fFrmStart;
	m_FrmCtrl.fFrmPrev = m_FrmCtrl.pAniData->fFrmEnd;
	if(FLT_MIN != fBlendTime) m_FrmCtrl.fBlendTime = fBlendTime;
	else m_FrmCtrl.fBlendTime = m_FrmCtrl.pAniData->fTimeBlend;
	if(m_FrmCtrl.fBlendTime > 0) m_FrmCtrl.fBlendFrm = fFrmPrev;
	else m_FrmCtrl.fBlendFrm = m_FrmCtrl.fFrmCur;

	return iAniPrev;
}

void CN3Chr::AniFixToLastFrame( int iAni )
{
	if(nullptr == m_pAniCtrlRef) return;
	if(iAni == m_FrmCtrl.iAni) return;
	if(iAni < 0 || iAni >= m_pAniCtrlRef->Count()) return;

	__AnimData* pAniData = m_pAniCtrlRef->DataGet(iAni);
	if(nullptr == pAniData) return;

	m_FrmCtrl.Init();
	m_FrmCtrl.iAni = iAni;
	m_FrmCtrl.bOnceAndFreeze = true;
	m_FrmCtrl.pAniData = m_pAniCtrlRef->DataGet(iAni);
	m_FrmCtrl.fBlendTime = 0;
	m_FrmCtrl.fBlendFrm = pAniData->fFrmEnd;
	m_FrmCtrl.fFreezeTime = 1000.0f;
	m_FrmCtrl.fFrmCur = pAniData->fFrmEnd;
	m_FrmCtrl.fFrmPrev = pAniData->fFrmEnd;

	return;
}

void CN3Chr::AniUpperSet(int iAni, float fFreezeTime)
{
	if(nullptr == m_pAniCtrlRef) return;
	if(iAni < 0 || iAni >= m_pAniCtrlRef->Count()) return;
	if(iAni == m_FrmCtrlUpper.iAni) return;

	m_FrmCtrlUpper.Init();

	m_FrmCtrlUpper.iAni = iAni;
	m_FrmCtrlUpper.bOnceAndFreeze = false;
	m_FrmCtrlUpper.pAniData = m_pAniCtrlRef->DataGet(iAni);

	m_FrmCtrlUpper.fBlendTime = m_FrmCtrlUpper.pAniData->fTimeBlend;
	m_FrmCtrlUpper.fBlendTimeCur = 0;
	m_FrmCtrlUpper.fBlendFrm = m_FrmCtrl.fFrmCur;
	m_FrmCtrlUpper.fFreezeTime = fFreezeTime;

	m_FrmCtrlUpper.fFrmCur = m_FrmCtrlUpper.pAniData->fFrmStart;
	m_FrmCtrlUpper.fFrmPrev = m_FrmCtrlUpper.pAniData->fFrmEnd;
}

#ifdef _N3TOOL
void CN3Chr::AniDefaultSet()
{
	s_MngAniCtrl.Delete(&m_pAniCtrlRef);
	s_MngAniCtrl.Release();

	CN3AnimControl* pAniCtrlDefault = new CN3AnimControl();
	pAniCtrlDefault->m_szName = "Default";
	pAniCtrlDefault->FileNameSet("Chr\\Default.N3Anim");
	s_MngAniCtrl.Add(pAniCtrlDefault);
	
	m_pAniCtrlRef = pAniCtrlDefault;
}
#endif


void CN3Chr::JointPartSet(int nAniPart, int nJS, int nJE)
{
	if(nAniPart < 0 || nAniPart >= MAX_CHR_ANI_PART) return;
	if(m_JointRefs.empty()) return;
	int iJC = (int)m_JointRefs.size();
	if(nJE - nJS < 0 || nJS >= iJC || nJE >= iJC) return;

	m_nJointPartStarts[nAniPart] = nJS;
	m_nJointPartEnds[nAniPart] = nJE;
}

void CN3Chr::FindMinMax()
{
	m_vMin.Zero();
	m_vMax.Zero();
	m_fRadius = 0;

	if(m_JointRefs.empty()) return;
	
	this->TickAnimationKey(m_FrmCtrl.fFrmCur);
	this->TickJoints();

	int iJC = (int)m_JointRefs.size();

	__Vector3 vTmp;
	m_vMin.Set(FLT_MAX, FLT_MAX, FLT_MAX);
	m_vMax.Set(-FLT_MAX, -FLT_MAX, -FLT_MAX);

	for(int i = 0; i < iJC; i++)
	{
		vTmp = m_JointRefs[i]->m_Matrix.Pos();
		if(vTmp.x < m_vMin.x) m_vMin.x = vTmp.x;
		if(vTmp.y < m_vMin.y) m_vMin.y = vTmp.y;
		if(vTmp.z < m_vMin.z) m_vMin.z = vTmp.z;
		if(vTmp.x > m_vMax.x) m_vMax.x = vTmp.x;
		if(vTmp.y > m_vMax.y) m_vMax.y = vTmp.y;
		if(vTmp.z > m_vMax.z) m_vMax.z = vTmp.z;
	}

	if(m_vMax.x - m_vMin.x < 0.5f) { m_vMax.x += 0.25f; m_vMin.x -= 0.25f; }
	if(m_vMax.y - m_vMin.y < 0.5f) { m_vMax.y += 0.25f; m_vMin.y -= 0.25f; }
	if(m_vMax.z - m_vMin.z < 0.5f) { m_vMax.z += 0.25f; m_vMin.z -= 0.25f; }

	m_fRadius  = (m_vMax - m_vMin).Magnitude() * 0.5f;
}

int CN3Chr::CheckCollisionPrecisely(int ixScreen, int iyScreen, __Vector3* pvPick)
{
	__Vector3 vPos, vDir;
	::_Convert2D_To_3DCoordinate(ixScreen, iyScreen, CN3Base::s_CameraData.mtxView, CN3Base::s_CameraData.mtxProjection, CN3Base::s_CameraData.vp, vPos, vDir);


	static __Matrix44 mtxWI, mtxWIRot;
	XMMATRIX mtxInv = XMMatrixInverse(nullptr, XMLoadFloat4x4((XMFLOAT4X4*)&m_Matrix));
	XMStoreFloat4x4((XMFLOAT4X4*)&mtxWI, mtxInv);
	mtxWIRot = mtxWI;
	mtxWIRot.PosSet(0,0,0);
	__Vector3 vPos2 = vPos * mtxWI;
	__Vector3 vDir2 = vDir * mtxWIRot;

	CN3VMesh* pvMesh = nullptr;
	__Matrix44 Mtx = m_Matrix;
	pvMesh = CollisionMesh();

	if(nullptr == pvMesh) 
		return -1;

	if(!pvMesh->Pick(Mtx, vPos, vDir, pvPick))
		return -1;

	if(m_nLOD >= 3)
		return 1;

	return this->CheckCollisionPrecisely(vPos2, vDir2, pvPick);

}

int CN3Chr::CheckCollisionPrecisely(const __Vector3 &vPos, const __Vector3 &vDir, __Vector3* pvPick)
{
	this->TickJoints();
	BuildMesh(m_nLOD);

	__Vector3 v0, v1, v2;

	CN3Skin* pSkin = nullptr;
	__Vector3 vPos2 = vPos, vDir2 = vDir;
	int iPC = (int)m_Parts.size();
	for(int i = 0; i < iPC; i++)
	{
		pSkin = m_Parts[i]->Skin(m_nLOD);
		if(nullptr == pSkin) continue;

		if(pSkin->CheckCollisionPrecisely(vPos2, vDir2, pvPick))
		{
			if(pvPick) (*pvPick) *= m_Matrix;
			return i;
		}
	}

	return -1;
}

CN3FXPlug* CN3Chr::FXPlugSet(const std::string& strFN)
{
	if (m_pFXPlug) m_pFXPlug->Release();
	else m_pFXPlug = new CN3FXPlug();
	if (false == m_pFXPlug->LoadFromFile(strFN)) return nullptr;
	return m_pFXPlug;
}

CN3FXPlug*	CN3Chr::FXPlugCreate()
{
	if (m_pFXPlug) m_pFXPlug->Release();
	else
	{
		m_pFXPlug = new CN3FXPlug();
		
		if (m_szName.size()>0)
		{
			char szFN[_MAX_PATH];
			wsprintfA(szFN, "Chr\\%s.N3FXPlug", m_szName.c_str());
			m_pFXPlug->FileNameSet(szFN);
		}
		else m_pFXPlug->FileNameSet("Chr\\Default.N3FXPlug");
	}
	return m_pFXPlug;
}

void	CN3Chr::FXPlugDelete()
{
	if (m_pFXPlug) delete m_pFXPlug;
	m_pFXPlug = nullptr;
}
