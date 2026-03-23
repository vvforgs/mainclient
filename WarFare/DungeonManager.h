#pragma once

#include "N3WorldBase.h"
#include "PvsMgr.h"

class CDungeonManager : public CN3WorldBase
{
    friend class CN3WorldManager;

    CPvsMgr m_pvsmgr;

public:
    CDungeonManager();
    virtual ~CDungeonManager();

    void InitWorld(int iZoneID, const __Vector3& vPosPlayer) override;
    void Tick() override;

    CN3Terrain* GetTerrainRef() override;
    CN3SkyMng* GetSkyRef() override;

    bool CheckCollisionCameraWithTerrain(__Vector3& vEyeResult, const __Vector3& vAt, float fNP) override;
    float GetHeightWithTerrain(float x, float z, bool bWarp = false) override;
    BOOL PickWideWithTerrain(int x, int y, __Vector3& vPick) override;
    bool CheckCollisionWithTerrain(__Vector3& vPos, __Vector3& vDir, float fVelocity, __Vector3* vCol) override;
    void GetNormalWithTerrain(float x, float z, __Vector3& vNormal) override;
    float GetWidthByMeterWithTerrain() override;
    bool IsInTerrainWithTerrain(float x, float z, __Vector3 vPosBefore = __Vector3()) override;
    bool CheckInclineWithTerrain(const __Vector3& vPos, const __Vector3& vDir, float fIncline) override;

    bool CheckCollisionCameraWithShape(__Vector3& vEyeResult, const __Vector3& vAt, float fNP) override;
    float GetHeightNearstPosWithShape(const __Vector3& vPos, float fDist, __Vector3* pvNormal = nullptr) override;
    void RenderCollisionWithShape(__Vector3 &vPos) override;
    float GetHeightWithShape(float fX, float fZ, __Vector3* pvNormal = nullptr) override;
    CN3Shape* ShapeGetByIDWithShape(int iID) override;
    CN3Shape* PickWithShape(int iXScreen, int iYScreen, bool bMustHaveEvent, __Vector3* pvPick = nullptr) override;
    bool CheckCollisionWithShape(const __Vector3& vPos, const __Vector3& vDir, float fSpeedPerSec, __Vector3* pvCol = nullptr, __Vector3* pvNormal = nullptr, __Vector3* pVec = nullptr) override;

    void RenderTerrain() override;
    void RenderShape() override;
};
