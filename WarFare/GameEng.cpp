#include "stdafx.h"
#include "GameEng.h"
#include "GameBase.h"
#include "N3WorldManager.h"

#include "N3Camera.h"
#include "N3Light.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

const float LIGHTNING_DURATION = 2.0f;

CGameEng::CGameEng()
{
    m_pActiveCam = nullptr;

    char szBuf[_MAX_PATH];
    char szDrive[_MAX_DRIVE], szDir[_MAX_DIR];
    ::GetModuleFileName(nullptr, szBuf, _MAX_PATH);
    _splitpath(szBuf, szDrive, szDir, nullptr, nullptr);
    _makepath(szBuf, szDrive, szDir, nullptr, nullptr);

    CN3Camera* pCamera = new CN3Camera();
    pCamera->m_bFogUse = TRUE;
    pCamera->m_Data.fFOV = XMConvertToRadians(70.0f);
    pCamera->m_Data.fNP = 0.7f;
    pCamera->m_Data.fFP = 512.0f;
    this->CameraAdd(pCamera);
    this->SetActiveCamera(pCamera);

    m_vEyeToReach = pCamera->EyePos();
    m_vAtToReach = pCamera->AtPos();

    m_eViewPoint = VP_THIRD_PERSON;
    m_fRotPitchFirstPerson = 0.0f;
    m_fRotPitchBackward = 0.0f;
    m_fRotPitchFoward = 0.0f;
    m_fRotPitchThirdFirson = XMConvertToRadians(25.0f);
    m_fOffsetVPGod = 7.0f;
    m_fRotYawVPGod = 0.0f;
    m_fZoomBackwardOrFoward = 1.0f;

    m_fLightningTimeRemain = 0.0f;

    m_pRefLightSun = nullptr;
    m_pRefLightSupport = nullptr;
    m_pRefLightCam = nullptr;

    m_fFPDeltaCur = 1.0f;
    m_fFPDeltaToReach = 1.0f;
}

CGameEng::~CGameEng()
{
    it_Camera itCam = m_Cameras.begin();
    int iSize = m_Cameras.size();
    for(int i = 0; i < iSize; i++, itCam++)
    {
        delete *itCam; 
    }
    m_Cameras.clear();
}

void CGameEng::SetDefaultLight(CN3Light* pSun, CN3Light* pSupport, CN3Light* pCam)
{
    m_pRefLightSun = pSun;
    m_pRefLightSupport = pSupport;
    m_pRefLightCam = pCam;
}

void CGameEng::Tick(const D3DCOLOR* crDiffuses, const D3DCOLOR* crAmbients, const D3DCOLOR crFog, const __Vector3& vPosPlayer, const __Quaternion& qtPlayer, float fHeightPlayer, float fSunRadianZ)
{
    if(nullptr == m_pActiveCam) return;

    float fRadius = fHeightPlayer * 2.0f;
    float fYaw = 0;
    __Quaternion qtRot = qtPlayer;
    __Vector3 vAxis(0,1,0);
    qtRot.AxisAngle(vAxis, fYaw);
    
    if(vAxis.y < 0)
    {
        vAxis.y *= -1.0f;
        fYaw *= -1.0f;
    }

    switch(m_eViewPoint)
    {
        case VP_BACKWARD:
        {
            XMVECTOR qRot = XMQuaternionRotationRollPitchYaw(m_fRotPitchBackward, fYaw, 0);
            XMStoreFloat4(&qtRot, qRot);
            __Matrix44 mtxRot = qtRot;

            m_vEyeToReach.Set(0, 0, -(fRadius / s_CameraData.fFOV) * m_fZoomBackwardOrFoward);
            m_vAtToReach = vPosPlayer; m_vAtToReach.y += fHeightPlayer * 0.8f;
            m_vEyeToReach = m_vAtToReach + (m_vEyeToReach * mtxRot);
        }
        break;
        case VP_FIRST_PERSON:
        {
            XMVECTOR qRot = XMQuaternionRotationRollPitchYaw(m_fRotPitchFirstPerson, fYaw, 0);
            XMStoreFloat4(&qtRot, qRot);
            __Matrix44 mtxRot = qtRot;

            m_vEyeToReach = vPosPlayer; m_vEyeToReach.y += fHeightPlayer - 0.1f;
            m_vAtToReach.Set(0,0,1);
            m_vAtToReach = m_vEyeToReach + (m_vAtToReach * mtxRot);
        }
        break;
        case VP_FOWARD:
        {
            XMVECTOR qRot = XMQuaternionRotationRollPitchYaw(-m_fRotPitchFoward, fYaw, 0);
            XMStoreFloat4(&qtRot, qRot);
            __Matrix44 mtxRot = qtRot;

            m_vEyeToReach.Set(0, 0, fRadius * m_fZoomBackwardOrFoward);
            m_vAtToReach = vPosPlayer; m_vAtToReach.y += fHeightPlayer * 0.8f;
            m_vEyeToReach = m_vAtToReach + (m_vEyeToReach * mtxRot);
        }
        break;
        case VP_THIRD_PERSON:
        {
            XMVECTOR qRot = XMQuaternionRotationRollPitchYaw(m_fRotPitchThirdFirson, m_fRotYawVPGod, 0);
            XMStoreFloat4(&qtRot, qRot);
            __Matrix44 mtxRot = qtRot;

            m_vAtToReach = vPosPlayer; m_vAtToReach.y += fHeightPlayer * 0.8f;
            m_vEyeToReach.Set(0,0,-m_fOffsetVPGod);
            m_vEyeToReach = m_vAtToReach + (m_vEyeToReach * mtxRot);
        }
        break;
    }

    if(VP_FIRST_PERSON == m_eViewPoint)
    {
        m_pActiveCam->LookAt(m_vEyeToReach, m_vAtToReach, __Vector3(0,1,0));
    }
    else
    {
        __Vector3 vEyeResult = m_vEyeToReach;
        float fNP = m_pActiveCam->m_Data.fNP;
        CGameBase::ACT_WORLD->CheckCollisionCameraWithTerrain(vEyeResult, m_vAtToReach, fNP);
        CGameBase::ACT_WORLD->CheckCollisionCameraWithShape(vEyeResult, m_vAtToReach, fNP);
        m_pActiveCam->LookAt(vEyeResult, m_vAtToReach, __Vector3(0,1,0));
    }

    if(m_fFPDeltaCur != m_fFPDeltaToReach)
    {
        float fFPChange = (m_fFPDeltaToReach - m_fFPDeltaCur) * s_fSecPerFrm / 5.0f;
        m_fFPDeltaCur += fFPChange;

        if(fFPChange < 0 && m_fFPDeltaCur < m_fFPDeltaToReach) m_fFPDeltaCur = m_fFPDeltaToReach;
        if(fFPChange > 0 && m_fFPDeltaCur > m_fFPDeltaToReach) m_fFPDeltaCur = m_fFPDeltaToReach;
    }
    float fFPToRestore = m_pActiveCam->m_Data.fFP;
    m_pActiveCam->m_Data.fFP = s_Options.iViewDist * m_fFPDeltaCur;
    
    m_pActiveCam->m_FogColor = crFog;
    m_pActiveCam->Tick();

    if(m_pRefLightSun)
    {
        __Matrix44 mtxRot; mtxRot.RotationZ(fSunRadianZ);
        __Vector3 vDir(-1,0,1);
        vDir *= mtxRot;
        vDir.Normalize();
        m_pRefLightSun->m_Data.Direction = vDir;
        
        m_pRefLightSun->m_Data.Diffuse = ::_D3DCOLOR_To_D3DCOLORVALUE(crDiffuses[0]);
        m_pRefLightSun->m_Data.Ambient = ::_D3DCOLOR_To_D3DCOLORVALUE(crAmbients[0]);

        if(m_fLightningTimeRemain > 0)
        {
            float fLightningDelta = 0;

            if(m_fLightningTimeRemain > LIGHTNING_DURATION * 0.8f)
                fLightningDelta = (m_fLightningTimeRemain - LIGHTNING_DURATION * 0.8f) / (LIGHTNING_DURATION * 0.2f);
            else
                fLightningDelta = m_fLightningTimeRemain / (LIGHTNING_DURATION * 0.8f);

            m_pRefLightSun->m_Data.Diffuse.r += (1.0f - m_pRefLightSun->m_Data.Diffuse.r) * fLightningDelta * 0.4f;
            m_pRefLightSun->m_Data.Diffuse.g += (1.0f - m_pRefLightSun->m_Data.Diffuse.g) * fLightningDelta * 0.5f;
            m_pRefLightSun->m_Data.Diffuse.b += (1.0f - m_pRefLightSun->m_Data.Diffuse.b) * fLightningDelta;

            m_fLightningTimeRemain -= CN3Base::s_fSecPerFrm;
            if(m_fLightningTimeRemain < 0) m_fLightningTimeRemain = 0;
        }
    }
    if(m_pRefLightSupport)
    {
        __Vector3 vDir(2,-3, 2);
        vDir.Normalize();
        m_pRefLightSupport->m_Data.Direction = vDir;
        
        m_pRefLightSupport->m_Data.Diffuse = ::_D3DCOLOR_To_D3DCOLORVALUE(crDiffuses[1]);
        m_pRefLightSupport->m_Data.Ambient = ::_D3DCOLOR_To_D3DCOLORVALUE(crAmbients[1]);

        if(m_fLightningTimeRemain > 0)
        {
            float fLightningDelta = 0;

            if(m_fLightningTimeRemain > LIGHTNING_DURATION * 0.8f)
                fLightningDelta = (m_fLightningTimeRemain - LIGHTNING_DURATION * 0.8f) / (LIGHTNING_DURATION * 0.2f);
            else
                fLightningDelta = m_fLightningTimeRemain / (LIGHTNING_DURATION * 0.8f);

            m_pRefLightSupport->m_Data.Diffuse.r += (1.0f - m_pRefLightSupport->m_Data.Diffuse.r) * fLightningDelta * 0.4f;
            m_pRefLightSupport->m_Data.Diffuse.g += (1.0f - m_pRefLightSupport->m_Data.Diffuse.g) * fLightningDelta * 0.5f;
            m_pRefLightSupport->m_Data.Diffuse.b += (1.0f - m_pRefLightSupport->m_Data.Diffuse.b) * fLightningDelta;

            m_fLightningTimeRemain -= CN3Base::s_fSecPerFrm;
            if(m_fLightningTimeRemain < 0) m_fLightningTimeRemain = 0;
        }
    }
    if(m_pRefLightCam)
    {
        __Vector3 vPos = s_CameraData.vEye;
        vPos.y += 16.0f;
        m_pRefLightCam->PosSet(vPos);
        
        m_pRefLightCam->m_Data.Diffuse = ::_D3DCOLOR_To_D3DCOLORVALUE(crDiffuses[2]);
        m_pRefLightCam->m_Data.Ambient = ::_D3DCOLOR_To_D3DCOLORVALUE(crAmbients[2]);

        if(m_fLightningTimeRemain > 0)
        {
            float fLightningDelta = 0;

            if(m_fLightningTimeRemain > LIGHTNING_DURATION * 0.8f)
                fLightningDelta = (m_fLightningTimeRemain - LIGHTNING_DURATION * 0.8f) / (LIGHTNING_DURATION * 0.2f);
            else
                fLightningDelta = m_fLightningTimeRemain / (LIGHTNING_DURATION * 0.8f);

            m_pRefLightCam->m_Data.Diffuse.r += (1.0f - m_pRefLightCam->m_Data.Diffuse.r) * fLightningDelta * 0.4f;
            m_pRefLightCam->m_Data.Diffuse.g += (1.0f - m_pRefLightCam->m_Data.Diffuse.g) * fLightningDelta * 0.5f;
            m_pRefLightCam->m_Data.Diffuse.b += (1.0f - m_pRefLightCam->m_Data.Diffuse.b) * fLightningDelta;

            m_fLightningTimeRemain -= CN3Base::s_fSecPerFrm;
            if(m_fLightningTimeRemain < 0) m_fLightningTimeRemain = 0;
        }
    }
}

void CGameEng::ApplyCameraAndLight()
{
    if(m_pActiveCam)
    {
        m_pActiveCam->Apply();
    }
}

void CGameEng::ViewPointChange(e_ViewPoint eVP)
{
    if(eVP < VP_BACKWARD || eVP > VP_THIRD_PERSON)
    {
        if(m_eViewPoint < VP_BACKWARD) m_eViewPoint = VP_BACKWARD;
        if(m_eViewPoint >= VP_THIRD_PERSON) m_eViewPoint = VP_THIRD_PERSON;

        int iVP = (int)(m_eViewPoint) + 1;
        if ( iVP > (VP_THIRD_PERSON) ) iVP = VP_BACKWARD;
        m_eViewPoint = (e_ViewPoint)iVP;
    }
    else
    {
        m_eViewPoint = eVP;
    }
}

void CGameEng::CameraPitchAdd(float fRotXPerSec)
{
    if(nullptr == m_pActiveCam) return;
    float fPitchMax = XMConvertToRadians(70.0f);
    float fPitchMin = -XMConvertToRadians(50.0f);
    if(VP_BACKWARD == m_eViewPoint)
    {
        m_fRotPitchBackward += fRotXPerSec * s_fSecPerFrm;
        if(m_fRotPitchBackward > fPitchMax) m_fRotPitchBackward = fPitchMax;
        else if(m_fRotPitchBackward < fPitchMin) m_fRotPitchBackward = fPitchMin;
    }
    else if(VP_FIRST_PERSON == m_eViewPoint)
    {
        m_fRotPitchFirstPerson += fRotXPerSec * s_fSecPerFrm;
        if(m_fRotPitchFirstPerson > fPitchMax) m_fRotPitchFirstPerson = fPitchMax;
        else if(m_fRotPitchFirstPerson < fPitchMin) m_fRotPitchFirstPerson = fPitchMin;
    }
    else if(VP_FOWARD == m_eViewPoint)
    {
        m_fRotPitchFoward += fRotXPerSec * s_fSecPerFrm;
        if(m_fRotPitchFoward > fPitchMax) m_fRotPitchFoward = fPitchMax;
        else if(m_fRotPitchFoward < fPitchMin) m_fRotPitchFoward = fPitchMin;
    }
    else if(VP_THIRD_PERSON == m_eViewPoint)
    {
        fPitchMin = XMConvertToRadians(10.0f);

        m_fRotPitchThirdFirson += fRotXPerSec * s_fSecPerFrm;
        if(m_fRotPitchThirdFirson > fPitchMax) m_fRotPitchThirdFirson = fPitchMax;
        else if(m_fRotPitchThirdFirson < fPitchMin) m_fRotPitchThirdFirson = fPitchMin;
    }
}

void CGameEng::CameraYawAdd(float fRotYPerSec)
{
    if(VP_THIRD_PERSON == m_eViewPoint)
    {
        m_fRotYawVPGod += fRotYPerSec * s_fSecPerFrm;
        return;
    }
}

void CGameEng::CameraZoom(float fDelta)
{
    if(nullptr == m_pActiveCam) return;
    if(VP_BACKWARD == m_eViewPoint || VP_FOWARD == m_eViewPoint)
    {
        m_fZoomBackwardOrFoward -= fDelta * s_fSecPerFrm;
        if(m_fZoomBackwardOrFoward < 0.4f) m_fZoomBackwardOrFoward = 0.4f;
        else if(m_fZoomBackwardOrFoward >= 1.6f) m_fZoomBackwardOrFoward = 1.6f;
    }
    else if(VP_THIRD_PERSON == m_eViewPoint)
    {
        m_fOffsetVPGod -= 4.0f * fDelta * s_fSecPerFrm;
        if(m_fOffsetVPGod < 2.0f) m_fOffsetVPGod = 2.0f;
        else if(m_fOffsetVPGod > 10.0f) m_fOffsetVPGod = 10.0f;
        return;
    }
}

void CGameEng::FarPlaneDeltaSet(float fFPDelta, bool bUpdateImmediately)
{
    if(fFPDelta < 0.25f) fFPDelta = 0.25f;
    if(fFPDelta > 1.0f) fFPDelta = 1.0f;

    m_fFPDeltaToReach = fFPDelta;
    if(bUpdateImmediately) m_fFPDeltaCur = fFPDelta;
}

void CGameEng::Lightning()
{
    m_fLightningTimeRemain = LIGHTNING_DURATION;
}
