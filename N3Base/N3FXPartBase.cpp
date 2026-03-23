#include "StdAfxBase.h"
#include "N3FXPartBase.h"
#include "N3FXBundle.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3FXPartBase::CN3FXPartBase()
{
	m_iVersion = 0;
	m_iBaseVersion = 2;

	m_pRefBundle = nullptr;
	m_pRefPrevPart = nullptr;

	m_iType = FX_PART_TYPE_NONE;

	m_fLife = m_fCurrLife = 0.0f;

	m_strName.erase();

	m_vVelocity.Set(0,0,0);
	m_vAcceleration.Set(0,0,0);
	m_vRotVelocity.Set(0,0,0);
	m_vCurrVelocity = m_vVelocity;

	m_dwState = FX_PART_STATE_READY;
	m_vPos.Set(0,0,0);
	m_vCurrPos = m_vPos;

	m_ppRefTex = nullptr;
	m_iNumTex = 0;
	m_fTexFPS = 30.0f;

	m_dwSrcBlend = D3D11_BLEND_ONE;
	m_dwDestBlend = D3D11_BLEND_ONE;
	m_bAlpha = TRUE;

	m_fFadeOut = 0.0f;
	m_fFadeIn = 0.0f;

	ZeroMemory(m_pTexName, MAX_PATH);

	m_bOnGround = false;

	m_dwRenderFlag = RF_ALPHABLENDING | RF_NOTUSEFOG | RF_DIFFUSEALPHA | RF_NOTUSELIGHT | RF_DOUBLESIDED;
	
	m_dwZEnable = TRUE;
	m_dwZWrite = TRUE;
	m_dwLight = FALSE;
	m_dwDoubleSide = D3D11_CULL_NONE;
}

CN3FXPartBase::~CN3FXPartBase()
{
	if(m_ppRefTex)
	{
		for(int i=0; i<m_iNumTex;i++) CN3Base::s_MngTex.Delete(&m_ppRefTex[i]);
		delete[] m_ppRefTex;
		m_ppRefTex = nullptr;
	}
}

#ifdef _N3TOOL
bool CN3FXPartBase::ParseScript(char* szCommand, char* szBuff0, char* szBuff1, char* szBuff2, char* szBuff3)
{
    if(lstrcmpi(szCommand, "<name>")==0)
    {
        m_strName = szBuff0;
        return true;
    }

    if(lstrcmpi(szCommand, "<type>")==0)
    {
        if(lstrcmpi(szBuff0, "particle")==0) m_iType = FX_PART_TYPE_PARTICLE;
        if(lstrcmpi(szBuff0, "board")==0) m_iType = FX_PART_TYPE_BOARD;
        if(lstrcmpi(szBuff0, "mesh")==0) m_iType = FX_PART_TYPE_MESH;
        if(lstrcmpi(szBuff0, "ground")==0) m_iType = FX_PART_TYPE_BOTTOMBOARD;
        return true;
    }

    if(lstrcmpi(szCommand, "<life>")==0)
    {
        m_fLife = (float)atof(szBuff0);
        return true;
    }

    if(lstrcmpi(szCommand, "<texture>")==0)
    {
        m_iNumTex = atoi(szBuff1);
        m_ppRefTex = new CN3Texture* [m_iNumTex];

        char szPathName[_MAX_PATH];
        char szDir[_MAX_DIR];
        char szFileName[_MAX_PATH];
        char szExt[_MAX_EXT];

        sprintf(szPathName, "%s", szBuff0);
        _splitpath(szPathName, nullptr, szDir, szFileName, szExt);
        sprintf(m_pTexName,"%s%s", szDir, szFileName);
        
        std::string FileName = m_pTexName;
        char Buff[5];
        for(int i=0;i<m_iNumTex;i++)
        {
            sprintf(Buff,"%04d",i);
            FileName = m_pTexName;
            FileName += Buff;
            FileName += szExt;
            m_ppRefTex[i] = CN3Base::s_MngTex.Get(FileName);
        }
        return true;
    }

    if(lstrcmpi(szCommand, "<texture_animation_speed>")==0)
    {
        m_fTexFPS = (float)atof(szBuff0);
        return true;
    }

    if(lstrcmpi(szCommand, "<position0>")==0)
    {
        m_vPos.x = (float)atof(szBuff0);
        m_vPos.y = (float)atof(szBuff1);
        m_vPos.z = (float)atof(szBuff2);
        return true;
    }

    if(lstrcmpi(szCommand, "<velocity>")==0)
    {
        m_vVelocity.x = (float)atof(szBuff0);
        m_vVelocity.y = (float)atof(szBuff1);
        m_vVelocity.z = (float)atof(szBuff2);
        return true;
    }

    if(lstrcmpi(szCommand, "<acceleration>")==0)
    {
        m_vAcceleration.x = (float)atof(szBuff0);
        m_vAcceleration.y = (float)atof(szBuff1);
        m_vAcceleration.z = (float)atof(szBuff2);
        return true;
    }

    if(lstrcmpi(szCommand, "<rot_velocity>")==0)
    {
        m_vRotVelocity.x = (float)atof(szBuff0);
        m_vRotVelocity.y = (float)atof(szBuff1);
        m_vRotVelocity.z = (float)atof(szBuff2);
        return true;
    }

    if(lstrcmpi(szCommand, "<src_blend>")==0)
    {
        if(lstrcmpi(szBuff0, "ONE")==0) m_dwSrcBlend = D3D11_BLEND_ONE;
        else if(lstrcmpi(szBuff0, "ZERO")==0) m_dwSrcBlend = D3D11_BLEND_ZERO;
        else if(lstrcmpi(szBuff0, "SRCCOLOR")==0) m_dwSrcBlend = D3D11_BLEND_SRC_COLOR;
        else if(lstrcmpi(szBuff0, "INVSRCCOLOR")==0) m_dwSrcBlend = D3D11_BLEND_INV_SRC_COLOR;
        else if(lstrcmpi(szBuff0, "SRCALPHA")==0) m_dwSrcBlend = D3D11_BLEND_SRC_ALPHA;
        else if(lstrcmpi(szBuff0, "INVSRCALPHA")==0) m_dwSrcBlend = D3D11_BLEND_INV_SRC_ALPHA;
        return true;
    }

    if(lstrcmpi(szCommand, "<dest_blend>")==0)
    {
        if(lstrcmpi(szBuff0, "ONE")==0) m_dwDestBlend = D3D11_BLEND_ONE;
        else if(lstrcmpi(szBuff0, "ZERO")==0) m_dwDestBlend = D3D11_BLEND_ZERO;
        else if(lstrcmpi(szBuff0, "SRCCOLOR")==0) m_dwDestBlend = D3D11_BLEND_SRC_COLOR;
        else if(lstrcmpi(szBuff0, "INVSRCCOLOR")==0) m_dwDestBlend = D3D11_BLEND_INV_SRC_COLOR;
        else if(lstrcmpi(szBuff0, "SRCALPHA")==0) m_dwDestBlend = D3D11_BLEND_SRC_ALPHA;
        else if(lstrcmpi(szBuff0, "INVSRCALPHA")==0) m_dwDestBlend = D3D11_BLEND_INV_SRC_ALPHA;
        return true;
    }

    if(lstrcmpi(szCommand, "<alpha>")==0)
    {
        m_dwRenderFlag |= RF_ALPHABLENDING;
        if(lstrcmpi(szBuff0, "TRUE")==0) m_bAlpha = TRUE;
        else if(lstrcmpi(szBuff0, "FALSE")==0)
        {
            m_bAlpha = FALSE;
            m_dwRenderFlag ^= RF_ALPHABLENDING;
        }
        return true;
    }

    if(lstrcmpi(szCommand, "<fadeout>")==0)
    {
        m_fFadeOut = (float)atof(szBuff0);
        return true;
    }

    if(lstrcmpi(szCommand, "<fadein>")==0)
    {
        m_fFadeIn = (float)atof(szBuff0);
        return true;
    }

    if(lstrcmpi(szCommand, "<on_ground>")==0)
    {
        if(lstrcmpi(szBuff0, "TRUE")==0) m_bOnGround = true;
        else if(lstrcmpi(szBuff0, "FALSE")==0) m_bOnGround = false;
        return true;
    }
    
    if(lstrcmpi(szCommand, "<doubleside>")==0)
    {
        m_dwRenderFlag |= RF_DOUBLESIDED;
        if(lstrcmpi(szBuff0, "true")==0) m_dwDoubleSide = D3D11_CULL_NONE;
        if(lstrcmpi(szBuff0, "false")==0)
        {
            m_dwDoubleSide = D3D11_CULL_BACK;
            m_dwRenderFlag ^= RF_DOUBLESIDED;
        }
        return true;
    }

    if(lstrcmpi(szCommand, "<light>")==0)
    {
        m_dwRenderFlag |= RF_NOTUSELIGHT;
        if(lstrcmpi(szBuff0, "true")==0)
        {
            m_dwLight = TRUE;
            m_dwRenderFlag ^= RF_NOTUSELIGHT;
        }
        if(lstrcmpi(szBuff0, "false")==0) m_dwLight = FALSE;
        return true;
    }

    if(lstrcmpi(szCommand, "<zbuffer>")==0)
    {
        m_dwRenderFlag |= RF_NOTZBUFFER; 
        if(lstrcmpi(szBuff0, "true")==0)
        {
            m_dwZEnable = TRUE;
            m_dwRenderFlag ^= RF_NOTZBUFFER; 
        }
        if(lstrcmpi(szBuff0, "false")==0) m_dwZEnable = FALSE;
        return true;
    }

    if(lstrcmpi(szCommand, "<zwrite>")==0)
    {
        m_dwRenderFlag |= RF_NOTZWRITE;
        if(lstrcmpi(szBuff0, "true")==0)
        {
            m_dwZWrite = TRUE;
            m_dwRenderFlag ^= RF_NOTZWRITE;
        }
        if(lstrcmpi(szBuff0, "false")==0) m_dwZWrite = FALSE;
        return true;
    }
    
    return false;
}
#endif

#ifdef _N3TOOL
bool CN3FXPartBase::DecodeScriptFile(const char* lpPathName)
{
    CN3BaseFileAccess::FileNameSet(lpPathName);
        
    FILE* stream = fopen(lpPathName, "r");
    if(!stream) return false;

    char szLine[512] = "", szCommand[80] = "", szBuf[4][80] = { "", "", "", ""};
    char* pResult = fgets(szLine, 512, stream);
    sscanf(szLine, "%s %s %s %s %s", szCommand, szBuf[0], szBuf[1], szBuf[2], szBuf[3]);

    if(lstrcmpi(szCommand, "<n3fxpart>"))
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
        ParseScript(szCommand, szBuf[0], szBuf[1], szBuf[2], szBuf[3]);    
    }
    fclose(stream);
    Init();

    return true;
}
#endif

void CN3FXPartBase::Init()
{
    m_fCurrLife = 0.0f;
    m_vCurrVelocity = m_vVelocity;
    m_vCurrPos = m_vPos;
}

void CN3FXPartBase::Start()
{
    m_dwState = FX_PART_STATE_LIVE;
}

void CN3FXPartBase::Stop()
{
    m_dwState = FX_PART_STATE_DYING;
    m_fCurrLife = m_fLife + m_fFadeIn;
}

bool CN3FXPartBase::Tick()
{
    if(m_dwState==FX_PART_STATE_DEAD || m_dwState==FX_PART_STATE_READY) return false;

    m_fCurrLife += CN3Base::s_fSecPerFrm;
    if(m_fLife > 0.0f && m_dwState==FX_PART_STATE_LIVE)
    {
        if(m_fCurrLife >= (m_fLife+m_fFadeIn)) Stop();
    }
    if(m_dwState==FX_PART_STATE_DYING)
    {
        if(IsDead())
        {
            m_dwState = FX_PART_STATE_DEAD;
            Init();
            return false;
        }        
    }
    return true;
}

bool CN3FXPartBase::IsDead()
{
    return true;
}

void CN3FXPartBase::Render()
{
}

bool CN3FXPartBase::Load(HANDLE hFile)
{    
    uint8_t cTmp;
    DWORD dwRWC = 0;
    
    ReadFile(hFile, &cTmp, sizeof(uint8_t), &dwRWC, nullptr);
    m_iVersion = (int)cTmp;

    ReadFile(hFile, &cTmp, sizeof(uint8_t), &dwRWC, nullptr);
    m_iBaseVersion = (int)cTmp;

    if (m_iFileFormatVersion == N3FORMAT_VER_2062) {
        int iIDK0, iIDK1;
        ReadFile(hFile, &iIDK0, sizeof(int), &dwRWC, nullptr);
        ReadFile(hFile, &iIDK1, sizeof(int), &dwRWC, nullptr);
    }

    ReadFile(hFile, &m_fLife, sizeof(float), &dwRWC, nullptr);
    if(m_fLife > 10.0f) m_fLife = 10.0f;

    ReadFile(hFile, &cTmp, sizeof(uint8_t), &dwRWC, nullptr);
    m_iType = (int)cTmp;

    ReadFile(hFile, &m_vVelocity, sizeof(__Vector3), &dwRWC, nullptr);
    ReadFile(hFile, &m_vAcceleration, sizeof(__Vector3), &dwRWC, nullptr);
    ReadFile(hFile, &m_vRotVelocity, sizeof(__Vector3), &dwRWC, nullptr);

    ReadFile(hFile, &m_bOnGround, sizeof(bool), &dwRWC, nullptr);

    ReadFile(hFile, &m_vPos, sizeof(__Vector3), &dwRWC, nullptr);

    ReadFile(hFile, &m_iNumTex, sizeof(int), &dwRWC, nullptr);
    ReadFile(hFile, &m_fTexFPS, sizeof(float), &dwRWC, nullptr);
    ReadFile(hFile, m_pTexName, MAX_PATH, &dwRWC, nullptr);

    if(m_iBaseVersion<2)
    {
        ReadFile(hFile, &m_bAlpha, sizeof(BOOL), &dwRWC, nullptr);
        ReadFile(hFile, &m_dwSrcBlend, sizeof(uint32_t), &dwRWC, nullptr);
        ReadFile(hFile, &m_dwDestBlend, sizeof(uint32_t), &dwRWC, nullptr);

        ReadFile(hFile, &m_fFadeOut, sizeof(float), &dwRWC, nullptr);    
        ReadFile(hFile, &m_fFadeIn, sizeof(float), &dwRWC, nullptr);
    }
    if(m_iBaseVersion>=2)
    {
        ReadFile(hFile, &m_dwSrcBlend, sizeof(uint32_t), &dwRWC, nullptr);
        ReadFile(hFile, &m_dwDestBlend, sizeof(uint32_t), &dwRWC, nullptr);

        ReadFile(hFile, &m_fFadeOut, sizeof(float), &dwRWC, nullptr);    
        ReadFile(hFile, &m_fFadeIn, sizeof(float), &dwRWC, nullptr);

        ReadFile(hFile, &m_dwRenderFlag, sizeof(uint32_t), &dwRWC, nullptr);

        if (m_iFileFormatVersion == N3FORMAT_VER_2062) {
            char strIDK0[MAX_PATH] = "";
            ReadFile(hFile, strIDK0, MAX_PATH, &dwRWC, nullptr);
        }
        
        if(m_dwRenderFlag & RF_NOTZBUFFER) m_dwZEnable = FALSE;
        else m_dwZEnable = TRUE;
        if(m_dwRenderFlag & RF_NOTZWRITE) m_dwZWrite = FALSE;
        else m_dwZWrite = TRUE;
        if(m_dwRenderFlag & RF_DOUBLESIDED) m_dwDoubleSide = D3D11_CULL_NONE;
        else m_dwDoubleSide = D3D11_CULL_BACK;
        if(m_dwRenderFlag & RF_NOTUSELIGHT) m_dwLight = FALSE;
        else m_dwLight = TRUE;
        if(m_dwRenderFlag & RF_ALPHABLENDING) m_bAlpha = TRUE;
        else m_bAlpha = FALSE;        
    }
    
    m_ppRefTex = new CN3Texture* [m_iNumTex];

    std::string FileName;
    char Buff[5];
    for(int i=0;i<m_iNumTex;i++)
    {
        sprintf(Buff,"%04d",i);
        FileName = m_pTexName;
        FileName += Buff;
        FileName += ".dxt";

        m_ppRefTex[i] = CN3Base::s_MngTex.Get(FileName);
    }    

    return true;
}

bool CN3FXPartBase::Save(HANDLE hFile)
{
    uint8_t cTmp;
    DWORD dwRWC = 0;
    
    cTmp = (uint8_t)m_iVersion;
    WriteFile(hFile, &cTmp, sizeof(uint8_t), &dwRWC, nullptr);

    cTmp = (uint8_t)m_iBaseVersion;
    WriteFile(hFile, &cTmp, sizeof(uint8_t), &dwRWC, nullptr);

    WriteFile(hFile, &m_fLife, sizeof(float), &dwRWC, nullptr);

    cTmp = (uint8_t)m_iType;
    WriteFile(hFile, &cTmp, sizeof(uint8_t), &dwRWC, nullptr);

    WriteFile(hFile, &m_vVelocity, sizeof(__Vector3), &dwRWC, nullptr);
    WriteFile(hFile, &m_vAcceleration, sizeof(__Vector3), &dwRWC, nullptr);
    WriteFile(hFile, &m_vRotVelocity, sizeof(__Vector3), &dwRWC, nullptr);

    WriteFile(hFile, &m_bOnGround, sizeof(bool), &dwRWC, nullptr);

    WriteFile(hFile, &m_vPos, sizeof(__Vector3), &dwRWC, nullptr);

    WriteFile(hFile, &m_iNumTex, sizeof(int), &dwRWC, nullptr);

    WriteFile(hFile, &m_fTexFPS, sizeof(float), &dwRWC, nullptr);

    WriteFile(hFile, m_pTexName, MAX_PATH, &dwRWC, nullptr);

    WriteFile(hFile, &m_dwSrcBlend, sizeof(uint32_t), &dwRWC, nullptr);
    WriteFile(hFile, &m_dwDestBlend, sizeof(uint32_t), &dwRWC, nullptr);

    WriteFile(hFile, &m_fFadeOut, sizeof(float), &dwRWC, nullptr);
    WriteFile(hFile, &m_fFadeIn, sizeof(float), &dwRWC, nullptr);
    
    m_dwRenderFlag = RF_ALPHABLENDING | RF_NOTUSEFOG | RF_DIFFUSEALPHA | RF_NOTUSELIGHT | RF_DOUBLESIDED | RF_NOTZWRITE | RF_NOTZBUFFER; 
    if(m_dwZEnable == TRUE) m_dwRenderFlag ^= RF_NOTZBUFFER;
    if(m_dwZWrite == TRUE) m_dwRenderFlag ^= RF_NOTZWRITE;
    if(m_dwDoubleSide != D3D11_CULL_NONE) m_dwRenderFlag ^= RF_DOUBLESIDED;
    if(m_dwLight == TRUE) m_dwRenderFlag ^= RF_NOTUSELIGHT;
    if(m_bAlpha != TRUE) m_dwRenderFlag ^= RF_ALPHABLENDING;
    
    WriteFile(hFile, &m_dwRenderFlag, sizeof(uint32_t), &dwRWC, nullptr);

    return true;
}

void CN3FXPartBase::Duplicate(CN3FXPartBase* pSrc)
{
    m_iVersion = pSrc->m_iVersion;
    m_fLife = pSrc->m_fLife;
    m_iType = pSrc->m_iType;

    m_vVelocity = pSrc->m_vVelocity;
    m_vAcceleration = pSrc->m_vAcceleration;
    m_vRotVelocity = pSrc->m_vRotVelocity;

    m_bOnGround = pSrc->m_bOnGround;

    m_vPos = pSrc->m_vPos;
    m_iNumTex = pSrc->m_iNumTex;
    m_fTexFPS = pSrc->m_fTexFPS;
    sprintf(m_pTexName, "%s", pSrc->m_pTexName);

    m_dwZEnable = pSrc->m_dwZEnable;
    m_dwZWrite = pSrc->m_dwZWrite;
    m_dwLight = pSrc->m_dwLight;
    m_dwDoubleSide = pSrc->m_dwDoubleSide;
    
    m_bAlpha = pSrc->m_bAlpha;
    m_dwSrcBlend = pSrc->m_dwSrcBlend;
    m_dwDestBlend = pSrc->m_dwDestBlend;

    m_fFadeOut = pSrc->m_fFadeOut;
    m_fFadeIn = pSrc->m_fFadeIn;

    m_ppRefTex = new CN3Texture* [m_iNumTex];

    std::string FileName;
    char Buff[5];
    for(int i=0;i<m_iNumTex;i++)
    {
        sprintf(Buff,"%04d",i);
        FileName = m_pTexName;
        FileName += Buff;
        FileName += ".dxt";

        m_ppRefTex[i] = CN3Base::s_MngTex.Get(FileName);
    }
}
