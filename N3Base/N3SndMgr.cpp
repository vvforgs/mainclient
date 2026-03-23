#include "StdAfxBase.h"
#include "N3SndMgr.h"
#include "N3SndObj.h"
#include "N3SndObjStream.h"
#include "N3Base.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

void CN3SndMgr::Init(HWND hWnd)
{
	Release();
	m_bSndEnable = CN3SndObj::StaticInit(hWnd);
	m_Tbl_Source.LoadFromFile("Data\\sound.tbl");
}

CN3SndObj* CN3SndMgr::CreateObj(int iID, e_SndType eType)
{
	TABLE_SOUND* pTbl = m_Tbl_Source.Find(iID);
	if(pTbl==NULL) return NULL;

	return this->CreateObj(pTbl->szFN, eType);
}

CN3SndObj* CN3SndMgr::CreateObj(const std::string& szFN, e_SndType eType)
{
	if(!m_bSndEnable) return NULL;

	CN3SndObj* pObjSrc = NULL;
	itm_Snd it = m_SndObjSrcs.find(szFN);
	if(it == m_SndObjSrcs.end())
	{
		pObjSrc = new CN3SndObj();
		if(false == pObjSrc->Create(szFN, eType))
		{
			delete pObjSrc; pObjSrc = NULL;
			return NULL;
		}
		m_SndObjSrcs.insert(val_Snd(szFN, pObjSrc));
	}
	else pObjSrc = it->second;

	if(!m_bSndDuplicated) return pObjSrc;

	if(NULL == pObjSrc) return NULL;

	CN3SndObj* pObjNew = new CN3SndObj();
	if(false == pObjNew->Duplicate(pObjSrc, eType))
	{
		delete pObjNew; pObjNew = NULL;
		return NULL;
	}

	if(pObjNew) m_SndObjs_Duplicated.push_back(pObjNew);
	return pObjNew;
}

CN3SndObjStream* CN3SndMgr::CreateStreamObj(const std::string& szFN)
{
	CN3SndObjStream* pObj = new CN3SndObjStream();
	if(false == pObj->Create(szFN))
	{
		delete pObj; pObj = NULL;
		return NULL;
	}

	m_SndObjStreams.push_back(pObj);

	return pObj;
}

CN3SndObjStream* CN3SndMgr::CreateStreamObj(int iID)
{
	TABLE_SOUND* pTbl = m_Tbl_Source.Find(iID);
	if(pTbl==NULL) return NULL;

	return this->CreateStreamObj(pTbl->szFN);
}

void CN3SndMgr::ReleaseStreamObj(CN3SndObjStream** ppObj)
{
	if(NULL == ppObj || NULL == *ppObj) return;

	itl_SndStream it = m_SndObjStreams.begin(), itEnd = m_SndObjStreams.end();
	for(; it != itEnd; it++)
	{
		if(*ppObj == *it)
		{
			delete *ppObj; *ppObj = NULL;
			m_SndObjStreams.erase(it);
			break;
		}
	}
}

void CN3SndMgr::Tick()
{
	if(!m_bSndEnable) return;

	itl_Snd it, itEnd;
	CN3SndObj* pObj = NULL;
	if(!m_bSndDuplicated)
	{
		itm_Snd it_m = m_SndObjSrcs.begin(), itEnd_m = m_SndObjSrcs.end();
		for(; it_m != itEnd_m; it_m++)
		{
			pObj = it_m->second;
			pObj->Tick();
		}
	}
	else
	{
		it = m_SndObjs_Duplicated.begin();
		itEnd = m_SndObjs_Duplicated.end();
		for(; it != itEnd; it++)
		{
			pObj = *it;
			pObj->Tick();
		}
	}

	it = m_SndObjs_PlayOnceAndRelease.begin();
	itEnd = m_SndObjs_PlayOnceAndRelease.end();
	for(; it != itEnd; )
	{
		pObj = *it;
		pObj->Tick();
		if(false == pObj->IsPlaying())
		{
			it = m_SndObjs_PlayOnceAndRelease.erase(it);
			delete pObj; pObj = NULL;
		}
		else it++;
	}

	CN3SndObjStream* pObj2 = NULL;
	itl_SndStream it2 = m_SndObjStreams.begin(), itEnd2 = m_SndObjStreams.end();
	for(; it2 != itEnd2; it2++)
	{
		pObj2 = *it2;
		if (pObj2) pObj2->Tick();
	}

	CN3SndObj::StaticTick();
}

void CN3SndMgr::ReleaseObj(CN3SndObj** ppObj)
{
	if(NULL == ppObj || NULL == *ppObj) return;
	std::string szFN = (*ppObj)->m_szFileName;

	itl_Snd it = m_SndObjs_Duplicated.begin(), itEnd = m_SndObjs_Duplicated.end();
	for(; it != itEnd; it++)
	{
		if(*ppObj == *it)
		{
			m_SndObjs_Duplicated.erase(it);
			delete *ppObj; *ppObj = NULL;
			return;
		}
	}

	it = m_SndObjs_PlayOnceAndRelease.begin();
	itEnd = m_SndObjs_PlayOnceAndRelease.end();
	for(; it != itEnd; it++)
	{
		if(*ppObj == *it)
		{
			m_SndObjs_PlayOnceAndRelease.erase(it);
			delete *ppObj; *ppObj = NULL;
			return;
		}
	}

	*ppObj = NULL;
}

void CN3SndMgr::Release()
{
	if(!m_bSndEnable) return;

	CN3SndObj* pObj = NULL;
	itm_Snd it = m_SndObjSrcs.begin(), itEnd = m_SndObjSrcs.end();
	for(; it != itEnd; it++)
	{
		pObj = it->second;
		if(pObj) delete pObj;
	}
	m_SndObjSrcs.clear();

	itl_Snd it2 = m_SndObjs_Duplicated.begin(), itEnd2 = m_SndObjs_Duplicated.end();
	for(; it2 != itEnd2; it2++)
	{
		pObj = *it2;
		if(pObj) delete pObj;
	}
	m_SndObjs_Duplicated.clear();

	it2 = m_SndObjs_PlayOnceAndRelease.begin();
	itEnd2 = m_SndObjs_PlayOnceAndRelease.end();
	for(; it2 != itEnd2; it2++)
	{
		pObj = *it2;
		if(pObj) delete pObj;
	}
	m_SndObjs_PlayOnceAndRelease.clear();

	CN3SndObjStream* pObj2 = NULL;
	itl_SndStream it3 = m_SndObjStreams.begin(), itEnd3 = m_SndObjStreams.end();
	for(; it3 != itEnd3; it3++)
	{
		pObj2 = *it3;
		if(pObj2) delete pObj2;
	}
	m_SndObjStreams.clear();

	CN3SndObj::StaticRelease();
}

bool CN3SndMgr::PlayOnceAndRelease(int iSndID, const XMFLOAT3* pPos)
{
	if(!m_bSndEnable) return false;

	TABLE_SOUND* pTbl = m_Tbl_Source.Find(iSndID);
	if(pTbl==NULL || pTbl->szFN.empty()) return false;

	CN3SndObj* pObjSrc = NULL;
	itm_Snd it = m_SndObjSrcs.find(pTbl->szFN);
	if(it == m_SndObjSrcs.end())
	{
		pObjSrc = new CN3SndObj();
		if(false == pObjSrc->Create(pTbl->szFN, (e_SndType)pTbl->iType))
		{
			delete pObjSrc; pObjSrc = NULL;
			return false;
		}
		m_SndObjSrcs.insert(val_Snd(pTbl->szFN, pObjSrc));
		if(!m_bSndDuplicated) pObjSrc->Play(pPos);
	}
	else pObjSrc = it->second;

	if(NULL == pObjSrc) return false;

	if(!m_bSndDuplicated)
	{
		pObjSrc->Play(pPos);
		return true;
	}

	CN3SndObj* pObj = new CN3SndObj();
	if(false == pObj->Duplicate(pObjSrc, (e_SndType)pTbl->iType))
	{
		delete pObj; pObj = NULL;
		return false;
	}

	if(pObj)
	{
		m_SndObjs_PlayOnceAndRelease.push_back(pObj);
		pObj->Play(pPos);
		return true;
	}
	return false;
}
