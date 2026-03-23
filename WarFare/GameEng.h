#pragma once

#include "N3Eng.h"
#include <list>

typedef std::list<class CN3Light*>::iterator it_Light;
typedef std::list<class CN3Camera*> ::iterator it_Camera;

enum e_ViewPoint { VP_BACKWARD = 0, VP_FIRST_PERSON = 1, VP_FOWARD = 2, VP_THIRD_PERSON = 3, VP_UNKNOWN = 0xffffffff };

const float CAMERA_MOVE_SPEED = 5.0f;

class CGameEng : public CN3Eng  
{
protected:
    CN3Light* m_pRefLightSun;
    CN3Light* m_pRefLightSupport;
    CN3Light* m_pRefLightCam;
    std::list<CN3Camera*> m_Cameras;
    CN3Camera* m_pActiveCam;

    __Vector3 m_vEyeToReach;
    __Vector3 m_vAtToReach;

    float m_fFPDeltaCur;
    float m_fFPDeltaToReach;

    float m_fRotPitchBackward;
    float m_fRotPitchFirstPerson;
    float m_fRotPitchFoward;
    float m_fRotPitchThirdFirson;
    
    float m_fOffsetVPGod;
    float m_fRotYawVPGod;

    float m_fZoomBackwardOrFoward;
    float m_fLightningTimeRemain;

    e_ViewPoint m_eViewPoint;

public:
    void SetDefaultLight(CN3Light* pSun, CN3Light* pSupport, CN3Light* pCam);
    void RestoreLighting();
    void BackupReleaseLighting();
    void Lightning();
    float FarPlaneDeltaCur() { return m_fFPDeltaCur; }
    float FarPlaneDeltaToReach() { return m_fFPDeltaToReach; }
    void FarPlaneDeltaSet(float fFPDelta, bool bUpdateImmediately);

    void CameraAdd(CN3Camera *pCamera) { m_Cameras.push_back(pCamera); }
    int CameraCount() { return m_Cameras.size(); }
    CN3Camera* Camera(size_t index);
    void CameraSetActiveByIndex(size_t index) { CN3Camera* pCam = this->Camera(index); if(pCam) m_pActiveCam = pCam; }
    CN3Camera* CameraGetActive() { return m_pActiveCam; }

    void ViewPointChange(e_ViewPoint eVP = VP_UNKNOWN);
    e_ViewPoint ViewPoint() { return m_eViewPoint; }
    void CameraPitchAdd(float fRotXPerSec);
    void CameraYawAdd(float fRotYPerSec);
    void CameraZoom(float fDelta);
    float CameraYaw() { return m_fRotYawVPGod; }
    void SetActiveCamera(CN3Camera* pCamera) { m_pActiveCam = pCamera; }
    void Tick(const D3DCOLOR* crDiffuses, const D3DCOLOR* crAmbients, const D3DCOLOR crFog, const __Vector3& vPosPlayer, const __Quaternion& qtPlayer, float fHeightPlayer, float fSunRadianZ);
    void ApplyCameraAndLight();

    CGameEng();
    virtual ~CGameEng();
};

inline CN3Camera* CGameEng::Camera(size_t index)
{
    if (index >= m_Cameras.size()) return nullptr;
    auto it = m_Cameras.begin();
    std::advance(it, index);
    return *it;
}
