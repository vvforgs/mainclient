#include "StdAfxBase.h"
#include "..\WarFare\N3WorldManager.h"
#include "LogWriter.h"

#include "..\WarFare\N3TerrainManager.h"
#include "..\WarFare\DungeonManager.h"

#include "..\WarFare\APISocket.h"
#include "..\WarFare\PacketDef.h"

#include "..\WarFare\GameProcedure.h"
#include "..\WarFare\PlayerMySelf.h"

#include "..\WarFare\GameEng.h"

#include "N3SndObj.h"
#include "N3SndObjStream.h"
#include "N3SndMgr.h"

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
