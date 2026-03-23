#include "StdAfxBase.h"
#include "N3AlphaPrimitiveManager.h"
#include "N3Base.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3AlphaPrimitiveManager::CN3AlphaPrimitiveManager()
{
	m_nToDrawCount = 0;
}

CN3AlphaPrimitiveManager::~CN3AlphaPrimitiveManager()
{
}

void CN3AlphaPrimitiveManager::Render()
{
	if(m_nToDrawCount <= 0) return;
	
	static __AlphaPrimitive* pBuffs[MAX_ALPHAPRIMITIVE_BUFFER];
	for(int i = 0; i < m_nToDrawCount; i++) pBuffs[i] = &(m_Buffers[i]);
	qsort(pBuffs, m_nToDrawCount, 4, SortByCameraDistance);

	ID3D11DeviceContext* pContext = CN3Base::s_pd3dDeviceContext.Get();
	if (!pContext) return;

	CN3Base::s_RenderStateMgr.SetBlendState("AlphaBlend");

	for(int i = 0; i < m_nToDrawCount; i++)
	{
		__AlphaPrimitive* pPrim = pBuffs[i];
		
		if(pPrim->nRenderFlags & RF_NOTUSEFOG)
		{
		}
		
		if(pPrim->nRenderFlags & RF_DOUBLESIDED)
		{
			CN3Base::s_RenderStateMgr.SetRasterizerState("NoCull");
		}
		
		if(pPrim->nRenderFlags & RF_NOTUSELIGHT)
		{
		}
		
		if(pPrim->nRenderFlags & RF_NOTZWRITE)
		{
			CN3Base::s_RenderStateMgr.SetDepthStencilState("NoDepthWrite");
		}
		
		if(pPrim->nRenderFlags & RF_NOTZBUFFER)
		{
		}
		
		if(pPrim->nRenderFlags & RF_POINTSAMPLING)
		{
		}
		
		if(pPrim->nRenderFlags & RF_UV_CLAMP)
		{
		}

		if(pPrim->pTextureSRV)
		{
			pContext->PSSetShaderResources(0, 1, &pPrim->pTextureSRV);
		}

		if(pPrim->pVertices && pPrim->nPrimitiveCount > 0)
		{
			pContext->IASetPrimitiveTopology(pPrim->ePrimitiveType);
		}

#ifdef _DEBUG
		CN3Base::s_RenderInfo.nAlpha_Polygon += pPrim->nPrimitiveCount / 3;
#endif
	}
		
	m_nToDrawCount = 0;

	CN3Base::s_RenderStateMgr.SetBlendState("Default");
	CN3Base::s_RenderStateMgr.SetRasterizerState("Default");
	CN3Base::s_RenderStateMgr.SetDepthStencilState("Default");
}

__AlphaPrimitive* CN3AlphaPrimitiveManager::Add()
{
	if(m_nToDrawCount >= MAX_ALPHAPRIMITIVE_BUFFER) return NULL;
	m_nToDrawCount++;
	return &(m_Buffers[m_nToDrawCount-1]);
}

int CN3AlphaPrimitiveManager::SortByCameraDistance(const void *pArg1, const void *pArg2)
{
	__AlphaPrimitive *pObj1 = *((__AlphaPrimitive**)pArg1);
	__AlphaPrimitive *pObj2 = *((__AlphaPrimitive**)pArg2);

	if(pObj1->fCameraDistance > pObj2->fCameraDistance) return -1;
	else if(pObj1->fCameraDistance < pObj2->fCameraDistance) return 1;
	else return 0;
}
