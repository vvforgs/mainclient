#pragma once

#include "N3SndDef.h"
#include "N3TableBase.h"
#include <list>
#include <map>

class CN3SndObj;
class CN3SndObjStream;

typedef std::list<CN3SndObj*>::iterator itl_Snd;
typedef std::list<CN3SndObjStream*>::iterator itl_SndStream;
typedef std::map<std::string, CN3SndObj*>::iterator itm_Snd;
typedef std::pair<std::string, CN3SndObj*> val_Snd;

class CN3SndMgr
{
protected:
    bool m_bSndEnable;
    bool m_bSndDuplicated;
    std::map<std::string, CN3SndObj*> m_SndObjSrcs;
    std::list<CN3SndObjStream*> m_SndObjStreams;
    std::list<CN3SndObj*> m_SndObjs_Duplicated;
    std::list<CN3SndObj*> m_SndObjs_PlayOnceAndRelease;
    CN3TableBase<TABLE_SOUND> m_Tbl_Source;

public:
    CN3SndMgr() : m_bSndEnable(false), m_bSndDuplicated(false) {}
    virtual ~CN3SndMgr() { Release(); }
    
    void Release();
    
    void Init(HWND hWnd);
    void Tick();
    
    CN3SndObj* GetSndObj(const std::string& szFN)
    {
        auto it = m_SndObjSrcs.find(szFN);
        if (it != m_SndObjSrcs.end())
            return it->second;
        return nullptr;
    }
    
    CN3SndObjStream* CreateStreamObj(const std::string& szFN);
    CN3SndObjStream* CreateStreamObj(int iID);
    CN3SndObjStream* GetStreamObj(const std::string& szFN);
    void ReleaseStreamObj(CN3SndObjStream* pStreamObj);
    void ReleaseStreamObj(CN3SndObjStream** ppStreamObj);
    void PlayOnceAndRelease(const std::string& szFN, const XMFLOAT3* pPos);
    bool PlayOnceAndRelease(int iID, const XMFLOAT3* pPos);
    
    CN3SndObj* CreateObj(const std::string& szFN) { return GetSndObj(szFN); }
    CN3SndObj* CreateObj(int iID, e_SndType eType);
    CN3SndObj* CreateObj(const std::string& szFN, e_SndType eType);
    void ReleaseObj(CN3SndObj* pObj);
    void ReleaseObj(CN3SndObj** ppObj);
};
