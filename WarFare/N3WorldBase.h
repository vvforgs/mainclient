#pragma once

#include "N3BaseFileAccess.h"
#include "N3SkyMng.h"

#include "GameBase.h"

class CN3Shape;
class CN3Terrain;
class CN3SkyMng;

class CN3WorldBase : public CN3BaseFileAccess, public CGameBase
{
	friend class CN3WorldManager;

public:
	uint8_t m_byTariff;
	uint16_t m_zoneFlags;
	ZoneAbilityType m_zoneType;
	uint8_t m_byMinLevel, m_byMaxLevel;

	bool canTradeWithOtherNation() { return (m_zoneFlags & ZF_TRADE_OTHER_NATION) != 0; }
	bool canTalkToOtherNation() { return (m_zoneFlags & ZF_TALK_OTHER_NATION) != 0; }
	bool canAttackOtherNation() { return (m_zoneFlags & ZF_ATTACK_OTHER_NATION) != 0; }
	bool canAttackSameNation() { return (m_zoneFlags & ZF_ATTACK_SAME_NATION) != 0; }
	bool isWarZone() { return (m_zoneFlags & ZF_WAR_ZONE) != 0; }
	bool isNationPVPZone() { return canAttackOtherNation() && !canAttackSameNation(); }
	bool areNPCsFriendly() { return (m_zoneFlags & ZF_FRIENDLY_NPCS) != 0; }
	bool canUpdateClan() { return (m_zoneFlags & ZF_CLAN_UPDATE) != 0; }
	uint16_t GetZoneFlags(void) { return m_zoneFlags; }
	uint8_t GetZoneType() { return m_zoneType; }
	uint8_t GetTariff() { return m_byTariff; }
	void SetTariff(uint8_t tariff) { m_byTariff = tariff; }
	uint8_t GetMinLevelReq() { return m_byMinLevel; }
	uint8_t GetMaxLevelReq() { return m_byMaxLevel; }

	virtual CN3Terrain* GetTerrainRef() = 0;
	virtual CN3SkyMng* GetSkyRef() = 0;

	virtual void InitWorld(int iZoneID, const __Vector3& vPosPlayer) = 0;
	virtual void Tick() = 0;

	virtual bool CheckCollisionCameraWithTerrain(__Vector3& vEyeResult, const __Vector3& vAt, float fNP) = 0;
	virtual float GetHeightWithTerrain(float x, float z, bool bWarp = false) = 0;
	virtual BOOL PickWideWithTerrain(int x, int y, __Vector3& vPick) = 0;
	virtual bool CheckCollisionWithTerrain(__Vector3& vPos, __Vector3& vDir, float fVelocity, __Vector3* vCol) = 0;
	virtual void GetNormalWithTerrain(float x, float z, __Vector3& vNormal) = 0;
	virtual float GetWidthByMeterWithTerrain() = 0; 
	virtual bool IsInTerrainWithTerrain(float x, float z, __Vector3 vPosBefore = __Vector3()) = 0;
	virtual bool CheckInclineWithTerrain(const __Vector3& vPos, const __Vector3& vDir, float fIncline) = 0;

	virtual bool CheckCollisionCameraWithShape(__Vector3& vEyeResult, const __Vector3& vAt, float fNP) = 0;
	virtual float GetHeightNearstPosWithShape(const __Vector3& vPos, float fDist, __Vector3* pvNormal = nullptr) = 0; 
	virtual void RenderCollisionWithShape(__Vector3 &vPos) = 0;
	virtual float GetHeightWithShape(float fX, float fZ, __Vector3* pvNormal = nullptr) = 0; 
	virtual CN3Shape* ShapeGetByIDWithShape(int iID) = 0;
	virtual CN3Shape* PickWithShape(int iXScreen, int iYScreen, bool bMustHaveEvent, __Vector3* pvPick = nullptr) = 0;
	virtual bool CheckCollisionWithShape(const __Vector3& vPos, const __Vector3& vDir, float fSpeedPerSec,
		__Vector3* pvCol = nullptr, __Vector3* pvNormal = nullptr, __Vector3* pVec = nullptr) = 0;

	virtual D3DCOLOR GetSkyColorWithSky() { return 0x00000000; }
	virtual float GetSunAngleByRadinWithSky() { return -FLT_MAX; }
	virtual void RenderWeatherWithSky() {}
	virtual void SetGameTimeWithSky(int iYear, int iMonth, int iDay, int iHour, int iMin) {}
	virtual void SetWeatherWithSky(int iWeather, int iPercentage) {}
	virtual D3DCOLOR GetLightDiffuseColorWithSky(int iIndex) { return 0xffffffff; }
	virtual D3DCOLOR GetLightAmbientColorWithSky(int iIndex) { return 0xffffffff; }
	virtual D3DCOLOR GetFogColorWithSky() { return 0xffffffff; }

	virtual void InitWithGrass(__Vector3 CamPo) {}

	virtual void RenderTerrain() = 0;
	virtual void RenderShape() = 0;	
	virtual void RenderSky() {}
	virtual void RenderGrass() {}
	virtual void RenderBirdMgr() {}
	virtual void RenderSkyWeather() {}

public:
	CN3WorldBase();
	virtual ~CN3WorldBase();
};
