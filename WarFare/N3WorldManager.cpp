#include "StdAfx.h"
#include "N3WorldManager.h"
#include "..\N3Base\LogWriter.h"

#include "N3TerrainManager.h"
#include "DungeonManager.h"

#include "APISocket.h"
#include "PacketDef.h"

#include "GameProcedure.h"
#include "PlayerMySelf.h"

#include "GameEng.h"

#include "..\N3Base\N3SndObj.h"
#include "..\N3Base\N3SndObjStream.h"
#include "..\N3Base\N3SndMgr.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3WorldManager::CN3WorldManager()
{
	m_pActiveWorld = nullptr;
	m_bIndoor = true;
}

CN3WorldManager::~CN3WorldManager()
{
	if (m_pActiveWorld)
		delete m_pActiveWorld;
	m_pActiveWorld = nullptr;
}

void CN3WorldManager::InitWorld(int iZoneID, const __Vector3& vPosPlayer)
{
	CLogWriter::Write("CN3WorldManager::InitWorld Pre delete");

	if (m_pActiveWorld)
		delete m_pActiveWorld;

	if (iZoneID != 51)
	{
		CLogWriter::Write("CN3WorldManager::InitWorld Pre new Terrain ZoneID(%d)", iZoneID);

		m_pActiveWorld = new CN3TerrainManager();	
		m_bIndoor = false;
	}
	else
	{
		CLogWriter::Write("CN3WorldManager::InitWorld Pre new Dungeon ZoneID(%d)", iZoneID);

		m_pActiveWorld = new CDungeonManager();
		m_bIndoor = true;
	}

	m_pActiveWorld->InitWorld(iZoneID, vPosPlayer);
}

void CN3WorldManager::Tick()
{
	if (m_pActiveWorld)
		m_pActiveWorld->Tick();
}
