#pragma once

#include "N3WorldBase.h"

class CN3TerrainManager : public CN3WorldBase
{
	friend class CN3WorldManager;

	class CN3Terrain*		m_pTerrain;
	class CN3ShapeMgr*		m_pShapes;
	class CN3SkyMng*		m_pSky;
	class CBirdMng*			m_pBirdMng;

public:
	CN3TerrainManager();
	virtual ~CN3TerrainManager();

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
	bool CheckCollisionWithShape(const __Vector3& vPos, const __Vector3& vDir, float fSpeedPerSec,
		__Vector3* pvCol = nullptr, __Vector3* pvNormal = nullptr, __Vector3* pVec = nullptr) override;

	D3DCOLOR GetSkyColorWithSky() override;
	float GetSunAngleByRadinWithSky() override;
	void RenderWeatherWithSky() override;
	void SetGameTimeWithSky(int iYear, int iMonth, int iDay, int iHour, int iMin) override;
	void SetWeatherWithSky(int iWeather, int iPercentage) override;
	D3DCOLOR GetLightDiffuseColorWithSky(int iIndex) override;
	D3DCOLOR GetLightAmbientColorWithSky(int iIndex) override;
	D3DCOLOR GetFogColorWithSky() override;

	void InitWithGrass(__Vector3 CamPo) override;

	void RenderTerrain() override;
	void RenderShape() override;	
	void RenderSky() override;
	void RenderGrass() override;
	void RenderBirdMgr() override;
	void RenderSkyWeather() override;
};
