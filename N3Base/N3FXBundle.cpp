#include "StdAfxBase.h"
#include "N3FXBundle.h"
#include "N3FXPartParticles.h"
#include "N3FXPartBillBoard.h"
#include "N3FXPartMesh.h"
#include "N3FXPartBottomBoard.h"

#include "N3SndMgr.h"
#include "N3SndObj.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

float CN3FXBundle::m_fEffectSndDist = 48.0f;

CN3FXBundle::CN3FXBundle()
{
    m_iVersion = 2;
    m_strName.erase();
    for(int i=0;i<MAX_FX_PART;i++) m_pPart[i] = nullptr;
    m_fLife0 = 0.0f;
    
    m_dwState = FX_BUNDLE_STATE_DEAD;
    m_fLife = 0.0f;

    m_vPos.Set(0.0f, 0.0f, 0.0f);
    m_vDir.Set(0.0f, 0.0f, 1.0f);
    m_vDestPos.Set(0.0f, 0.0f, 0.0f);

    m_iMoveType = FX_BUNDLE_MOVE_NONE;
    m_fVelocity = 0.0f;
    
    m_iSourceID = 0;
    m_iTargetID = 0;
    m_iTargetJoint = 0;
    m_iSourceJoint = 0;

    m_bDependScale = false;

    m_fTargetScale = 1.0f;

    m_bStatic = false;

    m_pSndObj = nullptr;
}

CN3FXBundle::~CN3FXBundle()
{
    m_strName.erase();

    for(int i=0;i<MAX_FX_PART;i++)
    {
        if(m_pPart[i])
        {
            if(m_pPart[i]->pPart) { delete m_pPart[i]->pPart; m_pPart[i]->pPart = nullptr; }
            delete m_pPart[i];
            m_pPart[i] = nullptr;
        }
    }    

#ifdef _N3GAME
    if(m_pSndObj) CN3Base::s_SndMgr.ReleaseObj(m_pSndObj);
#endif
}

#ifdef _N3TOOL
bool CN3FXBundle::DecodeScriptFile(const char* lpPathName)
{
    FILE* stream = fopen(lpPathName, "r");
    if(!stream) return false;

    char szGamePathName[_MAX_PATH];
    char szDrive[_MAX_DRIVE], szDir[_MAX_DIR], szFName[_MAX_FNAME], szExt[_MAX_EXT];
    _splitpath(lpPathName, szDrive, szDir, szFName, szExt);
    _makepath(szGamePathName, szDrive, szDir, szFName, "fxb");

    CN3BaseFileAccess::FileNameSet(szGamePathName);

    char szLine[512] = "", szCommand[80] = "", szBuf[4][80] = { "", "", "", ""};
    char* pResult = fgets(szLine, 512, stream);
    sscanf(szLine, "%s %s %s %s %s", szCommand, szBuf[0], szBuf[1], szBuf[2], szBuf[3]);

    if(lstrcmpi(szCommand, "<n3fxbundle>"))
    {
        fclose(stream);
        return false;
    }

    while(!feof(stream))
    {
        char* pResult = fgets(szLine, 512, stream);
        if(pResult == nullptr) continue;

        ZeroMemory(szCommand,80);
        ZeroMemory(szBuf[0],80);
        ZeroMemory(szBuf[1],80);
        ZeroMemory(szBuf[2],80);
        ZeroMemory(szBuf[3],80);

        sscanf(szLine, "%s %s %s %s %s", szCommand, szBuf[0], szBuf[1], szBuf[2], szBuf[3]);

        if(lstrcmpi(szCommand, "<name>")==0)
        {
            m_strName = szBuf[0];
            continue;
        }

        if(lstrcmpi(szCommand, "<part>")==0)
        {
            char szFullPath[_MAX_PATH];
            sprintf(szFullPath,"%s%s",CN3Base::PathGet().c_str(), szBuf[0]);
            
            FXPARTWITHSTARTTIME* pPart = new FXPARTWITHSTARTTIME;
            pPart->fStartTime = atof(szBuf[1]);

            pPart->pPart = SetPart(szFullPath);

            if(!(pPart->pPart)) { delete pPart; continue; }

            for(int i=0;i<MAX_FX_PART;i++)
            {
                if(!m_pPart[i])
                {
                    m_pPart[i] = pPart;
                    break;
                }
            }
            continue;            
        }
        if(lstrcmpi(szCommand, "<velocity>")==0)
        {
            m_fVelocity = atof(szBuf[0]);
            continue;
        }
        if(lstrcmpi(szCommand, "<depend_scale>")==0)
        {
            if(lstrcmpi(szBuf[0], "true")==0) m_bDependScale = true;
            else m_bDependScale = false;
            continue;
        }
        if(lstrcmpi(szCommand, "<Static_Pos>")==0)
        {
            if(lstrcmpi(szBuf[0], "true")==0) m_bStatic = true;
            else m_bStatic = false;
            continue;
        }
    }
    fclose(stream);

    Init();

    return true;
}
#endif

#ifdef _N3TOOL
CN3FXPartBase* CN3FXBundle::SetPart(const char* pFileName)
{
    int PartType = FX_PART_TYPE_NONE;

    FILE* stream = fopen(pFileName, "r");
    if(!stream) return nullptr;
    
    char szLine[512] = "", szCommand[80] = "", szBuf[4][80] = { "", "", "", ""};
    char* pResult = fgets(szLine, 512, stream);
    sscanf(szLine, "%s %s %s %s %s", szCommand, szBuf[0], szBuf[1], szBuf[2], szBuf[3]);
    
    if(lstrcmpi(szCommand, "<n3fxPart>"))
    {
        fclose(stream);
        return nullptr;
    }

    while(!feof(stream))
    {
        char* pResult = fgets(szLine, 512, stream);
        if(pResult == nullptr) continue;

        ZeroMemory(szCommand,80);
        ZeroMemory(szBuf[0],80);
        ZeroMemory(szBuf[1],80);
        ZeroMemory(szBuf[2],80);
        ZeroMemory(szBuf[3],80);
        sscanf(szLine, "%s %s %s %s %s", szCommand, szBuf[0], szBuf[1], szBuf[2], szBuf[3]);

        if(lstrcmpi(szCommand, "<type>")==0)
        {
            if(lstrcmpi(szBuf[0], "particle")==0) PartType = FX_PART_TYPE_PARTICLE;
            else if(lstrcmpi(szBuf[0], "board")==0) PartType = FX_PART_TYPE_BOARD;
            else if(lstrcmpi(szBuf[0], "mesh")==0) PartType = FX_PART_TYPE_MESH;
            else if(lstrcmpi(szBuf[0], "ground")==0) PartType = FX_PART_TYPE_BOTTOMBOARD;
        }        
    }
    fclose(stream);

    CN3FXPartBase* pPart;
    if(PartType == FX_PART_TYPE_PARTICLE)
    {
        pPart = new CN3FXPartParticles;
        pPart->m_pRefBundle = this;
        pPart->m_pRefPrevPart = nullptr;                        
        pPart->DecodeScriptFile(pFileName);
        return pPart;
    }
    else if(PartType == FX_PART_TYPE_BOARD)
    {
        pPart = new CN3FXPartBillBoard;
        pPart->m_pRefBundle = this;
        pPart->m_pRefPrevPart = nullptr;
        pPart->DecodeScriptFile(pFileName);
        return pPart;
    }
    else if(PartType == FX_PART_TYPE_MESH)
    {
        pPart = new CN3FXPartMesh;
        pPart->m_pRefBundle = this;
        pPart->m_pRefPrevPart = nullptr;
        pPart->DecodeScriptFile(pFileName);
        return pPart;
    }
    else if(PartType == FX_PART_TYPE_BOTTOMBOARD)
    {
        pPart = new CN3FXPartBottomBoard;
        pPart->m_pRefBundle = this;
        pPart->m_pRefPrevPart = nullptr;
        pPart->DecodeScriptFile(pFileName);
        return pPart;
    }
    return nullptr;
}
#endif

void CN3FXBundle::Init()
{
    m_fLife = 0.0f;
    m_dwState = FX_BUNDLE_STATE_DEAD;
    
    m_vPos.Set(0.0f, 0.0f, 0.0f);
    m_vDir.Set(0.0f, 0.0f, 1.0f);

    for(int i=0;i<MAX_FX_PART;i++)
    {
        if(m_pPart[i] && m_pPart[i]->pPart)
        {
            m_pPart[i]->pPart->Init();
        }
    }
}

bool CN3FXBundle::Load(HANDLE hFile)
{
    DWORD dwRWC = 0;

    ReadFile(hFile, &m_iVersion, sizeof(int), &dwRWC, nullptr);
    
    ReadFile(hFile, &m_fLife0, sizeof(float), &dwRWC, nullptr);
    if(m_fLife0 > 10.0f) m_fLife0 = 10.0f; 
    ReadFile(hFile, &m_fVelocity, sizeof(float), &dwRWC, nullptr);

    ReadFile(hFile, &m_bDependScale, sizeof(bool), &dwRWC, nullptr);

    if(m_iVersion==0)
    {
        for(int i=0;i<8;i++)
        {
            int iType;

            ReadFile(hFile, &iType, sizeof(int), &dwRWC, nullptr);

            if(iType == FX_PART_TYPE_NONE) continue;

            else if(iType == FX_PART_TYPE_PARTICLE)
            {
                m_pPart[i] = new FXPARTWITHSTARTTIME;
                
                float fStartTime;

                ReadFile(hFile, &(fStartTime), sizeof(float), &dwRWC, nullptr);

                m_pPart[i]->fStartTime = fStartTime;

                m_pPart[i]->pPart = new CN3FXPartParticles;
                m_pPart[i]->pPart->m_pRefBundle = this;
                m_pPart[i]->pPart->m_pRefPrevPart = nullptr;
                m_pPart[i]->pPart->m_iType = FX_PART_TYPE_PARTICLE;
                m_pPart[i]->pPart->Load(hFile);
            }

            else if(iType == FX_PART_TYPE_BOARD)
            {
                m_pPart[i] = new FXPARTWITHSTARTTIME;
                
                float fStartTime;
                
                ReadFile(hFile, &(fStartTime), sizeof(float), &dwRWC, nullptr);

                m_pPart[i]->fStartTime = fStartTime;

                m_pPart[i]->pPart = new CN3FXPartBillBoard;
                m_pPart[i]->pPart->m_pRefBundle = this;
                m_pPart[i]->pPart->m_pRefPrevPart = nullptr;
                m_pPart[i]->pPart->m_iType = FX_PART_TYPE_BOARD;
                m_pPart[i]->pPart->Load(hFile);
            }

            else if(iType == FX_PART_TYPE_MESH)
            {
                m_pPart[i] = new FXPARTWITHSTARTTIME;
                
                float fStartTime;
                
                ReadFile(hFile, &(fStartTime), sizeof(float), &dwRWC, nullptr);

                m_pPart[i]->fStartTime = fStartTime;

                m_pPart[i]->pPart = new CN3FXPartMesh;
                m_pPart[i]->pPart->m_pRefBundle = this;
                m_pPart[i]->pPart->m_pRefPrevPart = nullptr;
                m_pPart[i]->pPart->m_iType = FX_PART_TYPE_MESH;
                m_pPart[i]->pPart->Load(hFile);
            }
            else if(iType == FX_PART_TYPE_BOTTOMBOARD)
            {
                m_pPart[i] = new FXPARTWITHSTARTTIME;
                
                float fStartTime;
                
                ReadFile(hFile, &(fStartTime), sizeof(float), &dwRWC, nullptr);

                m_pPart[i]->fStartTime = fStartTime;

                m_pPart[i]->pPart = new CN3FXPartBottomBoard;
                m_pPart[i]->pPart->m_pRefBundle = this;
                m_pPart[i]->pPart->m_pRefPrevPart = nullptr;
                m_pPart[i]->pPart->m_iType = FX_PART_TYPE_BOTTOMBOARD;
                m_pPart[i]->pPart->Load(hFile);
            }
        }
    }
    if(m_iVersion>=1)
    {
        for(int i=0;i<MAX_FX_PART;i++)
        {
            int iType;

            ReadFile(hFile, &iType, sizeof(int), &dwRWC, nullptr);

            if(iType == FX_PART_TYPE_NONE) continue;

            else if(iType == FX_PART_TYPE_PARTICLE)
            {
                m_pPart[i] = new FXPARTWITHSTARTTIME;
                
                float fStartTime;

                ReadFile(hFile, &(fStartTime), sizeof(float), &dwRWC, nullptr);

                m_pPart[i]->fStartTime = fStartTime;

                m_pPart[i]->pPart = new CN3FXPartParticles;
                m_pPart[i]->pPart->m_pRefBundle = this;
                m_pPart[i]->pPart->m_pRefPrevPart = nullptr;
                m_pPart[i]->pPart->m_iType = FX_PART_TYPE_PARTICLE;
                m_pPart[i]->pPart->Load(hFile);
            }

            else if(iType == FX_PART_TYPE_BOARD)
            {
                m_pPart[i] = new FXPARTWITHSTARTTIME;
                
                float fStartTime;
                
                ReadFile(hFile, &(fStartTime), sizeof(float), &dwRWC, nullptr);

                m_pPart[i]->fStartTime = fStartTime;

                m_pPart[i]->pPart = new CN3FXPartBillBoard;
                m_pPart[i]->pPart->m_pRefBundle = this;
                m_pPart[i]->pPart->m_pRefPrevPart = nullptr;
                m_pPart[i]->pPart->m_iType = FX_PART_TYPE_BOARD;
                m_pPart[i]->pPart->Load(hFile);
            }

            else if(iType == FX_PART_TYPE_MESH)
            {
                m_pPart[i] = new FXPARTWITHSTARTTIME;
                
                float fStartTime;
                
                ReadFile(hFile, &(fStartTime), sizeof(float), &dwRWC, nullptr);

                m_pPart[i]->fStartTime = fStartTime;

                m_pPart[i]->pPart = new CN3FXPartMesh;
                m_pPart[i]->pPart->m_pRefBundle = this;
                m_pPart[i]->pPart->m_pRefPrevPart = nullptr;
                m_pPart[i]->pPart->m_iType = FX_PART_TYPE_MESH;
                m_pPart[i]->pPart->Load(hFile);
            }
            else if(iType == FX_PART_TYPE_BOTTOMBOARD)
            {
                m_pPart[i] = new FXPARTWITHSTARTTIME;
                
                float fStartTime;
                
                ReadFile(hFile, &(fStartTime), sizeof(float), &dwRWC, nullptr);

                m_pPart[i]->fStartTime = fStartTime;

                m_pPart[i]->pPart = new CN3FXPartBottomBoard;
                m_pPart[i]->pPart->m_pRefBundle = this;
                m_pPart[i]->pPart->m_pRefPrevPart = nullptr;
                m_pPart[i]->pPart->m_iType = FX_PART_TYPE_BOTTOMBOARD;
                m_pPart[i]->pPart->Load(hFile);
            }
        }
    }

    if(m_iVersion>=2)
    {
        ReadFile(hFile, &m_bStatic, sizeof(bool), &dwRWC, nullptr);
    }

    return true;
}

bool CN3FXBundle::Save(HANDLE hFile)
{
    DWORD dwRWC = 0;
    WriteFile(hFile, &m_iVersion, sizeof(int), &dwRWC, nullptr);
    WriteFile(hFile, &m_fLife0, sizeof(float), &dwRWC, nullptr);
    WriteFile(hFile, &m_fVelocity, sizeof(float), &dwRWC, nullptr);

    WriteFile(hFile, &m_bDependScale, sizeof(bool), &dwRWC, nullptr);

    for(int i=0;i<MAX_FX_PART;i++)
    {
        if(m_pPart[i] && m_pPart[i]->pPart)
        {
            WriteFile(hFile, &(m_pPart[i]->pPart->m_iType), sizeof(int), &dwRWC, nullptr);

            WriteFile(hFile, &(m_pPart[i]->fStartTime), sizeof(float), &dwRWC, nullptr);
            m_pPart[i]->pPart->Save(hFile);
        }
        else
        {
            int Type = FX_PART_TYPE_NONE;
            WriteFile(hFile, &Type, sizeof(int), &dwRWC, nullptr);
        }
    }

    WriteFile(hFile, &m_bStatic, sizeof(bool), &dwRWC, nullptr);

    return true;
}

bool CN3FXBundle::Tick()
{
    if(m_dwState==FX_BUNDLE_STATE_DEAD) return false;

    m_fLife += CN3Base::s_fSecPerFrm;

    if(m_dwState==FX_BUNDLE_STATE_DYING || m_dwState==FX_BUNDLE_STATE_LIVE)
    {
        if(CheckAllPartsDead() || (m_fLife0 !=0.0f && m_fLife > m_fLife0) )
        {
            m_dwState = FX_BUNDLE_STATE_DEAD;
            Init();
            return false;
        }
    }

    for(int i=0;i<MAX_FX_PART;i++)
    {
        if(m_pPart[i] && m_pPart[i]->pPart)
        {
            if(m_pPart[i]->fStartTime <= m_fLife && m_pPart[i]->pPart->m_dwState==FX_PART_STATE_READY)
            {
                m_pPart[i]->pPart->Start();
            }
            m_pPart[i]->pPart->Tick();

        }
    }
    return true;
}

void CN3FXBundle::Render()
{
    if(m_dwState==FX_BUNDLE_STATE_DEAD) return;

    for(int i=0;i<MAX_FX_PART;i++)
    {
        if(m_pPart[i] && m_pPart[i]->pPart &&
            (m_pPart[i]->pPart->m_dwState!=FX_PART_STATE_DEAD) &&
            (m_pPart[i]->pPart->m_dwState!=FX_PART_STATE_READY) )
        {
            m_pPart[i]->pPart->Render();
        }
    }
}

void CN3FXBundle::Trigger(int iSourceID, int iTargetID, int iTargetJoint, int iSndID)
{
    m_dwState = FX_BUNDLE_STATE_LIVE;
    
    m_iSourceID = iSourceID;
    m_iTargetID = iTargetID;
    m_iTargetJoint = iTargetJoint;

    for(int i=0;i<MAX_FX_PART;i++)
    {
        if(m_pPart[i] && m_pPart[i]->pPart)
        {
            m_pPart[i]->pPart->m_dwState = FX_PART_STATE_READY;
        }
    }

#ifdef _N3GAME
    if(iSndID>=0)
    {
        float fDist = (s_CameraData.vEye - m_vPos).Magnitude();
        if(fDist < m_fEffectSndDist)
            CN3Base::s_SndMgr.PlayOnceAndRelease(iSndID, &m_vPos);
    }
#endif
}

void CN3FXBundle::Stop(bool immediately)
{
    if(m_dwState == FX_BUNDLE_STATE_DEAD) return;

    if(!immediately)
    {
        m_dwState = FX_BUNDLE_STATE_DYING;
        for(int i=0;i<MAX_FX_PART;i++)
        {
            if(m_pPart[i] && m_pPart[i]->pPart)
            {
                m_pPart[i]->pPart->Stop();
            }
        }
    }
    else
    {
        m_dwState = FX_BUNDLE_STATE_DYING;
        Init();
    }
}

bool CN3FXBundle::CheckAllPartsDead()
{
    for(int i=0;i<MAX_FX_PART;i++)
    {
        if(m_pPart[i] && m_pPart[i]->pPart)
        {
            if(m_pPart[i]->pPart->m_dwState != FX_PART_STATE_DEAD) return false;
        }
    }
    return true;
}

CN3FXPartBase* CN3FXBundle::GetPart(int i)
{
    if(i<0 || i>=MAX_FX_PART) return nullptr;

    if(m_pPart[i]) return m_pPart[i]->pPart;

    return nullptr;
}

float CN3FXBundle::GetPartSTime(int i)
{
    if(i<0 || i>=MAX_FX_PART) return -1.0f;

    if(m_pPart[i]) return m_pPart[i]->fStartTime;

    return -1.0f;
}

void CN3FXBundle::SetPartSTime(int i, float time)
{
    if(i<0 || i>=MAX_FX_PART) return;

    if(m_pPart[i]) m_pPart[i]->fStartTime = time;
    return;
}

void CN3FXBundle::Duplicate(CN3FXBundle* pDestBundle)
{
    pDestBundle->FileNameSet(this->FileName());

    pDestBundle->m_iVersion = m_iVersion;
    pDestBundle->m_fLife0 = m_fLife0;
    
    pDestBundle->m_fVelocity = m_fVelocity;
    pDestBundle->m_bDependScale = m_bDependScale;
    pDestBundle->m_bStatic = pDestBundle->m_bStatic;

    for(int i=0;i<MAX_FX_PART;i++)
    {
        if(m_pPart[i])
        {
            if(m_pPart[i]->pPart->m_iType == FX_PART_TYPE_PARTICLE)
            {
                pDestBundle->m_pPart[i] = new FXPARTWITHSTARTTIME;

                pDestBundle->m_pPart[i]->fStartTime = m_pPart[i]->fStartTime;

                pDestBundle->m_pPart[i]->pPart = new CN3FXPartParticles;
                CN3FXPartParticles* pPart = (CN3FXPartParticles*)pDestBundle->m_pPart[i]->pPart;

                pPart->m_pRefBundle = pDestBundle;
                pPart->m_pRefPrevPart = nullptr;
                pPart->m_iType = FX_PART_TYPE_PARTICLE;

                pPart->Duplicate((CN3FXPartParticles*)m_pPart[i]->pPart);
            }
            else if(m_pPart[i]->pPart->m_iType == FX_PART_TYPE_BOARD)
            {
                pDestBundle->m_pPart[i] = new FXPARTWITHSTARTTIME;

                pDestBundle->m_pPart[i]->fStartTime = m_pPart[i]->fStartTime;                

                pDestBundle->m_pPart[i]->pPart = new CN3FXPartBillBoard;
                CN3FXPartBillBoard* pPart = (CN3FXPartBillBoard*)pDestBundle->m_pPart[i]->pPart;

                pPart->m_pRefBundle = pDestBundle;
                pPart->m_pRefPrevPart = nullptr;
                pPart->m_iType = FX_PART_TYPE_BOARD;

                pPart->Duplicate((CN3FXPartBillBoard*)m_pPart[i]->pPart);
            }
            else if(m_pPart[i]->pPart->m_iType == FX_PART_TYPE_MESH)
            {
                pDestBundle->m_pPart[i] = new FXPARTWITHSTARTTIME;

                pDestBundle->m_pPart[i]->fStartTime = m_pPart[i]->fStartTime;

                pDestBundle->m_pPart[i]->pPart = new CN3FXPartMesh;
                CN3FXPartMesh* pPart = (CN3FXPartMesh*)pDestBundle->m_pPart[i]->pPart;
                
                pPart->m_pRefBundle = pDestBundle;
                pPart->m_pRefPrevPart = nullptr;
                pPart->m_iType = FX_PART_TYPE_MESH;

                pPart->Duplicate((CN3FXPartMesh*)m_pPart[i]->pPart);

            }
            else if(m_pPart[i]->pPart->m_iType == FX_PART_TYPE_BOTTOMBOARD)
            {
                pDestBundle->m_pPart[i] = new FXPARTWITHSTARTTIME;

                pDestBundle->m_pPart[i]->fStartTime = m_pPart[i]->fStartTime;

                pDestBundle->m_pPart[i]->pPart = new CN3FXPartBottomBoard;
                CN3FXPartBottomBoard* pPart = (CN3FXPartBottomBoard*)pDestBundle->m_pPart[i]->pPart;
                
                pPart->m_pRefBundle = pDestBundle;
                pPart->m_pRefPrevPart = nullptr;
                pPart->m_iType = FX_PART_TYPE_BOTTOMBOARD;

                pPart->Duplicate((CN3FXPartBottomBoard*)m_pPart[i]->pPart);
            }
        }
    }
}
