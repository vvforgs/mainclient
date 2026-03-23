#include "StdAfxBase.h"
#include "N3FXPartBottomBoard.h"
#include "N3FXBundle.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3FXPartBottomBoard::CN3FXPartBottomBoard()
{
    m_iVersion = 1;
    m_fSizeX = m_fSizeZ = 1.0f;

    m_iTexIdx = 0;
    m_dwCurrColor = 0xffffffff;

    m_bTexLoop = false;

    m_pVB = nullptr;
    m_vUnit = nullptr;

    m_fScaleVelX = 0.0f;
    m_fScaleVelZ = 0.0f;
    m_fScaleAccelX = 0.0f;
    m_fScaleAccelZ = 0.0f;
    CreateVB();

    m_fGap = 0.0f;
}

CN3FXPartBottomBoard::~CN3FXPartBottomBoard()
{
    if(m_pVB)
    {
        delete[] m_pVB;
        m_pVB = nullptr;
    }

    if(m_vUnit)
    {
        delete[] m_vUnit;
        m_vUnit = nullptr;
    }
}

#ifdef _N3TOOL
bool CN3FXPartBottomBoard::ParseScript(char* szCommand, char* szBuff0, char* szBuff1, char* szBuff2, char* szBuff3)
{
    if(CN3FXPartBase::ParseScript(szCommand, szBuff0, szBuff1, szBuff2, szBuff3)) return true;

    if(lstrcmpi(szCommand, "<ground_size>")==0)
    {
        m_fCurrSizeX = m_fSizeX = (float)atof(szBuff0);
        m_fCurrSizeZ = m_fSizeZ = (float)atof(szBuff1);
        return true;
    }
    if(lstrcmpi(szCommand, "<tex_loop>")==0)
    {
        if(lstrcmpi(szBuff0,"true")==0) m_bTexLoop = true;
        else if(lstrcmpi(szBuff0,"false")==0) m_bTexLoop = false;
        return true;
    }
    if(lstrcmpi(szCommand, "<ground_scale_velocity>")==0)
    {
        m_fScaleVelX = (float)atof(szBuff0);
        m_fScaleVelZ = (float)atof(szBuff1);
        return true;
    }
    if(lstrcmpi(szCommand, "<ground_scale_acceleration>")==0)
    {
        m_fScaleAccelX = (float)atof(szBuff0);
        m_fScaleAccelZ = (float)atof(szBuff1);
        return true;
    }
    if(lstrcmpi(szCommand, "<ground_gap>")==0)
    {
        m_fGap = (float)atof(szBuff0);
        return true;
    }
    return false;
}
#endif

void CN3FXPartBottomBoard::CreateVB()
{
    if(m_vUnit)
    {
        delete[] m_vUnit;
        m_vUnit = nullptr;
    }
    m_vUnit = new __Vector3[NUM_VERTEX_BOTTOM];

    m_vUnit[0].Set(0.0f, 0.1f, 0.0f);
    m_vUnit[9].Set(-0.5f, 0.1f, -0.5f);
    m_vUnit[8].Set(0.0f, 0.1f, -0.5f);
    m_vUnit[7].Set(0.5f, 0.1f, -0.5f);
    m_vUnit[6].Set(0.5f, 0.1f, 0.0f);
    m_vUnit[5].Set(0.5f, 0.1f, 0.5f);
    m_vUnit[4].Set(0.0f, 0.1f, 0.5f);
    m_vUnit[3].Set(-0.5f, 0.1f, 0.5f);
    m_vUnit[2].Set(-0.5f, 0.1f, 0.0f);
    m_vUnit[1] = m_vUnit[9];
    
    if(m_pVB)
    {
        delete[] m_pVB;
        m_pVB = nullptr;
    }
    m_pVB = new __VertexXyzColorT1[NUM_VERTEX_BOTTOM];
    
    m_pVB[0].Set(-1.0f, 0.1f, -1.0f, m_dwCurrColor, 0.5f, 0.5f);
    m_pVB[9].Set(-1.5f, 0.1f, -1.5f, m_dwCurrColor, 0.0f, 1.0f);
    m_pVB[8].Set(-1.0f, 0.1f, -1.5f, m_dwCurrColor, 0.5f, 1.0f);
    m_pVB[7].Set(-1.5f, 0.1f, -1.5f, m_dwCurrColor, 1.0f, 1.0f);
    m_pVB[6].Set(-1.5f, 0.1f, -1.0f, m_dwCurrColor, 1.0f, 0.5f);
    m_pVB[5].Set(-1.5f, 0.1f, -1.5f, m_dwCurrColor, 1.0f, 0.0f);
    m_pVB[4].Set(-1.0f, 0.1f, -1.5f, m_dwCurrColor, 0.5f, 0.0f);
    m_pVB[3].Set(-1.5f, 0.1f, -1.5f, m_dwCurrColor, 0.0f, 0.0f);
    m_pVB[2].Set(-1.5f, 0.1f, -1.0f, m_dwCurrColor, 0.0f, 0.5f);
    m_pVB[1] = m_pVB[9];

    for(int i=0;i<NUM_VERTEX_BOTTOM;i++)
    {
        m_vUnit[i].y = GetGroundHeight(m_vUnit[i].x, m_vUnit[i].z);
        m_pVB[i].y = GetGroundHeight(m_pVB[i].x, m_pVB[i].z);
    }
}

void CN3FXPartBottomBoard::Init()
{
    CN3FXPartBase::Init();

    m_iTexIdx = 0;
    m_dwCurrColor = 0xffffffff;
    m_vCurrPos = m_vPos;
    m_vCurrVelocity = m_vVelocity;

    m_fCurrScaleVelX = m_fScaleVelX;
    m_fCurrScaleVelZ = m_fScaleVelZ;

    m_fCurrSizeX = m_fSizeX;
    m_fCurrSizeZ = m_fSizeZ;
}

bool CN3FXPartBottomBoard::Load(HANDLE hFile)
{
    if(!CN3FXPartBase::Load(hFile)) return false;

    DWORD dwRWC = 0;

    ReadFile(hFile, &m_fSizeX, sizeof(float), &dwRWC, nullptr);
    ReadFile(hFile, &m_fSizeZ, sizeof(float), &dwRWC, nullptr);

    ReadFile(hFile, &m_fScaleVelX, sizeof(float), &dwRWC, nullptr);
    ReadFile(hFile, &m_fScaleVelZ, sizeof(float), &dwRWC, nullptr);

    ReadFile(hFile, &m_bTexLoop, sizeof(bool), &dwRWC, nullptr);

    if(m_iVersion>=1)
    {
        ReadFile(hFile, &m_fGap, sizeof(float), &dwRWC, nullptr);
    }

    CreateVB();
    Init();

    return true;
}

bool CN3FXPartBottomBoard::Save(HANDLE hFile)
{
    if(!CN3FXPartBase::Save(hFile)) return false;

    DWORD dwRWC = 0;

    WriteFile(hFile, &m_fSizeX, sizeof(float), &dwRWC, nullptr);
    WriteFile(hFile, &m_fSizeZ, sizeof(float), &dwRWC, nullptr);

    WriteFile(hFile, &m_fScaleVelX, sizeof(float), &dwRWC, nullptr);
    WriteFile(hFile, &m_fScaleVelZ, sizeof(float), &dwRWC, nullptr);

    WriteFile(hFile, &m_bTexLoop, sizeof(bool), &dwRWC, nullptr);    
    
    WriteFile(hFile, &m_fGap, sizeof(float), &dwRWC, nullptr);    
    return true;
}

void CN3FXPartBottomBoard::Start()
{
    CN3FXPartBase::Start();
}

void CN3FXPartBottomBoard::Stop()
{
    CN3FXPartBase::Stop();
}

bool CN3FXPartBottomBoard::Tick()
{
    if(!CN3FXPartBase::Tick()) return false;

    if(m_bTexLoop)    m_iTexIdx = (int)(m_fCurrLife * m_fTexFPS) % m_iNumTex;
    else m_iTexIdx = (int)(m_fCurrLife * m_fTexFPS);

    if(m_fCurrLife<=m_fFadeIn)
    {
        uint32_t Alpha = (uint32_t)(255.0f * m_fCurrLife / m_fFadeIn);
        m_dwCurrColor = (Alpha<<24) + 0x00ffffff;        
    }
    else m_dwCurrColor = 0xffffffff;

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
    }

    m_vCurrVelocity += m_vAcceleration*CN3Base::s_fSecPerFrm;
    m_vCurrPos += m_vCurrVelocity*CN3Base::s_fSecPerFrm;

    __Matrix44 mtxRot;
    mtxRot.Identity();
    mtxRot.RotationY(m_fCurrLife*m_vRotVelocity.y);

    m_fCurrScaleVelX += m_fScaleAccelX*CN3Base::s_fSecPerFrm;
    m_fCurrScaleVelZ += m_fScaleAccelZ*CN3Base::s_fSecPerFrm;
    m_fCurrSizeX += m_fCurrScaleVelX*CN3Base::s_fSecPerFrm;
    m_fCurrSizeZ += m_fCurrScaleVelZ*CN3Base::s_fSecPerFrm;

    if(m_fCurrSizeX < 0.0f) m_fCurrSizeX = 0.0f;
    if(m_fCurrSizeZ < 0.0f) m_fCurrSizeZ = 0.0f;

    __Vector3 vTmp;
    if(m_pRefBundle->m_bDependScale)
    {
        for(int i=0;i<NUM_VERTEX_BOTTOM;i++)
        {
            vTmp = m_pVB[i];
            m_pVB[i].x = m_vUnit[i].x * m_fCurrSizeX * m_pRefBundle->m_fTargetScale;
            m_pVB[i].z = m_vUnit[i].z * m_fCurrSizeZ * m_pRefBundle->m_fTargetScale;
            m_pVB[i] *= mtxRot;
            m_pVB[i].x += m_pRefBundle->m_vPos.x + m_vCurrPos.x;
            m_pVB[i].z += m_pRefBundle->m_vPos.z + m_vCurrPos.z;

            if(vTmp.x != m_pVB[i].x || vTmp.z != m_pVB[i].z) m_pVB[i].y = GetGroundHeight(m_pVB[i].x, m_pVB[i].z) + m_fGap;
            else m_pVB[i].y = vTmp.y;

            m_pVB[i].color = m_dwCurrColor;
        }
    }
    else
    {
        for(int i=0;i<NUM_VERTEX_BOTTOM;i++)
        {
            vTmp = m_pVB[i];
            m_pVB[i].x = m_vUnit[i].x * m_fCurrSizeX;
            m_pVB[i].z = m_vUnit[i].z * m_fCurrSizeZ;
            m_pVB[i] *= mtxRot;
            m_pVB[i].x += m_pRefBundle->m_vPos.x + m_vCurrPos.x;
            m_pVB[i].z += m_pRefBundle->m_vPos.z + m_vCurrPos.z;
            
            if(vTmp.x != m_pVB[i].x || vTmp.z != m_pVB[i].z) m_pVB[i].y = GetGroundHeight(m_pVB[i].x, m_pVB[i].z) + m_fGap;
            else m_pVB[i].y = vTmp.y;

            m_pVB[i].color = m_dwCurrColor;
        }
    }
    return true;
}

bool CN3FXPartBottomBoard::IsDead()
{
    float TotalLife = m_fFadeIn + m_fLife + m_fFadeOut;
    if(m_fCurrLife >= TotalLife) return true;
    return false;
}

void CN3FXPartBottomBoard::Render()
{
    if(m_iTexIdx >= m_iNumTex) return;

    if(m_bAlpha)
    {
        __AlphaPrimitive* pAP = s_AlphaMgr.Add();
        if(pAP)
        {
            pAP->bUseVB                = FALSE;
            pAP->dwBlendDest        = m_dwDestBlend;
            pAP->dwBlendSrc            = m_dwSrcBlend;
            pAP->dwFVF                = FVF_XYZCOLORT1;
            pAP->dwPrimitiveSize    = sizeof(__VertexXyzColorT1);
            pAP->fCameraDistance    = (m_pVB[0] - s_CameraData.vEye).Magnitude();
            
            if(m_ppRefTex[m_iTexIdx]) pAP->pSRV = m_ppRefTex[m_iTexIdx]->GetSRV();
            else pAP->pSRV = nullptr;

            __Matrix44 mtxWorld;
            mtxWorld.Identity();
            pAP->MtxWorld = mtxWorld;
            pAP->nRenderFlags = m_dwRenderFlag;
            pAP->ePrimitiveType        = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLEFAN;
            pAP->nPrimitiveCount    = 8;
            pAP->nVertexCount        = NUM_VERTEX_BOTTOM;
            pAP->pVertices            = &(m_pVB[0]);
            pAP->pwIndices            = nullptr;
        }

        return;
    }
    else 
    {
        __Matrix44 mtxWorld;
        mtxWorld.Identity();
        s_RenderStateMgr->SetWorldMatrix(mtxWorld);

        if(m_ppRefTex[m_iTexIdx]) 
            s_RenderStateMgr->SetTexture(0, m_ppRefTex[m_iTexIdx]->GetSRV());
        else 
            s_RenderStateMgr->SetTexture(0, nullptr);

        DWORD dwCullMode = s_RenderStateMgr->GetCullMode();
        DWORD dwZWriteEnable = s_RenderStateMgr->GetDepthWriteEnable();
        DWORD dwZBufferEnable = s_RenderStateMgr->GetDepthEnable();
        DWORD dwLight = s_RenderStateMgr->GetLighting();
        DWORD dwAlpha = s_RenderStateMgr->GetAlphaBlendEnable();

        if(m_bAlpha)
        {
            s_RenderStateMgr->SetAlphaBlendEnable(TRUE);
            s_RenderStateMgr->SetBlendState(m_dwSrcBlend, m_dwDestBlend);
        }
        if(!m_dwZEnable) s_RenderStateMgr->SetDepthEnable(FALSE);
        if(!m_dwZWrite) s_RenderStateMgr->SetDepthWriteEnable(FALSE);
        if(!m_dwLight) s_RenderStateMgr->SetLighting(FALSE);
        if(m_dwDoubleSide == D3D11_CULL_NONE) s_RenderStateMgr->SetCullMode(D3D11_CULL_NONE);

        s_RenderStateMgr->DrawPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLEFAN, 8, m_pVB, sizeof(__VertexXyzColorT1));

        if(m_bAlpha) s_RenderStateMgr->SetAlphaBlendEnable(dwAlpha);
        if(!m_dwZEnable) s_RenderStateMgr->SetDepthEnable(dwZBufferEnable);
        if(!m_dwZWrite) s_RenderStateMgr->SetDepthWriteEnable(dwZWriteEnable);
        if(!m_dwLight) s_RenderStateMgr->SetLighting(dwLight);
        if(m_dwDoubleSide == D3D11_CULL_NONE) s_RenderStateMgr->SetCullMode(dwCullMode);
    }
}

void CN3FXPartBottomBoard::Duplicate(CN3FXPartBottomBoard* pSrc)
{
    CN3FXPartBase::Duplicate(pSrc);

    m_fSizeX = pSrc->m_fSizeX;
    m_fSizeZ = pSrc->m_fSizeZ;

    m_fScaleVelX = pSrc->m_fScaleVelX;
    m_fScaleVelZ = pSrc->m_fScaleVelZ;

    m_fScaleAccelX = pSrc->m_fScaleAccelX;
    m_fScaleAccelZ = pSrc->m_fScaleAccelZ;

    m_bTexLoop = pSrc->m_bTexLoop;

    m_fGap = pSrc->m_fGap;
    
    CreateVB();
    Init();
    return;
}
