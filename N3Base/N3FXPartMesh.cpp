#include "StdAfxBase.h"
#include "N3FXBundle.h"
#include "N3FXShape.h"
#include "N3FXPartMesh.h"
#include "N3AnimKey.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3FXPartMesh::CN3FXPartMesh()
{
    m_iVersion = 5;

    m_pShape = nullptr;
    m_pRefShape = nullptr;

    m_dwCurrColor = 0xffffffff;

    m_cTextureMoveDir = 0;
    m_fv = 0.0f;
    m_fu = 0.0f;

    m_vScaleVel.Set(0,0,0);
    m_vDir.Set(0,0,1);
    m_vUnitScale.Set(1,1,1);
    m_vCurrScaleVel.Set(0,0,0);
    m_vScaleAccel.Set(0,0,0);

    m_bTexLoop = false;
    m_fMeshFPS = 30.0f;
}

CN3FXPartMesh::~CN3FXPartMesh()
{
    CN3Base::s_MngFXShape.Delete(&m_pRefShape);
    if(m_pShape)
    {
        m_pShape->Release();
        delete m_pShape;
        m_pShape = nullptr;
    }
}

#ifdef _N3TOOL
bool CN3FXPartMesh::ParseScript(char* szCommand, char* szBuff0, char* szBuff1, char* szBuff2, char* szBuff3)
{
    if(CN3FXPartBase::ParseScript(szCommand, szBuff0, szBuff1, szBuff2, szBuff3)) return true;

    if(lstrcmpi(szCommand, "<shape_name>")==0)
    {
        char szPath[MAX_PATH];                
        sprintf(szPath, szBuff0);
        m_pShape = new CN3FXShape;

        m_pRefShape = s_MngFXShape.Get(szPath);
        m_pShape->Duplicate(m_pRefShape);

        __Vector3 vScale;
        if(m_pShape->m_KeyScale.DataGet(0, vScale)) m_vUnitScale = vScale;
        else m_vUnitScale = m_pShape->Scale();

        return true;
    }
    if(lstrcmpi(szCommand, "<texture_move>")==0)
    {
        if(lstrcmpi(szBuff0,"up")==0) m_cTextureMoveDir = 1;
        else if(lstrcmpi(szBuff0,"down")==0) m_cTextureMoveDir = 2;
        else if(lstrcmpi(szBuff0,"left")==0) m_cTextureMoveDir = 3;
        else if(lstrcmpi(szBuff0,"right")==0) m_cTextureMoveDir = 4;

        float uv = (float)atof(szBuff1);

        if(m_cTextureMoveDir==1)
        {
            m_fu = 0.0f;
            m_fv = uv;
        }
        else if(m_cTextureMoveDir==2)
        {
            m_fu = 0.0f;
            m_fv = -uv;
        }
        else if(m_cTextureMoveDir==3)
        {
            m_fu = uv;
            m_fv = 0.0f;
        }
        else if(m_cTextureMoveDir==4)
        {
            m_fu = -uv;
            m_fv = 0.0f;
        }
        
        return true;
    }
    if(lstrcmpi(szCommand, "<scale_velocity>")==0)
    {
        m_vScaleVel.Set((float)atof(szBuff0),(float)atof(szBuff1),(float)atof(szBuff2));
        m_vCurrScaleVel = m_vScaleVel;
        return true;
    }
    if(lstrcmpi(szCommand, "<scale_accelerate>")==0)
    {
        m_vScaleAccel.Set((float)atof(szBuff0),(float)atof(szBuff1),(float)atof(szBuff2));
        return true;
    }
    if(lstrcmpi(szCommand, "<scale>")==0)
    {
        m_vUnitScale.Set((float)atof(szBuff0),(float)atof(szBuff1),(float)atof(szBuff2));
        return true;
    }
    if(lstrcmpi(szCommand, "<tex_fps>")==0)
    {
        m_fTexFPS = (float)atof(szBuff0);
        if(!m_pShape) return false;
        for(int i=0;i<m_pShape->PartCount();i++)
        {
            m_pShape->Part(i)->m_fTexFPS = (float)atof(szBuff0);
        }
        return true;
    }
    if(lstrcmpi(szCommand, "<tex_loop>")==0)
    {
        m_bTexLoop = true;
        if(lstrcmpi(szBuff0,"false")==0) m_bTexLoop = false;

        if(!m_pShape) return false;
        for(int i=0;i<m_pShape->PartCount();i++)
        {
            m_pShape->Part(i)->m_bTexLoop = m_bTexLoop;
        }
        return true;
    }
    if(lstrcmpi(szCommand, "<mesh_fps>")==0)
    {
        m_fMeshFPS = (float)atof(szBuff0);
        return true;
    }

    if(lstrcmpi(szCommand, "<end>")==0)
    {
        Init();
        return true;
    }

    return false;
}
#endif

void CN3FXPartMesh::Init()
{
    CN3FXPartBase::Init();
    
    m_dwCurrColor = 0xffffffff;
    m_vCurrVelocity = m_vVelocity;
    m_vCurrPos = m_vPos;
    m_vCurrScaleVel = m_vScaleVel;
    
    m_vDir.Set(0,0,1);

    if(m_pRefBundle)
    {
        if(m_pShape) m_pShape->PosSet(m_vPos+m_pRefBundle->m_vPos);        
    }
    else if(m_pShape) m_pShape->PosSet(m_vPos);

    if(m_pShape) m_pShape->SetPartsMtl(m_bAlpha, m_dwSrcBlend, m_dwDestBlend, m_dwZEnable, m_dwZWrite, m_dwLight, m_dwDoubleSide);
}

bool CN3FXPartMesh::Load(HANDLE hFile)
{
    if(!CN3FXPartBase::Load(hFile)) return false;

    DWORD dwRWC = 0;

    char szShapeFileName[_MAX_PATH];
    ReadFile(hFile, szShapeFileName, _MAX_PATH, &dwRWC, nullptr);

    if(m_pShape) delete m_pShape;
    m_pShape = new CN3FXShape;

    m_pRefShape = s_MngFXShape.Get(szShapeFileName);
    m_pShape->Duplicate(m_pRefShape);
    m_pShape->SetPartsMtl(m_bAlpha, m_dwSrcBlend, m_dwDestBlend, m_dwZEnable, m_dwZWrite, m_dwLight, m_dwDoubleSide);
    
    __Vector3 vScale;
    if(m_pShape->m_KeyScale.DataGet(0, vScale)) m_vUnitScale = vScale;
    else m_vUnitScale = m_pShape->Scale();

    ReadFile(hFile, &m_cTextureMoveDir, sizeof(char), &dwRWC, nullptr);
    ReadFile(hFile, &m_fu, sizeof(float), &dwRWC, nullptr);
    ReadFile(hFile, &m_fv, sizeof(float), &dwRWC, nullptr);
    ReadFile(hFile, &m_vScaleVel, sizeof(__Vector3), &dwRWC, nullptr);
    m_vCurrScaleVel = m_vScaleVel;

    if(m_iVersion>=2) ReadFile(hFile, &m_bTexLoop, sizeof(bool), &dwRWC, nullptr);
    if(m_iVersion>=3) ReadFile(hFile, &m_vScaleAccel, sizeof(__Vector3), &dwRWC, nullptr);
    if(m_iVersion>=4) ReadFile(hFile, &m_fMeshFPS, sizeof(float), &dwRWC, nullptr);
    if(m_iVersion>=5) ReadFile(hFile, &m_vUnitScale, sizeof(__Vector3), &dwRWC, nullptr);
        
    if(m_pShape)
    {
        for(size_t i=0;i<m_pShape->PartCount();i++)
        {
            m_pShape->Part(i)->m_fTexFPS = m_fTexFPS;
            m_pShape->Part(i)->m_bTexLoop = m_bTexLoop;
        }
    }
    
    Init();
    
    return true;
}

bool CN3FXPartMesh::Save(HANDLE hFile)
{
    if(!CN3FXPartBase::Save(hFile)) return false;

    DWORD dwRWC = 0;

    char szShapeFileName[_MAX_PATH];
    sprintf(szShapeFileName, m_pShape->FileName().c_str());

    WriteFile(hFile, szShapeFileName, _MAX_PATH, &dwRWC, nullptr);

    WriteFile(hFile, &m_cTextureMoveDir, sizeof(char), &dwRWC, nullptr);
    WriteFile(hFile, &m_fu, sizeof(float), &dwRWC, nullptr);
    WriteFile(hFile, &m_fv, sizeof(float), &dwRWC, nullptr);

    WriteFile(hFile, &m_vScaleVel, sizeof(__Vector3), &dwRWC, nullptr);

    if(m_iVersion>=2) WriteFile(hFile, &m_bTexLoop, sizeof(bool), &dwRWC, nullptr);
    if(m_iVersion>=3) WriteFile(hFile, &m_vScaleAccel, sizeof(__Vector3), &dwRWC, nullptr);
    if(m_iVersion>=4) WriteFile(hFile, &m_fMeshFPS, sizeof(float), &dwRWC, nullptr);
    if(m_iVersion>=5) WriteFile(hFile, &m_vUnitScale, sizeof(__Vector3), &dwRWC, nullptr);
    
    return true;
}

void CN3FXPartMesh::Start()
{
    m_dwCurrColor = 0xffffffff;
    if(!m_pShape) return;

    int PartCount = m_pShape->PartCount();
    for(int i=0;i<PartCount;i++)
    {
        CN3FXSPart* pPart = m_pShape->Part(i);

        pPart->m_Mtl.dwSrcBlend = m_dwSrcBlend;
        pPart->m_Mtl.dwDestBlend = m_dwDestBlend;

        if((pPart->m_Mtl.nRenderFlags & RF_ALPHABLENDING) && !m_bAlpha)
        {
            pPart->m_Mtl.nRenderFlags -= RF_ALPHABLENDING;
        }
        else if(!(pPart->m_Mtl.nRenderFlags & RF_ALPHABLENDING) && m_bAlpha)
        {
            pPart->m_Mtl.nRenderFlags += RF_ALPHABLENDING;
        }

        __VertexXyzColorT1* pVertices;
        pVertices = pPart->GetColorVertices();
        if(pVertices)
        {
            for(int j=0;j<pPart->Mesh()->GetMaxNumVertices();j++)
            {
                pVertices[j].color = m_dwCurrColor;
            }
        }
    }

    CN3FXPartBase::Start();    
}

void CN3FXPartMesh::Stop()
{
    CN3FXPartBase::Stop();    
}

bool CN3FXPartMesh::Tick()
{
    if(!CN3FXPartBase::Tick()) return false;

    if(!m_pShape) return false;

    if(m_fCurrLife<=m_fFadeIn)
    {
        uint32_t Alpha = (uint32_t)(255.0f * m_fCurrLife / m_fFadeIn);
        m_dwCurrColor = (Alpha<<24) + 0x00ffffff;
        
        int PartCount = m_pShape->PartCount();
        for(int i=0;i<PartCount;i++)
        {
            CN3FXSPart* pPart = m_pShape->Part(i);
            if(pPart) pPart->SetColor(m_dwCurrColor);
        }
    }
    else if(m_dwCurrColor!=0xffffffff && m_fCurrLife < (m_fFadeIn+m_fLife))
    {
        m_dwCurrColor = 0xffffffff;

        int PartCount = m_pShape->PartCount();
        for(int i=0;i<PartCount;i++)
        {
            CN3FXSPart* pPart = m_pShape->Part(i);
            if(pPart) pPart->SetColor(m_dwCurrColor);
        }
    }

    if(m_dwState==FX_PART_STATE_DYING)
    {
        float TotalLife = m_fFadeIn + m_fLife + m_fFadeOut;
        if(m_fCurrLife >= TotalLife)
        {
            m_dwCurrColor = 0x00ffffff;
        }
        else
        {
            uint32_t Alpha = (uint32_t)(255.0f * (TotalLife - m_fCurrLife) / m_fFadeOut);
            m_dwCurrColor = (Alpha<<24) + 0x00ffffff;
        }

        int PartCount = m_pShape->PartCount();
        for(int i=0;i<PartCount;i++)
        {
            CN3FXSPart* pPart = m_pShape->Part(i);
            if(pPart) pPart->SetColor(m_dwCurrColor);
        }
    }

    float fFrm = m_fCurrLife * m_fMeshFPS;
    if(fFrm>m_pShape->GetWholeFrm()-1.0f)
        fFrm = m_pShape->GetWholeFrm()-1.0f;

    m_pShape->SetCurrFrm(fFrm);

    if(m_cTextureMoveDir>0) MoveTexUV();

    Rotate();
    Scaling();
    Move();    

    m_pShape->Tick();

    return true;
}

void CN3FXPartMesh::Rotate()
{
    __Matrix44 mtx;
    mtx.Identity();

    m_pShape->m_mtxParent.Rotation(m_fCurrLife*m_vRotVelocity);
        
    __Quaternion qtBundle;
    __Vector3 vDirAxis;
    float fDirAng;
    
    vDirAxis.Cross(m_vDir, m_pRefBundle->m_vDir);
    int tmp;
    tmp = (int)(vDirAxis.x*10000.0f);
    vDirAxis.x = (float)(tmp)/10000.0f;
    tmp = (int)(vDirAxis.y*10000.0f);
    vDirAxis.y = (float)(tmp)/10000.0f;
    tmp = (int)(vDirAxis.z*10000.0f);
    vDirAxis.z = (float)(tmp)/10000.0f;

    if(vDirAxis.x==0.0f && vDirAxis.y==0.0f && vDirAxis.z==0.0f) vDirAxis.Set(0,1,0);
    fDirAng = acosf(m_vDir.Dot(m_pRefBundle->m_vDir));
    qtBundle.RotationAxis(vDirAxis, fDirAng);
    mtx = qtBundle;

    m_pShape->m_mtxParent *= mtx;
}

void CN3FXPartMesh::Move()
{
    m_vCurrVelocity += m_vAcceleration*CN3Base::s_fSecPerFrm;
    m_vCurrPos += m_vCurrVelocity*CN3Base::s_fSecPerFrm;

    __Quaternion qtBundle;
    __Vector3 vDirAxis;
    float fDirAng;
    
    vDirAxis.Cross(m_vDir, m_pRefBundle->m_vDir);
    int tmp;
    tmp = (int)(vDirAxis.x*10000.0f);
    vDirAxis.x = (float)(tmp)/10000.0f;
    tmp = (int)(vDirAxis.y*10000.0f);
    vDirAxis.y = (float)(tmp)/10000.0f;
    tmp = (int)(vDirAxis.z*10000.0f);
    vDirAxis.z = (float)(tmp)/10000.0f;

    if(vDirAxis.x==0.0f && vDirAxis.y==0.0f && vDirAxis.z==0.0f) vDirAxis.Set(0,1,0);

    fDirAng = acosf(m_vDir.Dot(m_pRefBundle->m_vDir));
    qtBundle.RotationAxis(vDirAxis, fDirAng);

    __Matrix44 mtx = qtBundle;
    __Vector3 vRealPos = m_vCurrPos * mtx;

    __Vector3 vPos = vRealPos + m_pRefBundle->m_vPos;

    m_pShape->m_mtxParent.PosSet(vPos);
}

void CN3FXPartMesh::Scaling()
{
    m_vCurrScaleVel += m_vScaleAccel*m_fCurrLife;
    __Vector3 vScale = m_vCurrScaleVel*m_fCurrLife;
    vScale += m_vUnitScale;

    if(m_pRefBundle->m_bDependScale) vScale *= m_pRefBundle->m_fTargetScale;

    if(vScale.x < 0.0f) vScale.x = 0.0f;
    if(vScale.y < 0.0f) vScale.y = 0.0f;
    if(vScale.z < 0.0f) vScale.z = 0.0f;

    __Matrix44 mtx;
    mtx.Identity();
    mtx.Scale(vScale);
    m_pShape->m_mtxParent *= mtx;
}

void CN3FXPartMesh::MoveTexUV()
{
    int cnt = m_pShape->PartCount();
    for(int i=0;i<cnt;i++)
    {
        CN3FXSPart* pPart = m_pShape->Part(i);
        if(!pPart) continue;

        __VertexXyzColorT1* pVertices;
        pVertices = pPart->GetColorVertices();
        if(pVertices)
        {
            for(int j=0;j<pPart->Mesh()->GetMaxNumVertices();j++)
            {
                pVertices[j].tu += m_fu*CN3Base::s_fSecPerFrm;
                pVertices[j].tv += m_fv*CN3Base::s_fSecPerFrm;
            }
        }
    }
}

int CN3FXPartMesh::NumPart()
{
    if(!m_pShape) return 0;
    
    return m_pShape->PartCount();
}

int CN3FXPartMesh::NumVertices(int Part)
{
    if(!m_pShape) return 0;
    return m_pShape->Part(Part)->Mesh()->GetMaxNumVertices();
}

bool CN3FXPartMesh::IsDead()
{
    float TotalLife = m_fFadeIn + m_fLife + m_fFadeOut;
    if(m_fCurrLife >= TotalLife) return true;
    return false;
}

void CN3FXPartMesh::Render()
{
    if(!m_pShape) return;

    DWORD dwAlpha = s_RenderStateMgr->GetAlphaBlendEnable();

    s_RenderStateMgr->SetAlphaBlendEnable(m_bAlpha);
    if(m_dwState == FX_PART_STATE_DYING || m_fCurrLife < m_fFadeIn) 
        s_RenderStateMgr->SetAlphaBlendEnable(TRUE);

    s_RenderStateMgr->SetBlendState(m_dwSrcBlend, m_dwDestBlend);

    m_pShape->Render();

    s_RenderStateMgr->SetAlphaBlendEnable(dwAlpha);
}

void CN3FXPartMesh::Duplicate(CN3FXPartMesh* pSrc)
{
    if(!pSrc) return;

    CN3FXPartBase::Duplicate(pSrc);
    if(m_pShape) 
    {
        delete m_pShape;
        m_pShape = nullptr;
    }

    m_pShape = new CN3FXShape;

    m_pRefShape = s_MngFXShape.Get(pSrc->m_pRefShape->FileName());
    m_pShape->Duplicate(m_pRefShape);
    m_pShape->SetPartsMtl(m_bAlpha, m_dwSrcBlend, m_dwDestBlend, m_dwZEnable, m_dwZWrite, m_dwLight, m_dwDoubleSide);
    
    m_cTextureMoveDir = pSrc->m_cTextureMoveDir;
    m_fu = pSrc->m_fu;
    m_fv = pSrc->m_fv;
    m_vScaleVel = pSrc->m_vScaleVel;
    m_vScaleAccel = pSrc->m_vScaleAccel;
    m_fMeshFPS = pSrc->m_fMeshFPS;
    m_bTexLoop = pSrc->m_bTexLoop;
    m_vUnitScale = pSrc->m_vUnitScale;
        
    if(m_pShape)
    {
        for(size_t i=0;i<m_pShape->PartCount();i++)
        {
            m_pShape->Part(i)->m_fTexFPS = m_fTexFPS;
            m_pShape->Part(i)->m_bTexLoop = m_bTexLoop;
        }
    }

    Init();
    return;
}
