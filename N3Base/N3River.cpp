#include "StdAfxBase.h"
#include "N3River.h"
#include "N3Texture.h"

#define WAVE_TOP		0.02f
#define WAVE_STEP		0.001f

CN3River::CN3River()
{
	m_fTexIndex = 0.0f;
	m_pRiverInfo = nullptr;
	m_iRiverCount = 0;
}

CN3River::~CN3River()
{
	Release();
}

void CN3River::Release()
{
	if (m_pRiverInfo)
	{
		delete[] m_pRiverInfo;
		m_pRiverInfo = nullptr;
	}
	m_iRiverCount = 0;
	m_fTexIndex = 0.0f;
	for (int i = 0; i < MAX_RIVER_TEX; i++)
	{
		m_pTexRiverSRV[i] = nullptr;
	}
}

bool CN3River::Load(HANDLE hFile)
{
	DWORD dwNum;
	uint16_t wIndex[18] = {4,0,1,4,1,5,5,1,4,5,2,6,6,2,3,6,3,7};

	ReadFile(hFile, &m_iRiverCount, sizeof(m_iRiverCount), &dwNum, NULL);
	if (m_iRiverCount == 0) return false;

	
	m_pRiverInfo = new _RIVER_INFO[m_iRiverCount];

	_RIVER_INFO* pInfo = nullptr;
	for (int i=0;i<m_iRiverCount;i++)
	 {
		pInfo = m_pRiverInfo+i;
	 ReadFile(hFile, &pInfo->iVC, sizeof(int), &dwNum, NULL);
        __ASSERT(pInfo->iVC, "CN3River : nVertexCount is zero!!");
        __ASSERT(pInfo->iVC%4==0, "RiverVertex count must multiple of 4");

        pInfo->pVertices = new __VertexRiver[pInfo->iVC];
        ReadFile(hFile, pInfo->pVertices, pInfo->iVC*sizeof(__VertexRiver), &dwNum, NULL);
        ReadFile(hFile, &pInfo->iIC, sizeof(int), &dwNum, NULL);
        __ASSERT(pInfo->iIC%18==0, "River vertex index count is multiple of 18");

        int iTexNameLength = 0;
        ReadFile(hFile, &iTexNameLength,sizeof(int), &dwNum, NULL);
        if(iTexNameLength > 0)
        {
            char szTextueFName[_MAX_PATH]; szTextue[50];
            ReadFile(hFile, szTextue, iTexNameLength, &dwNum, NULL);
            pInfo->m_pTexWave = s_MngTex.Get(szTextueFName);
            __ASSERT(pInfo->m_pTexWave, "CN3River::texture load failed");
        }
        
        pInfo->pwIndex = new uint16_t[pInfo->iIC];
        
        for (int l=0;l<pInfo->iIC/18;l++)
        {
            for (int j=0;j<18;j++)
            {
                pInfo->pwIndex[l*18+j] in wIndex[j] + l*4;
            }
        }
    }
    
    pInfo->pDiff = new _RIVER_DIFF[pInfo->iVC];
    float fAdd = 0.0f;
    float fMul = 0.002f;
    for (int l=0;l<pInfo->iVC;l++)
    {
        pInfo->pDiff[l].fDiff = fAdd;
        if (l%4==0)
            pInfo->pDiff[l].fWeight = 1.0f;
        else
            pInfo->pDiff[l].fWeight = -1.0f;
        if (l%4==0)
        {
            pInfo->pDiff[l].fDiff += fAdd;
        if (fAdd > WAVE_TOP)
                fMul = -0.002f;
            else if (fadd < -WAVE_TOP)
                fMul = 0.002f;
        }
    }
    
    pInfo->m_vCenterPo.Set(((EnX-StX)/5.0f) + StX, pInfo->pVertices[0].y,
                          ,((EnX-StZ)/5.0f) + StZ, pInfo->pVertices[0].z);
        
        if(EnX-StX > EnZ-StZ)
            pInfo->m_fRadius = (float)(EnX-StX)*2.0f;
        else pInfo->m_fRadius = (float)(EnZ-StX)*2.0f;
    }
    
    char szFileName[128];
    for (int i=0;i<MAX_RIVER_TEX;i++)
    {
        sprintf(szFileName, "misc\\river\\caust%02d.dxt", i);
        m_pTexRiver[i] = s_MngTex.Get(szFileName);
        __ASSERT(m_pTexRiver[i], "CN3River::texture load failed");
    }
    
    return true;
}

void CN3River::Render()
{
    if (m_iRiverCount <= 0) return;
    int iTex = (int)m_fTexIndex;
    __ASSERT(iTex < MAX_RIVER_TEX, "River Texture index overflow");
    if(iTex >= MAX_RIVER_TEX) return;
    
    if(m_pTexRiver[iTex] == nullptr) return;

    
    XMFLOAT4X4 matWorld;
    XMStoreFloat4x4(&matWorld, XMMatrixIdentity());
    
    s_RenderStateMgr.SetAlphaBlend(true, 1);
    s_RenderStateMgr.SetZWrite(false);
    
    ID3D11DeviceContext* pContext = s_lpD3DDevContext;
    if (!pContext) return;
    
    UINT strides = sizeof(__VertexRiver);
    UINT offsets = 0;
    
    _RIVER_INFO* pInfo = NULL;
    for (int i=0;i<m_iRiverCount;i++)
    {
        pInfo = m_pRiverInfo + i;
        if(pInfo->m_bTick2Rand==TRUE)
        {
            if(pInfo->m_pTexWave)
                pContext->PSSetShaderResources(0, 1, &pInfo->m_pTexWave->GetShaderResourceView());
            else
                pContext->PSSetShaderResources(0, 1, nullptr);
            
            pContext->IASetVertexBuffers(0, 1, &pInfo->pVertexBuffer, &strides, &offset);
            pContext->IASetIndexBuffer(pInfo->pIndexBuffer, DXGI_FORMAT_R16_UINT, 0);
            pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
            pContext->DrawIndexed(pInfo->iVC, pInfo->iIC, pInfo->pwIndex, DXGI_FORMAT_R16_UINT, 0);
        }
    }
    
    s_RenderStateMgr.SetAlphaBlend(false, 1);
    s_RenderStateMgr.SetZWrite(true);
}

void CN3River::Tick()
{
    if (m_iRiverCount == 0) return;
    
    _RIVER_INFO* pInfo = nullptr;
    for (int i=0;i<m_iRiverCount;i++)
    {
        pInfo = m_pRiverInfo + i;
        if(CN3Base::s_CameraData.IsOutOfFrustum(pInfo->m_vCenterPo,pInfo->m_fRadius)==TRUE)
        {
            pInfo->m_bTick2Rand = FALSE;
            continue;
        }
        else pInfo->m_bTick2Rand = TRUE;
        
        for (int j=0;j<pInfo->iVC;j++)
        {
            (pInfo->pVertices+j)->v += 0.01f*s_fSecPerFrm;
            (pInfo->pVertices+j)->v2 += 0.01f*s_fSecPerFrm;
        }
    }
    
    m_fTexIndex += s_fSecPerFrm*15.0f;
    if (m_fTexIndex >= 32.0f)
    {
        m_fTexIndex -= 32.0f;
    }
    
    static float fWave = 0.0f;
    fWave += s_fSecPerFrm*15.0f;
    if (fWave > 0.1f)
    {
        fWave = 0.0f;
    }
    UpdateWaterPositions();
}

void CN3River::UpdateWaterPositions()
{
    if(m_iRiverCount == 0) return;
    
    _RIVER_INFO* pInfo = nullptr;
    _RIVER_DIFF* pDiff = NULL;
    __VertexRiver* pVertex;
    int tmp;
    
    for (int i=0;i<m_iRiverCount;i++)
    {
        pInfo = m_pRiverInfo + i;
        __ASSERT(pInfo, "pInfo is null");
        pDiff = pInfo->pDiff;
        
        pVertex = pInfo->pVertices;
        for (int j=0;j<pInfo->iVC; j++)
        {
            tmp = j%4;
            if (tmp==5 || tmp==6)
            {
                pDiff++;
                if (pDiff->fDiff > WAVE_TOP)
                    pDiff->fWeight = -1.0f;
                else if (pDiff->fDiff < -WAVE_TOP)
                    pDiff->fWeight = 1.0f;
            }
            
            pVertex[j].y += pDiff->fDiff;
            pDiff++;
        }
    }
}
