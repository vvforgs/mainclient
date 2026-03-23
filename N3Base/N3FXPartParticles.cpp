#include "StdAfxBase.h"
#include "N3FXPartParticles.h"
#include "N3FXBundle.h"
#include "N3FXParticle.h"
#include "N3FXDef.h"
#include "N3FXShape.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3FXPartParticles::CN3FXPartParticles()
{
	m_iVersion = 5;

	m_iNumParticle		= 0;
	m_iNumLodParticle	= 0;
	m_pair_fParticleSize.first = 0.0f;
	m_pair_fParticleSize.second = 0.0f;
	m_pair_fParticleLife.first = 0.0f;
	m_pair_fParticleLife.second = 0.0f;
	
	m_pVBList_Alive.clear();
	m_pVBList_Dead.clear();

	m_CurrCreateDelay = 0.0f;
	m_fCreateDelay = 0.01f;
	
	m_iNumCreate = 1;

	m_MinCreateRange.Set(0,0,0);
	m_MaxCreateRange.Set(0,0,0);
	
	m_vUnit[0].Set(-0.5f, 0.5f, 0.0f, 0xffffffff, 0.0f, 0.0f);
	m_vUnit[1].Set(0.5f, 0.5f, 0.0f, 0xffffffff, 1.0f, 0.0f);
	m_vUnit[2].Set(0.5f, -0.5f, 0.0f, 0xffffffff, 1.0f, 1.0f);
	m_vUnit[3].Set(-0.5f, -0.5f, 0.0f, 0xffffffff, 0.0f, 1.0f);

	m_dwEmitType = FX_PART_PARTICLE_EMIT_TYPE_NORMAL;
	ZeroMemory(&m_uEmitCon, sizeof(m_uEmitCon));
	
	m_vPtEmitDir.Set(0.0f, 0.0f, -1.0f);
	m_fPtVelocity = m_fPtAccel = m_fPtRotVelocity = m_fPtGravity = 0.0f;

	int i;
	for(i=0;i<NUM_KEY_COLOR;i++) m_dwChangeColor[i] = 0xffffffff;
	m_bChangeColor = false;

	m_pRefShape = m_pShape = nullptr;
	m_fMeshFPS = 30.0f;

	m_vPrevShapePos.Set(0.0f, 0.0f, 0.0f);

	m_bAnimKey = false;

	m_pVB = nullptr;

	m_fTexRotateVelocity = 0.0f;
	m_fScaleVelX = m_fScaleVelY = 0.0f;

#ifdef _N3TOOL
	for(i=0;i<NUM_KEY_COLOR;i++)
	{
		m_bChangeColorKey[i] = false;
		m_bChangeAlphaKey[i] = false;
	}
#endif
}

CN3FXPartParticles::~CN3FXPartParticles()
{
	CN3FXPartBase::~CN3FXPartBase();

	std::list<CN3FXParticle*>::iterator it;

	for (auto itr = m_pVBList_Alive.begin(); itr != m_pVBList_Alive.end(); ++itr)
	{
		CN3FXParticle* pParticle = (*itr);
		if (pParticle) delete pParticle;
	}
	m_pVBList_Alive.clear();

	for (auto itr = m_pVBList_Dead.begin(); itr != m_pVBList_Dead.end(); ++itr)
	{
		CN3FXParticle* pParticle = (*itr);
		if (pParticle) delete pParticle;
	}
	m_pVBList_Dead.clear();
	
	CN3Base::s_MngFXShape.Delete(&m_pRefShape);
	if(m_pShape)
	{
		m_pShape->Release();
		delete m_pShape;
		m_pShape = nullptr;
	}

	if(m_pVB) 
	{
		delete[] m_pVB;
		m_pVB = nullptr;
	}
}


#ifdef _N3TOOL
bool CN3FXPartParticles::ParseScript(char* szCommand, char* szBuff0, char* szBuff1, char* szBuff2, char* szBuff3)
{
	if(CN3FXPartBase::ParseScript(szCommand, szBuff0, szBuff1, szBuff2, szBuff3)) return true;

	if(lstrcmpi(szCommand, "<particle_count>")==0)
	{
		m_iNumParticle = atoi(szBuff0);
		if(m_iNumParticle>0) InitVB();
		return true;
	}

	if(lstrcmpi(szCommand, "<particle_size>")==0)
	{
		m_pair_fParticleSize.first = m_pair_fParticleSize.second = atof(szBuff0);
		return true;
	}
	if(lstrcmpi(szCommand, "<particle_size_range>")==0)
	{
		m_pair_fParticleSize.first = atof(szBuff0);
		m_pair_fParticleSize.second = atof(szBuff1);
		return true;
	}

	if(lstrcmpi(szCommand, "<particle_life>")==0)
	{
		m_pair_fParticleLife.first = atof(szBuff0);
		m_pair_fParticleLife.second = atof(szBuff1);
		return true;
	}

	if(lstrcmpi(szCommand, "<start_range_min>")==0)
	{
		m_MinCreateRange.Set(atof(szBuff0), atof(szBuff1), atof(szBuff2));
		return true;
	}

	if(lstrcmpi(szCommand, "<start_range_max>")==0)
	{
		m_MaxCreateRange.Set(atof(szBuff0), atof(szBuff1), atof(szBuff2));
		return true;
	}

	if(lstrcmpi(szCommand, "<create_count>")==0)
	{
		m_iNumCreate = atoi(szBuff0);
		return true;
	}

	if(lstrcmpi(szCommand, "<create_delay>")==0)
	{
		m_CurrCreateDelay = m_fCreateDelay = atof(szBuff0);
		return true;
	}

	if(lstrcmpi(szCommand, "<emit_type>")==0)
	{
		if(lstrcmpi(szBuff0, "spread")==0)
		{
			m_dwEmitType = FX_PART_PARTICLE_EMIT_TYPE_SPREAD;
			m_uEmitCon.fEmitAngle = atof(szBuff1);
		}
		else if(lstrcmpi(szBuff0, "gather")==0)
		{
			m_dwEmitType = FX_PART_PARTICLE_EMIT_TYPE_GATHER;
			m_uEmitCon.vGatherPoint.x = atof(szBuff1);
			m_uEmitCon.vGatherPoint.y = atof(szBuff2);
			m_uEmitCon.vGatherPoint.z = atof(szBuff3);
		}
		return true;
	}

	if(lstrcmpi(szCommand, "<particle_direction>")==0)
	{
		m_vPtEmitDir.Set(atof(szBuff0), atof(szBuff1), atof(szBuff2));
		return true;
	}

	if(lstrcmpi(szCommand, "<particle_velocity>")==0)
	{
		m_fPtVelocity = atof(szBuff0);
		return true;
	}

	if(lstrcmpi(szCommand, "<particle_acceleration>")==0)
	{
		m_fPtAccel = atof(szBuff0);
		return true;
	}

	if(lstrcmpi(szCommand, "<particle_rotation_velocity>")==0)
	{
		float Degree = atof(szBuff0);			
		m_fPtRotVelocity = XMConvertToRadians(Degree);
		return true;
	}

	if(lstrcmpi(szCommand, "<particle_gravity>")==0)
	{
		m_fPtGravity = atof(szBuff0);
		return true;
	}
	
	if(lstrcmpi(szCommand, "<particle_color>")==0)
	{
		int seq = atoi(szBuff0);
		uint32_t color = atoi(szBuff1);
		if(seq>=0 && seq<NUM_KEY_COLOR) m_dwChangeColor[seq] = color;
		return true;
	}

	if(lstrcmpi(szCommand, "<change_color>")==0)
	{
		if(lstrcmpi(szBuff0, "true")==0) m_bChangeColor = true;
		if(lstrcmpi(szBuff0, "false")==0) m_bChangeColor = false;
		return true;
	}

	if(lstrcmpi(szCommand, "<color_key>")==0)
	{
		int seq = atoi(szBuff0);
		if(seq>=0 && seq<NUM_KEY_COLOR) m_bChangeColorKey[seq] = true;
		return true;
	}
	if(lstrcmpi(szCommand, "<alpha_key>")==0)
	{
		int seq = atoi(szBuff0);
		if(seq>=0 && seq<NUM_KEY_COLOR) m_bChangeAlphaKey[seq] = true;
		return true;
	}
	if(lstrcmpi(szCommand, "<shape_name>")==0 && lstrcmpi(szBuff0, "")!=0)
	{
		char szPath[MAX_PATH];				
		sprintf(szPath, szBuff0);
		m_pShape = new CN3FXShape;

		m_pRefShape = s_MngFXShape.Get(szPath);
		m_pShape->Duplicate(m_pRefShape);
		m_vCurrPos = m_pShape->CenterPos();
		return true;
	}
	if(lstrcmpi(szCommand, "<shape_fps>")==0)
	{
		m_fMeshFPS = atof(szBuff0);
		return true;
	}
	if(lstrcmpi(szCommand, "<shape_apply>")==0)
	{
		if(lstrcmpi(szBuff0, "true")==0) m_bAnimKey = true;
		if(lstrcmpi(szBuff0, "false")==0) m_bAnimKey = false;
		return true;
	}
	if(lstrcmpi(szCommand, "<texture_rotation_speed>")==0)
	{
		m_fTexRotateVelocity = atof(szBuff0);
		return true;
	}
	if(lstrcmpi(szCommand, "<particle_scale_velocity>")==0)
	{
		m_fScaleVelX = atof(szBuff0);
		m_fScaleVelY = atof(szBuff1);
		return true;
	}
	return false;
}
#endif


void CN3FXPartParticles::Init()
{
	CN3FXPartBase::Init();
	if(m_pShape)
	{
		m_vShapePos = m_vPos;
		m_vPrevShapePos = m_vCurrPos = m_vShapePos + m_pShape->CenterPos();
	}
	else m_vCurrPos = m_vPos; 

	if(m_iVersion<3 && m_pShape)
	{
		m_bAnimKey = true;
	}

	for (auto itr = m_pVBList_Alive.begin(); itr != m_pVBList_Alive.end(); ++itr)
		m_pVBList_Dead.push_back(*itr);

	m_pVBList_Alive.clear();

	m_CurrCreateDelay = m_fCreateDelay;

	int i = 0;
	for (auto itr = m_pVBList_Dead.begin(); itr != m_pVBList_Dead.end(); ++itr)
	{
		CN3FXParticle* pParticle = *itr;

		pParticle->m_iID = i++ * NUM_VERTEX_PARTICLE;
		pParticle->m_dwColor = 0xffffffff;
		pParticle->m_fCurrLife = 0.0f;
		pParticle->m_fDropVel = 0.0f;
		pParticle->m_fDropY = 0.0f;
		pParticle->m_fLife = m_pair_fParticleLife.first + ((m_pair_fParticleLife.second - m_pair_fParticleLife.first) * (float)(rand()%100) / 100.0f);
		pParticle->m_fSize = m_pair_fParticleSize.first + ((m_pair_fParticleSize.second - m_pair_fParticleSize.first) * (float)(rand()%100) / 100.0f);
		pParticle->m_iNumTex = m_iNumTex;
		pParticle->m_pRefParent = this;
		pParticle->m_iTexIdx = 0;
	}
}


bool CN3FXPartParticles::Load(HANDLE hFile)
{
	if(!CN3FXPartBase::Load(hFile)) return false;
	if(m_iVersion<3) return false;

	DWORD dwRWC = 0;
	ReadFile(hFile, &m_iNumParticle, sizeof(int), &dwRWC, nullptr);
	if(m_iNumParticle>0) InitVB();

	if(m_iVersion<4)
	{
		float ParticleSize;
		ReadFile(hFile, &ParticleSize, sizeof(float), &dwRWC, nullptr);
		m_pair_fParticleSize.first = m_pair_fParticleSize.second = ParticleSize;
	}
	else
	{
		ReadFile(hFile, &(m_pair_fParticleSize.first), sizeof(float), &dwRWC, nullptr);
		ReadFile(hFile, &(m_pair_fParticleSize.second), sizeof(float), &dwRWC, nullptr);
	}

	ReadFile(hFile, &(m_pair_fParticleLife.first), sizeof(float), &dwRWC, nullptr);
	ReadFile(hFile, &(m_pair_fParticleLife.second), sizeof(float), &dwRWC, nullptr);

	ReadFile(hFile, &m_MinCreateRange, sizeof(__Vector3), &dwRWC, nullptr);
	ReadFile(hFile, &m_MaxCreateRange, sizeof(__Vector3), &dwRWC, nullptr);

	ReadFile(hFile, &m_fCreateDelay, sizeof(float), &dwRWC, nullptr);
	ReadFile(hFile, &m_iNumCreate, sizeof(int), &dwRWC, nullptr);

	ReadFile(hFile, &m_dwEmitType, sizeof(uint32_t), &dwRWC, nullptr);

	if(	m_dwEmitType == FX_PART_PARTICLE_EMIT_TYPE_SPREAD )
	{
		ReadFile(hFile, &(m_uEmitCon.fEmitAngle), sizeof(float), &dwRWC, nullptr);
	}
	else if( m_dwEmitType == FX_PART_PARTICLE_EMIT_TYPE_GATHER )
	{
		ReadFile(hFile, &(m_uEmitCon.vGatherPoint.x), sizeof(float), &dwRWC, nullptr);
		ReadFile(hFile, &(m_uEmitCon.vGatherPoint.y), sizeof(float), &dwRWC, nullptr);
		ReadFile(hFile, &(m_uEmitCon.vGatherPoint.z), sizeof(float), &dwRWC, nullptr);
	}

	ReadFile(hFile, &m_vPtEmitDir, sizeof(__Vector3), &dwRWC, nullptr);
	ReadFile(hFile, &m_fPtVelocity, sizeof(float), &dwRWC, nullptr);
	ReadFile(hFile, &m_fPtAccel, sizeof(float), &dwRWC, nullptr);
	ReadFile(hFile, &m_fPtRotVelocity, sizeof(float), &dwRWC, nullptr);
	ReadFile(hFile, &m_fPtGravity, sizeof(float), &dwRWC, nullptr);

	ReadFile(hFile, &m_bChangeColor, sizeof(bool), &dwRWC, nullptr);
	if(m_bChangeColor)
	{
		int iNumKeyColor = 0;
		ReadFile(hFile, &iNumKeyColor, sizeof(int), &dwRWC, nullptr);
		ReadFile(hFile, &m_dwChangeColor, sizeof(uint32_t)*iNumKeyColor, &dwRWC, nullptr);
	}

	ReadFile(hFile, &m_bAnimKey, sizeof(bool), &dwRWC, nullptr);
	if(m_bAnimKey)
	{
		ReadFile(hFile, &m_fMeshFPS, sizeof(float), &dwRWC, nullptr);

		char szShapeFileName[_MAX_PATH];
		ReadFile(hFile, szShapeFileName, _MAX_PATH, &dwRWC, nullptr);

		if(m_pShape)
		{
			delete m_pShape;
			m_pShape = nullptr;
		}

		m_pShape = new CN3FXShape;

		m_pRefShape = s_MngFXShape.Get(szShapeFileName);
		m_pShape->Duplicate(m_pRefShape);
	}

	if(m_iVersion>=5)
	{
		ReadFile(hFile, &m_fTexRotateVelocity, sizeof(float), &dwRWC, nullptr);
		ReadFile(hFile, &m_fScaleVelX, sizeof(float), &dwRWC, nullptr);
		ReadFile(hFile, &m_fScaleVelY, sizeof(float), &dwRWC, nullptr);
	}

	if (m_iFileFormatVersion == N3FORMAT_VER_2062) {
		bool bIDK0;
		ReadFile(hFile, &bIDK0, sizeof(bool), &dwRWC, nullptr);

		bool bIDK1;
		ReadFile(hFile, &bIDK1, sizeof(bool), &dwRWC, nullptr);
		if (bIDK1) {
			char pIDK3[72];
			ReadFile(hFile, pIDK3, sizeof(char)*72, &dwRWC, nullptr);
		}
	}

	Init();

	return true;
}


bool CN3FXPartParticles::Save(HANDLE hFile)
{
	if(!CN3FXPartBase::Save(hFile)) return false;

	DWORD dwRWC = 0;
	WriteFile(hFile, &m_iNumParticle, sizeof(int), &dwRWC, nullptr);

	WriteFile(hFile, &(m_pair_fParticleSize.first), sizeof(float), &dwRWC, nullptr);
	WriteFile(hFile, &(m_pair_fParticleSize.second), sizeof(float), &dwRWC, nullptr);

	WriteFile(hFile, &(m_pair_fParticleLife.first), sizeof(float), &dwRWC, nullptr);
	WriteFile(hFile, &(m_pair_fParticleLife.second), sizeof(float), &dwRWC, nullptr);

	WriteFile(hFile, &m_MinCreateRange, sizeof(__Vector3), &dwRWC, nullptr);
	WriteFile(hFile, &m_MaxCreateRange, sizeof(__Vector3), &dwRWC, nullptr);

	WriteFile(hFile, &m_fCreateDelay, sizeof(float), &dwRWC, nullptr);
	WriteFile(hFile, &m_iNumCreate, sizeof(int), &dwRWC, nullptr);

	WriteFile(hFile, &m_dwEmitType, sizeof(uint32_t), &dwRWC, nullptr);

	if(	m_dwEmitType == FX_PART_PARTICLE_EMIT_TYPE_SPREAD )
	{
		WriteFile(hFile, &(m_uEmitCon.fEmitAngle), sizeof(float), &dwRWC, nullptr);
	}
	else if( m_dwEmitType == FX_PART_PARTICLE_EMIT_TYPE_GATHER )
	{
		WriteFile(hFile, &(m_uEmitCon.vGatherPoint.x), sizeof(float), &dwRWC, nullptr);
		WriteFile(hFile, &(m_uEmitCon.vGatherPoint.y), sizeof(float), &dwRWC, nullptr);
		WriteFile(hFile, &(m_uEmitCon.vGatherPoint.z), sizeof(float), &dwRWC, nullptr);
	}

	WriteFile(hFile, &m_vPtEmitDir, sizeof(__Vector3), &dwRWC, nullptr);
	WriteFile(hFile, &m_fPtVelocity, sizeof(float), &dwRWC, nullptr);
	WriteFile(hFile, &m_fPtAccel, sizeof(float), &dwRWC, nullptr);
	WriteFile(hFile, &m_fPtRotVelocity, sizeof(float), &dwRWC, nullptr);
	WriteFile(hFile, &m_fPtGravity, sizeof(float), &dwRWC, nullptr);

	WriteFile(hFile, &m_bChangeColor, sizeof(bool), &dwRWC, nullptr);
	if(m_bChangeColor)
	{
		int iNumKeyColor = NUM_KEY_COLOR;
		WriteFile(hFile, &iNumKeyColor, sizeof(int), &dwRWC, nullptr);
		WriteFile(hFile, &m_dwChangeColor, sizeof(uint32_t)*NUM_KEY_COLOR, &dwRWC, nullptr);
	}

	WriteFile(hFile, &m_bAnimKey, sizeof(bool), &dwRWC, nullptr);
	if(m_bAnimKey)
	{
		WriteFile(hFile, &m_fMeshFPS, sizeof(float), &dwRWC, nullptr);

		char szShapeFileName[_MAX_PATH];
		sprintf(szShapeFileName, m_pRefShape->FileName().c_str());
		WriteFile(hFile, szShapeFileName, _MAX_PATH, &dwRWC, nullptr);
	}

	WriteFile(hFile, &m_fTexRotateVelocity, sizeof(float), &dwRWC, nullptr);
	WriteFile(hFile, &m_fScaleVelX, sizeof(float), &dwRWC, nullptr);
	WriteFile(hFile, &m_fScaleVelY, sizeof(float), &dwRWC, nullptr);

	return true;
}


void CN3FXPartParticles::Start()
{
	CN3FXPartBase::Start();

}


void CN3FXPartParticles::Stop()
{
	CN3FXPartBase::Stop();

}


bool CN3FXPartParticles::Tick()
{
	if(!CN3FXPartBase::Tick()) return false;

#ifndef _N3TOOL
	float fDist = (s_CameraData.vEye - m_pRefBundle->m_vPos).Magnitude();

	if(fDist > 30.0f)
		m_iNumLodParticle = (int)(m_iNumParticle / 3.0f);
	else
	{
		m_iNumLodParticle = (int)(m_iNumParticle * 1 / 3.0f + (m_iNumParticle * 2 / 3.0f) * ((30.0f - fDist) / 30.0f));
	}
#else
	m_iNumLodParticle = m_iNumParticle;
#endif

	m_mtxVI = s_CameraData.mtxViewInverse;
	m_mtxVI.PosSet(0,0,0);

	m_CurrCreateDelay += CN3Base::s_fSecPerFrm;

	if(m_bAnimKey && m_pShape)
	{
		float fFrm = m_fCurrLife * m_fMeshFPS;
		int share = (int) (fFrm / m_pShape->GetWholeFrm());
		fFrm -= ((float) share * m_pShape->GetWholeFrm());
		m_pShape->SetCurrFrm(fFrm);

		m_pShape->m_mtxParent.Identity();
		Rotate();		
		Scaling();
		Move();
		m_pShape->Tick();
		
		m_vCurrPos = m_pShape->CenterPos();
		m_vEmitterDir = m_vCurrPos - m_vPrevShapePos;
		m_vEmitterDir.Normalize();
		m_vPrevShapePos = m_vCurrPos;
	}
	else
	{
		m_vCurrVelocity += m_vAcceleration * CN3Base::s_fSecPerFrm;
		m_vCurrPos += m_vCurrVelocity * CN3Base::s_fSecPerFrm;
		if(m_vCurrVelocity.Magnitude()!=0.0f)
		{
			m_vEmitterDir = m_vCurrVelocity;
			m_vEmitterDir.Normalize();
		}
		else m_vEmitterDir.Set(0,0,1);
		
	}
	
	if(m_CurrCreateDelay >= m_fCreateDelay && m_dwState==FX_PART_STATE_LIVE)
	{
		m_CurrCreateDelay = 0.0f;
		CreateParticles();		
	}

	std::list<CN3FXParticle*>::iterator it;
	it = m_pVBList_Alive.begin();
	while(it!=m_pVBList_Alive.end())
	{
		CN3FXParticle* pParticle = (*it);
		if(pParticle && pParticle->Tick()==false)
		{
			it = DestroyParticle(it);
		}
		else it++;
	}
	return true;
}


void CN3FXPartParticles::Rotate()
{
	m_pShape->m_mtxParent.Rotation(m_fCurrLife*m_vRotVelocity);
}


void CN3FXPartParticles::Move()
{
	__Vector3 v;
	m_vCurrVelocity += m_vAcceleration*CN3Base::s_fSecPerFrm;
	m_vShapePos += m_vCurrVelocity*CN3Base::s_fSecPerFrm;
	m_pShape->m_mtxParent.PosSet(m_vShapePos);
}


void CN3FXPartParticles::Scaling()
{
	__Vector3 vScale;
	vScale.Set(1.0f, 1.0f, 1.0f);
	
	if(m_pRefBundle->m_bDependScale) vScale *= m_pRefBundle->m_fTargetScale;

	if(vScale.x < 0) vScale.x = 0;
	if(vScale.y < 0) vScale.y = 0;
	if(vScale.z < 0) vScale.z = 0;

	__Matrix44 mtx;
	mtx.Scale(vScale);	
	m_pShape->m_mtxParent *= mtx;
}


void CN3FXPartParticles::Render()
{
	if(m_pVBList_Alive.size()==0) return;

	if(m_bAlpha)
	{
		std::list<CN3FXParticle*>::iterator it;
		it = m_pVBList_Alive.begin();
		for(;it!=m_pVBList_Alive.end();it++)
		{
			CN3FXParticle* pParticle = (*it);
			if(pParticle->m_iTexIdx>=m_iNumTex) continue;

			__AlphaPrimitive* pAP = s_AlphaMgr.Add();
			if(pAP)
			{
				pAP->bUseVB				= FALSE;
				pAP->dwBlendDest		= m_dwDestBlend;
				pAP->dwBlendSrc			= m_dwSrcBlend;
				pAP->dwFVF				= FVF_XYZCOLORT1;
				pAP->dwPrimitiveSize	= sizeof(__VertexXyzColorT1);
				pAP->fCameraDistance	= CameraDist(pParticle->m_pVB[0], pParticle->m_pVB[1], pParticle->m_pVB[2]);

				if(m_ppRefTex[pParticle->m_iTexIdx]) pAP->pSRV = m_ppRefTex[pParticle->m_iTexIdx]->GetSRV();
				else pAP->pSRV = nullptr;

				__Matrix44 mtxWorld;
				mtxWorld.Identity();
				pAP->MtxWorld = mtxWorld;
				pAP->nRenderFlags = m_dwRenderFlag;
				pAP->ePrimitiveType		= D3D11_PRIMITIVE_TOPOLOGY_TRIANGLEFAN;
				pAP->nPrimitiveCount	= 2;
				pAP->nVertexCount		= NUM_VERTEX_PARTICLE;
				pAP->pVertices			= pParticle->m_pVB;
				pAP->pwIndices			= nullptr;
			}
		}		

		return;
	}
		
	s_pd3dDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

	if(m_bAlpha)
		s_RenderStateMgr.SetBlendState("AlphaBlend");
	else
		s_RenderStateMgr.SetBlendState("Default");

	if(m_dwZWrite)
		s_RenderStateMgr.SetDepthStencilState("Default");
	else
		s_RenderStateMgr.SetDepthStencilState("NoDepthWrite");

	if(m_dwDoubleSide)
		s_RenderStateMgr.SetRasterizerState("NoCull");
	else
		s_RenderStateMgr.SetRasterizerState("Default");

	std::list<CN3FXParticle*>::iterator it;
	it = m_pVBList_Alive.begin();
	for(;it!=m_pVBList_Alive.end();it++)
	{
		CN3FXParticle* pParticle = (*it);
		if(pParticle->m_iTexIdx<m_iNumTex) 
		{
			ID3D11ShaderResourceView* pSRV = m_ppRefTex[pParticle->m_iTexIdx]->GetSRV();
			s_pd3dDeviceContext->PSSetShaderResources(0, 1, &pSRV);
		}
		else continue;

		s_pd3dDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
	}

	s_RenderStateMgr.SetBlendState("Default");
	s_RenderStateMgr.SetDepthStencilState("Default");
	s_RenderStateMgr.SetRasterizerState("Default");
}

float CN3FXPartParticles::CameraDist(__Vector3 v1, __Vector3 v2, __Vector3 v3)
{
	__Vector3 vA = v1 - v3;
	__Vector3 vB = v2 - v3;
	__Vector3 vN;
	vN.Cross(vA, vB);
	vN.Normalize();

	float D = -(vN.x*v1.x + vN.y*v1.y + vN.z*v1.z);

	return (vN.x*s_CameraData.vEye.x + vN.y*s_CameraData.vEye.y + vN.z*s_CameraData.vEye.z + D);
}

void CN3FXPartParticles::InitVB()
{
	for (auto itr = m_pVBList_Alive.begin(); itr != m_pVBList_Alive.end(); ++itr)
		delete *itr;
	m_pVBList_Alive.clear();

	for (auto itr = m_pVBList_Dead.begin(); itr != m_pVBList_Dead.end(); ++itr)
		delete *itr;
	m_pVBList_Dead.clear();

	for(int i=0;i<m_iNumParticle;i++)
	{
		CN3FXParticle* pParticle = new CN3FXParticle;
		pParticle->m_iID = i * NUM_VERTEX_PARTICLE;
		m_pVBList_Dead.push_back(pParticle);
	}

	if(m_pVB) delete[] m_pVB;
	m_pVB = new __VertexXyzColorT1[m_iNumParticle*NUM_VERTEX_PARTICLE];
}


std::list<CN3FXParticle*>::iterator CN3FXPartParticles::DestroyParticle(std::list<CN3FXParticle*>::iterator it)
{
	CN3FXParticle* pParticle = (*it);

	it = m_pVBList_Alive.erase(it);
	m_pVBList_Dead.push_back(pParticle);

	pParticle->m_dwColor = 0xffffffff;
	pParticle->m_fCurrLife = 0.0f;
	pParticle->m_fDropVel = 0.0f;
	pParticle->m_fDropY = 0.0f;
	pParticle->m_fLife = m_pair_fParticleLife.first + ((m_pair_fParticleLife.second - m_pair_fParticleLife.first) * (float)(rand()%100) / 100.0f);
	pParticle->m_fSize = m_pair_fParticleSize.first + ((m_pair_fParticleSize.second - m_pair_fParticleSize.first) * (float)(rand()%100) / 100.0f);
	pParticle->m_iNumTex = m_iNumTex;
	pParticle->m_iTexIdx = 0;
	pParticle->m_vLcPos.Set(0.0f, 0.0f, 0.0f);
	return it;
}


void CN3FXPartParticles::CreateParticles_Spread()
{
	std::list<CN3FXParticle*>::iterator it;

	for(int i=0; i<m_iNumCreate; i++)
	{
		it = m_pVBList_Dead.begin();
		if(it==m_pVBList_Dead.end()) break;

		CN3FXParticle* pParticle = (*it);

		__Vector3 vDir;
		__Matrix44 RotMtx;

		float fUnitAngleXZ;
		if(m_uEmitCon.fEmitAngle!=0) fUnitAngleXZ = (float)(rand()%(int)m_uEmitCon.fEmitAngle) - (m_uEmitCon.fEmitAngle/2.0f);
		else fUnitAngleXZ = 0.0f;

		float fUnitAxisZ = (float)(rand()%360);

		vDir.Set(sin(XMConvertToRadians(fUnitAngleXZ)), 0, cos(XMConvertToRadians(fUnitAngleXZ)));
		
		RotMtx.RotationZ(fUnitAxisZ);
		vDir *= RotMtx;
		vDir.Normalize();

		__Vector3 vDirPart, vDirEmit;
		__Vector3 v(0.0f, 0.0f, 1.0f);
		vDirPart = m_vEmitterDir;
		vDirEmit = m_vPtEmitDir;

		__Quaternion Qt;

		if(m_pRefBundle)
		{			
			if(RotateQuaternion(v, m_pRefBundle->m_vDir, &Qt))
			{
				RotMtx = Qt;
				vDirPart *= RotMtx;
			}
			else if(Qt.w!=1.0f)
			{
				vDirPart *= -1.0f;
			}
		}

		if(vDirPart.Magnitude()!=0)
		{
			if(RotateQuaternion(v, vDirPart, &Qt))
			{
				RotMtx = Qt;
				vDirEmit *=  RotMtx;
			}
			else if(Qt.w!=1.0f)
			{
				vDirEmit *= -1.0f;
			}
		}

		if(RotateQuaternion(v, vDirEmit, &Qt))
		{
			RotMtx = Qt;
			vDir *= RotMtx;
		}
		else if(Qt.w!=1.0f)
		{
			vDir *= -1.0f;
		}

		pParticle->m_vAxis = vDirEmit;		
		pParticle->m_vVelocity = vDir * m_fPtVelocity;

		if(m_pRefBundle && m_pRefBundle->m_bDependScale)
		{
			pParticle->m_fSize *= m_pRefBundle->m_fTargetScale;
					
			pParticle->m_vVelocity *= m_pRefBundle->m_fTargetScale;

			__Vector3 MaxCreate, MinCreate;
			if(m_bAnimKey && m_pShape)
			{
				__Vector3 Scale = m_pShape->Scale();
				MaxCreate.x = m_MaxCreateRange.x * Scale.x;
				MaxCreate.y = m_MaxCreateRange.y * Scale.y;
				MaxCreate.z = m_MaxCreateRange.z * Scale.z;

				MinCreate.x = m_MinCreateRange.x * Scale.x;
				MinCreate.y = m_MinCreateRange.y * Scale.y;
				MinCreate.z = m_MinCreateRange.z * Scale.z;
			}
			else
			{
				MaxCreate = m_MaxCreateRange * m_pRefBundle->m_fTargetScale;
				MinCreate = m_MinCreateRange * m_pRefBundle->m_fTargetScale;
			}
			
			__Vector3 vCreatePos;
			vCreatePos.Set( MinCreate.x + ((MaxCreate.x - MinCreate.x) * ((float)(rand()%100) / 100.0f)),
							MinCreate.y + ((MaxCreate.y - MinCreate.y) * ((float)(rand()%100) / 100.0f)),
							MinCreate.z + ((MaxCreate.z - MinCreate.z) * ((float)(rand()%100) / 100.0f)));

			if(RotateQuaternion(__Vector3(0.0f, 0.0f, 1.0f), pParticle->m_vAxis, &Qt))
			{
				RotMtx = Qt;
				vCreatePos *= RotMtx;
			}
			else if(Qt.w!=1.0f)
			{
				vCreatePos *= -1.0f;
			}

			pParticle->m_vCreatePoint = m_pRefBundle->m_vPos + m_vCurrPos;
			pParticle->m_vLcPos = vCreatePos;			
		}
		else
		{
			__Vector3 MaxCreate, MinCreate;
			MaxCreate = m_MaxCreateRange;
			MinCreate = m_MinCreateRange;
			if(m_bAnimKey && m_pShape)
			{
				__Vector3 Scale = m_pShape->Scale();
				MaxCreate.x *= Scale.x;
				MaxCreate.y *= Scale.y;
				MaxCreate.z *= Scale.z;

				MinCreate.x *= Scale.x;
				MinCreate.y *= Scale.y;
				MinCreate.z *= Scale.z;
			}

			__Vector3 vCreatePos;
			vCreatePos.Set( MinCreate.x + ((MaxCreate.x - MinCreate.x) * ((float)(rand()%100) / 100.0f)),
							MinCreate.y + ((MaxCreate.y - MinCreate.y) * ((float)(rand()%100) / 100.0f)),
							MinCreate.z + ((MaxCreate.z - MinCreate.z) * ((float)(rand()%100) / 100.0f)));

			if(RotateQuaternion(__Vector3(0.0f, 0.0f, 1.0f), pParticle->m_vAxis, &Qt))
			{
				RotMtx = Qt;
				vCreatePos *= RotMtx;
			}
			else if(Qt.w!=1.0f)
			{
				vCreatePos *= -1.0f;
			}

			pParticle->m_vCreatePoint = m_pRefBundle->m_vPos + m_vCurrPos;
			pParticle->m_vLcPos = vCreatePos;
		}

		m_pVBList_Alive.push_back((*it));
		m_pVBList_Dead.erase(it);					
	}
}


void CN3FXPartParticles::CreateParticles_Gather()
{
	std::list<CN3FXParticle*>::iterator it;

	for(int i=0; i<m_iNumCreate; i++)
	{
		it = m_pVBList_Dead.begin();
		if(it==m_pVBList_Dead.end()) break;

		CN3FXParticle* pParticle = (*it);

		__Vector3 vDir;
		__Matrix44 RotMtx;
		
		vDir.Set(m_uEmitCon.vGatherPoint.x, m_uEmitCon.vGatherPoint.y, m_uEmitCon.vGatherPoint.z); 
		
		__Vector3 vDirPart, vDirEmit;
		__Vector3 v(0.0f, 0.0f, 1.0f);
		vDirPart = m_vEmitterDir;
		vDirEmit = m_vPtEmitDir;

		__Quaternion Qt;

		if(m_pRefBundle)
		{			
			if(RotateQuaternion(v, m_pRefBundle->m_vDir, &Qt))
			{
				RotMtx = Qt;
				vDirPart *= RotMtx;
			}
			else if(Qt.w!=1.0f)
			{
				vDirPart *= -1.0f;
			}
		}

		if(vDirPart.Magnitude()!=0)
		{
			if(RotateQuaternion(v, vDirPart, &Qt))
			{
				RotMtx = Qt;
				vDirEmit *=  RotMtx;
			}
			else if(Qt.w!=1.0f)
			{
				vDirEmit *= -1.0f;
			}
		}
		if(RotateQuaternion(v, vDirEmit, &Qt))
		{
			RotMtx = Qt;
			vDir *= RotMtx;
		}
		else if(Qt.w!=1.0f)
		{
			vDir *= -1.0f;
		}

		pParticle->m_vAxis = vDirEmit;		
		
		if(m_pRefBundle && m_pRefBundle->m_bDependScale)
		{
			pParticle->m_fSize *= m_pRefBundle->m_fTargetScale;
					
			pParticle->m_vVelocity *= m_pRefBundle->m_fTargetScale;

			__Vector3 MaxCreate, MinCreate;
			if(m_bAnimKey && m_pShape)
			{
				__Vector3 Scale = m_pShape->Scale();
				MaxCreate.x = m_MaxCreateRange.x * Scale.x;
				MaxCreate.y = m_MaxCreateRange.y * Scale.y;
				MaxCreate.z = m_MaxCreateRange.z * Scale.z;

				MinCreate.x = m_MinCreateRange.x * Scale.x;
				MinCreate.y = m_MinCreateRange.y * Scale.y;
				MinCreate.z = m_MinCreateRange.z * Scale.z;
			}
			else
			{
				MaxCreate = m_MaxCreateRange * m_pRefBundle->m_fTargetScale;
				MinCreate = m_MinCreateRange * m_pRefBundle->m_fTargetScale;
			}

			__Vector3 vCreatePos;
			vCreatePos.Set( MinCreate.x + ((MaxCreate.x - MinCreate.x) * ((float)(rand()%100) / 100.0f)),
							MinCreate.y + ((MaxCreate.y - MinCreate.y) * ((float)(rand()%100) / 100.0f)),
							MinCreate.z + ((MaxCreate.z - MinCreate.z) * ((float)(rand()%100) / 100.0f)));

			if(RotateQuaternion(__Vector3(0.0f, 0.0f, 1.0f), pParticle->m_vAxis, &Qt))
			{
				RotMtx = Qt;
				vCreatePos *= RotMtx;
			}
			else if(Qt.w!=1.0f)
			{
				vCreatePos *= -1.0f;
			}

			pParticle->m_vCreatePoint = m_pRefBundle->m_vPos + m_vCurrPos;
			pParticle->m_vLcPos = vCreatePos;
			vDir -= vCreatePos;
			vDir.Normalize();
			pParticle->m_vVelocity = vDir * m_fPtVelocity;
		}
		else
		{
			__Vector3 MaxCreate, MinCreate;
			MaxCreate = m_MaxCreateRange;
			MinCreate = m_MinCreateRange;
			if(m_bAnimKey && m_pShape)
			{
				__Vector3 Scale = m_pShape->Scale();
				MaxCreate.x *= Scale.x;
				MaxCreate.y *= Scale.y;
				MaxCreate.z *= Scale.z;

				MinCreate.x *= Scale.x;
				MinCreate.y *= Scale.y;
				MinCreate.z *= Scale.z;
			}

			__Vector3 vCreatePos;
			vCreatePos.Set( MinCreate.x + ((MaxCreate.x - MinCreate.x) * ((float)(rand()%100) / 100.0f)),
							MinCreate.y + ((MaxCreate.y - MinCreate.y) * ((float)(rand()%100) / 100.0f)),
							MinCreate.z + ((MaxCreate.z - MinCreate.z) * ((float)(rand()%100) / 100.0f)));

			if(RotateQuaternion(__Vector3(0.0f, 0.0f, 1.0f), pParticle->m_vAxis, &Qt))
			{
				RotMtx = Qt;
				vCreatePos *= RotMtx;
			}
			else if(Qt.w!=1.0f)
			{
				vCreatePos *= -1.0f;
			}

			pParticle->m_vCreatePoint = m_pRefBundle->m_vPos + m_vCurrPos;
			pParticle->m_vLcPos = vCreatePos;
			vDir -= vCreatePos;
			vDir.Normalize();
			pParticle->m_vVelocity = vDir * m_fPtVelocity;
		}

		m_pVBList_Alive.push_back((*it));
		m_pVBList_Dead.erase(it);					
	}
}


void CN3FXPartParticles::CreateParticles()
{
	int iNumLiveParticle = m_pVBList_Alive.size();
	if( iNumLiveParticle > m_iNumLodParticle )
		return;
	if(m_dwEmitType==FX_PART_PARTICLE_EMIT_TYPE_SPREAD) CreateParticles_Spread();
	else if(m_dwEmitType==FX_PART_PARTICLE_EMIT_TYPE_GATHER) CreateParticles_Gather();
}


bool CN3FXPartParticles::IsDead()
{
	if(m_pVBList_Alive.size()==0) return true;

	return false;
}

void CN3FXPartParticles::Duplicate(CN3FXPartParticles* pSrc)
{
	if(!pSrc) return;

	CN3FXPartBase::Duplicate(pSrc);

	m_iNumParticle = pSrc->m_iNumParticle;
	if(m_iNumParticle>0) InitVB();

	m_pair_fParticleSize.first = pSrc->m_pair_fParticleSize.first;
	m_pair_fParticleSize.second = pSrc->m_pair_fParticleSize.second;

	m_pair_fParticleLife.first = pSrc->m_pair_fParticleLife.first;
	m_pair_fParticleLife.second = pSrc->m_pair_fParticleLife.second;

	m_MinCreateRange = pSrc->m_MinCreateRange;
	m_MaxCreateRange = pSrc->m_MaxCreateRange;

	m_fCreateDelay = pSrc->m_fCreateDelay;
	m_iNumCreate = pSrc->m_iNumCreate;

	m_dwEmitType = pSrc->m_dwEmitType;
	if(	m_dwEmitType == FX_PART_PARTICLE_EMIT_TYPE_SPREAD )
	{
		m_uEmitCon.fEmitAngle = pSrc->m_uEmitCon.fEmitAngle;
	}
	else if( m_dwEmitType == FX_PART_PARTICLE_EMIT_TYPE_GATHER )
	{
		m_uEmitCon.vGatherPoint = m_uEmitCon.vGatherPoint;
	}

	m_vPtEmitDir = pSrc->m_vPtEmitDir;
	m_fPtVelocity = pSrc->m_fPtVelocity;
	m_fPtAccel = pSrc->m_fPtAccel;
	m_fPtRotVelocity = pSrc->m_fPtRotVelocity;
	m_fPtGravity = pSrc->m_fPtGravity;

	m_bChangeColor = pSrc->m_bChangeColor;
	if(m_bChangeColor)
	{
		memcpy((char*)&(m_dwChangeColor[0]), (char*)pSrc->m_dwChangeColor, sizeof(uint32_t)*NUM_KEY_COLOR);
	}

	m_bAnimKey = pSrc->m_bAnimKey;
	if(m_bAnimKey)
	{
		m_fMeshFPS = pSrc->m_fMeshFPS;

		if(m_pShape)
		{
			delete m_pShape;
			m_pShape = nullptr;
		}

		m_pShape = new CN3FXShape;

		m_pRefShape = s_MngFXShape.Get(pSrc->m_pRefShape->FileName());
		m_pShape->Duplicate(m_pRefShape);
	}

	m_fTexRotateVelocity = pSrc->m_fTexRotateVelocity;
	m_fScaleVelX = pSrc->m_fScaleVelX;
	m_fScaleVelY = pSrc->m_fScaleVelY;

	Init();

	return;	
}


bool CN3FXPartParticles::GetColor(int key, uint32_t& color)
{
	if(key<0 || key>=NUM_KEY_COLOR) return false;
	
	color = m_dwChangeColor[key];
	return true;
}


bool CN3FXPartParticles::RotateQuaternion(__Vector3 vSrcDir, __Vector3 vDestDir, __Quaternion* pQt)
{
	vSrcDir.Normalize();
	vDestDir.Normalize();

	__Vector3 vDirAxis;
	float fDirAng; 

	vDirAxis.Cross(vSrcDir, vDestDir);

	fDirAng = acos(vSrcDir.Dot(vDestDir));

	pQt->RotationAxis(vDirAxis, fDirAng);

	if(vDirAxis.x==0.0f && vDirAxis.y==0.0f && vDirAxis.z==0.0f) return false;
	
	return true;
}


void CN3FXPartParticles::PSort()
{
	if (2 <= m_pVBList_Alive.size())
	{
		const size_t _MAXN = 15;
		std::list<CN3FXParticle*> _X, _A[_MAXN + 1];
		size_t _N = 0;
		while (!m_pVBList_Alive.empty())
		{
			_X.splice(_X.begin(), m_pVBList_Alive, m_pVBList_Alive.begin());
			size_t _I;
			for (_I = 0; _I < _N && !_A[_I].empty(); ++_I)
			{
				PMerge(_A[_I], _X);
				_A[_I].swap(_X);
			}
			if (_I == _MAXN) PMerge(_A[_I], _X);
			else
			{
				_A[_I].swap(_X);
				if (_I == _N) ++_N;
			}
		}
		while (0 < _N) PMerge(m_pVBList_Alive, _A[--_N]); 
	}
}

void CN3FXPartParticles::PMerge(std::list<CN3FXParticle*>& l1, std::list<CN3FXParticle*>& l2)
{
	if (&l1 != &l2)
	{
		std::list<CN3FXParticle*>::iterator _F1 = l1.begin(), _L1 = l1.end();
		std::list<CN3FXParticle*>::iterator _F2 = l2.begin(), _L2 = l2.end();
		while (_F1 != _L1 && _F2 != _L2)
			if (PComp(*_F2, *_F1))
			{
				std::list<CN3FXParticle*>::iterator _Mid2 = _F2;
				l1.splice(_F1, l2, _F2, ++_Mid2);
				_F2 = _Mid2;
			}
			else ++_F1;
			if (_F2 != _L2) l1.splice(_L1, l2, _F2, _L2);			
	}
}

bool CN3FXPartParticles::PComp(CN3FXParticle* pP1, CN3FXParticle* pP2)
{
	if(pP1->m_iTexIdx < pP2->m_iTexIdx) return true;
	return false;
}
