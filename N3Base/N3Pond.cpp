#include "StdAfxBase.h"
#include "N3Pond.h"
#include "N3Texture.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

#define ATISQRT	4.94974747f

CN3Pond::CN3Pond()
{
	m_iPondMeshNum = 0;
	m_pCPondMesh=NULL;
	m_pfMaxVtx=NULL;

	memset(m_pTexPond, 0, sizeof(m_pTexPond));
}

CN3Pond::~CN3Pond()
{
	Release();
}

void CN3Pond::Release()
{
	if(m_iPondMeshNum>0)
	{
		if(m_pCPondMesh!=NULL)
		{
			delete []m_pCPondMesh;
			m_pCPondMesh=NULL;
		}
		m_iPondMeshNum=0;
	}

	if(m_iMaxVtxNum>0)
	{
		if(m_pfMaxVtx)
		{
			delete [] m_pfMaxVtx;
			m_pfMaxVtx = NULL;
		}
	
		m_iMaxVtxNum=0;
	}

	for(int i = 0; i < MAX_POND_TEX; i++)
		s_MngTex.Delete(&(m_pTexPond[i]));

	m_fTexIndex = 0.0f;
}

bool CN3Pond::Load(HANDLE hFile)
{
	Release();

	DWORD dwNum;

	ReadFile(hFile, &m_iPondMeshNum, sizeof(int), &dwNum, NULL);
	if(true) {m_iPondMeshNum=0;return true;}

	m_pCPondMesh = new CPongMesh [m_iPondMeshNum];

	CPongMesh* ptmpPondMesh;
	for (int i=0;i<m_iPondMeshNum;i++)
	{
		ptmpPondMesh = &m_pCPondMesh[i];

		int iVC;
		ReadFile(hFile, &iVC, sizeof(iVC), &dwNum, NULL);
		ptmpPondMesh->m_iVC = iVC;
		ptmpPondMesh->m_bTick2Rand = FALSE;
		if(iVC<=0) 
		{
			ptmpPondMesh->m_pVertices=NULL;
			continue;
		}

		int iWidthVertex;
		ReadFile(hFile, &iWidthVertex, sizeof(iWidthVertex), &dwNum, NULL);
		ptmpPondMesh->m_iWidthVtx = iWidthVertex;
		ptmpPondMesh->m_iHeightVtx = iVC/iWidthVertex;

		int iTexNameLength = 0;
		ReadFile(hFile, &iTexNameLength,sizeof(int),&dwNum,NULL);
		if(iTexNameLength>0)
		{
			char szTextueFName[_MAX_PATH],szTextue[50];
			ReadFile(hFile, szTextue, iTexNameLength, &dwNum, NULL);
			szTextue[iTexNameLength] = NULL;
			sprintf(szTextueFName,"misc\\river\\%s",szTextue);

			ptmpPondMesh->m_pTexWave = s_MngTex.Get(szTextueFName);
			__ASSERT(ptmpPondMesh->m_pTexWave, "CN3Pond::texture load failed");
		}		

		ptmpPondMesh->m_pVertices = new __VertexPond[iVC];
		ReadFile(hFile,ptmpPondMesh->m_pVertices,iVC*sizeof(__VertexPond),&dwNum,NULL);
		ptmpPondMesh->m_pVertices[0].y += 0.2f;
		ptmpPondMesh->m_pVertices[iWidthVertex].y += 0.2f;
		ptmpPondMesh->m_pfMaxHeight = ptmpPondMesh->m_pVertices[0].y += 0.3f;

		ptmpPondMesh->m_pfVelocityArray = new float[iVC];
		memset(ptmpPondMesh->m_pfVelocityArray,0,sizeof(float)*iVC);

		
		int iIC;
		ReadFile(hFile, &iIC, sizeof(iIC), &dwNum, NULL);
		ptmpPondMesh->m_iIC = iIC;
		ptmpPondMesh->m_wpIndex = new uint16_t [iVC*6];

		int j,k;
		int iWidth = iWidthVertex,iHeight = iVC/iWidthVertex;
		int x=0,y=iWidth;
		uint16_t* indexPtr = ptmpPondMesh->m_wpIndex;
		iWidth--;

		__VertexPond* ptVtx = ptmpPondMesh->m_pVertices;
		float StX,EnX,StZ,EnZ;
		StX = ptVtx[0].x,EnX = ptVtx[iWidth].x;
		StZ = ptVtx[0].z,EnZ = ptVtx[iHeight].z;
		for (j=0; j<iHeight; j++)
		{
			for (k=0; k<iWidth; k++)
			{
				indexPtr[0] = x;
				indexPtr[1] = x+1;
				indexPtr[2] = y;
				indexPtr[3] = y;
				indexPtr[4] = x+1;
				indexPtr[5] = y+1;

				indexPtr += 6;
				x++;
				y++;

				if(StX>ptVtx->x) StX = ptVtx->x;
				if(EnX<ptVtx->x) EnX = ptVtx->x;
				if(StZ>ptVtx->z) StZ = ptVtx->z;
				if(EnZ<ptVtx->z) EnZ = ptVtx->z;
				ptVtx++;
			}
			x++;
			y++;
		}


		float fmin,fmax,fmaxcal,fmincal;
		if(ptmpPondMesh->m_pfMaxHeight>0.0f)
		{
			fmax = ptmpPondMesh->m_pfMaxHeight*0.04f;
			fmin = -fmax;
			fmaxcal = fmax*ATISQRT;
			fmincal = -fmaxcal;
		}
		else if(ptmpPondMesh->m_pfMaxHeight<0.0f)
		{
			fmin = ptmpPondMesh->m_pfMaxHeight*0.04f;
			fmax = -fmin;
			fmincal = fmin*ATISQRT;
			fmaxcal = -fmincal;
		}
		else
		{
			fmax = 0.04f;
			fmin = -fmax;
			fmaxcal = fmax*ATISQRT;
			fmincal = -fmaxcal;
		}

		ptmpPondMesh->m_fmin = fmin;
		ptmpPondMesh->m_fmax = fmax;
		ptmpPondMesh->m_fmaxcal = fmaxcal;
		ptmpPondMesh->m_fmincal = fmincal;

		ptmpPondMesh->m_vCenterPo.Set(((EnX-StX)/2.0f) + StX
									 ,ptmpPondMesh->m_pVertices[1].y
									 ,((EnZ-StZ)/2.0f) + StZ);
		if(EnX-StX > EnZ-StZ)
			ptmpPondMesh->m_fRadius = EnX-StX;
		else ptmpPondMesh->m_fRadius = EnZ-StZ;


		ptmpPondMesh->m_bTick2Rand = TRUE;

		if(m_iMaxVtxNum<iVC) m_iMaxVtxNum=iVC;
	}	

	m_pfMaxVtx = new float [m_iMaxVtxNum];
	m_iMaxVtxNum *= sizeof(float);

#ifdef _DEBUG
	for(int x=0;x<2000;x++) UpdateWaterPositions();
#endif

	if(m_iPondMeshNum<=0) return false;

	char szFileName[30];
	for (int i=0;i<MAX_POND_TEX;i++)
	{
		sprintf(szFileName, "misc\\river\\caust%02d.dxt", i);
		m_pTexPond[i] = CN3Base::s_MngTex.Get(szFileName);
		__ASSERT(m_pTexPond[i], "CN3Pond::texture load failed");
	}

	return true;
}

void CN3Pond::Tick()
{
	if(m_iPondMeshNum==0) return;

	float frame;

	m_fTexIndex += s_fSecPerFrm*15.0f;
	if (m_fTexIndex >= 32.0f)
	{
		m_fTexIndex -= 32.0f;
	}

	if ( CN3Base::s_fFrmPerSec < 0.1f ) return;
	
	if ( 30.0f <= CN3Base::s_fFrmPerSec )
	{
		static float ftemp = 0.0f;
		frame = (30.0f / CN3Base::s_fFrmPerSec)*1.2f;
		ftemp += frame;
		if ( ftemp > 1.0f )
		{
			UpdateWaterPositions();
			ftemp -= 1.0f;
		}
	}
	else 
	{
		static float ftemp = 0.0f;
		frame = (30.0f / CN3Base::s_fFrmPerSec)*1.2f;
		ftemp   += frame;
		int i    = (int)ftemp;
		float j  = ftemp - (float)i;

		for ( int k = 0; k < i; k++ )
		{
			UpdateWaterPositions();
		}
		ftemp = j;
	}
}

void CN3Pond::Render()
{
	if(m_iPondMeshNum <= 0) return;

	int iTex = (int)m_fTexIndex;
	__ASSERT(iTex < MAX_POND_TEX, "Pond Texture index overflow..");
	if(iTex >= MAX_POND_TEX || NULL == m_pTexPond[iTex]) return;

	s_RenderStateMgr.SetBlendState("AlphaBlend");

	ID3D11ShaderResourceView* pSRV = m_pTexPond[iTex]->GetShaderResourceView();
	s_pd3dDeviceContext->PSSetShaderResources(0, 1, &pSRV);

	for(int i=0;i<m_iPondMeshNum;i++)
	{
		if(m_pCPondMesh[i].m_bTick2Rand)
		{
			if(m_pCPondMesh[i].m_pTexWave)
			{
				ID3D11ShaderResourceView* pWaveSRV = m_pCPondMesh[i].m_pTexWave->GetShaderResourceView();
				s_pd3dDeviceContext->PSSetShaderResources(1, 1, &pWaveSRV);
			}
			else
			{
				ID3D11ShaderResourceView* pNullSRV = nullptr;
				s_pd3dDeviceContext->PSSetShaderResources(1, 1, &pNullSRV);
			}

			s_pd3dDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		}
	}

	s_RenderStateMgr.SetBlendState("Default");
}

void CN3Pond::UpdateWaterPositions()
{
	CPongMesh* pPondMesh;

	int	x, y,n,m;
	float d;
	__VertexPond* pVtx,*ptmpVtx,*ptmpVtxSub,*ptmpVtxPlus;
	float* pForceArray,*ptmpForceArray,*ptmpFArrSub,*ptmpFArrPlus;

	float max,min,mincal,maxcal;

	for(int i=0;i<m_iPondMeshNum;i++)
	{
		pPondMesh = &m_pCPondMesh[i];

		if(CN3Base::s_CameraData.IsOutOfFrustum(pPondMesh->m_vCenterPo,pPondMesh->m_fRadius)==TRUE)
		{
			pPondMesh->m_bTick2Rand = FALSE;
			continue;
		}
		else pPondMesh->m_bTick2Rand = TRUE;

		m = pPondMesh->m_iWidthVtx;
		n = pPondMesh->m_iHeightVtx;
		max = pPondMesh->m_fmax;
		min = pPondMesh->m_fmin;
		maxcal = pPondMesh->m_fmaxcal;
		mincal = pPondMesh->m_fmincal;

		memset(m_pfMaxVtx, 0, m_iMaxVtxNum);

		pVtx = pPondMesh->m_pVertices;
		pForceArray = m_pfMaxVtx;
		
		for (x=1; x<n-1; x++)
		{
			ptmpFArrSub = pForceArray;
			pForceArray += m;
			ptmpForceArray = pForceArray;
			ptmpFArrPlus = ptmpForceArray+m;

			ptmpVtxSub = pVtx;
			pVtx += m;
			ptmpVtx = pVtx;
			ptmpVtxPlus = ptmpVtx+m;

			for (y=1; y<m-1; y++) 
			{
				ptmpForceArray++,ptmpFArrPlus++,ptmpFArrSub++;
				ptmpVtx++,ptmpVtxPlus++,ptmpVtxSub++;

				d = ptmpVtx->y - (ptmpVtx-1)->y;
				 if ( d < min ) d = min;	if ( d > max ) d = max;
				 *ptmpForceArray	-= d;
				 *(ptmpForceArray-1)+= d;

				 d = ptmpVtx->y - ptmpVtxSub->y;
				 if ( d < min ) d = min;	if ( d > max ) d = max;
				 *ptmpForceArray	-= d;
				 *ptmpFArrSub		+= d;

				 d = ptmpVtx->y - (ptmpVtx+1)->y;
				 if ( d < min ) d = min;	if ( d > max ) d = max;
				 *ptmpForceArray	-= d;
				 *(ptmpForceArray+1)+= d;

				 d = ptmpVtx->y - ptmpVtxPlus->y;
				 if ( d < min ) d = min;	if ( d > max ) d = max;
				 *ptmpForceArray	-= d;
				 *ptmpFArrPlus		+= d;

				 d = (ptmpVtx->y - (ptmpVtxPlus+1)->y)*ATISQRT;
				 if ( d < mincal ) d = mincal;	if ( d > maxcal ) d = maxcal;
				 *ptmpForceArray	-= d;
				 *(ptmpFArrPlus+1)	+= d;

				 d = (ptmpVtx->y - (ptmpVtxSub-1)->y)*ATISQRT;
				 if ( d < mincal ) d = mincal;	if ( d > maxcal ) d = maxcal;
				 *ptmpForceArray	-= d;
				 *(ptmpFArrSub-1)	+= d;

				 d = (ptmpVtx->y - (ptmpVtxPlus-1)->y)*ATISQRT;
				 if ( d < mincal ) d = mincal;	if ( d > maxcal ) d = maxcal;
				 *ptmpForceArray	-= d;
				 *(ptmpFArrPlus-1)	+= d;

				 d = (ptmpVtx->y - (ptmpVtxSub+1)->y)*ATISQRT;
				 if ( d < mincal ) d = mincal;	if ( d > maxcal ) d = maxcal;
				 *ptmpForceArray	-= d;
				 *(ptmpFArrSub+1)	+= d;
			}
		}

		ptmpForceArray = pPondMesh->m_pfVelocityArray;
		pForceArray = m_pfMaxVtx;
		pVtx = pPondMesh->m_pVertices;
		for (x=0; x<pPondMesh->m_iVC; x++)
		{
			(*ptmpForceArray) += (*pForceArray)*0.001f;
			
			pVtx->y += (*ptmpForceArray);
			if(pVtx->y > pPondMesh->m_pfMaxHeight)
				pVtx->y = pPondMesh->m_pfMaxHeight;

			pForceArray++,pVtx++,ptmpForceArray++;
		}
	}
}
