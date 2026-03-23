#include "StdAfxBase.h"
#include "N3GESnow.h"
#include "N3Texture.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3GESnow::CN3GESnow()
{
	m_pTex = nullptr;
	m_pSnowParticle = nullptr;
	CN3GESnow::Release();
}

CN3GESnow::~CN3GESnow()
{
	CN3GESnow::Release();
}

void CN3GESnow::Release()
{
	m_fWidth = m_fHeight = 0.0f;
	m_vVelocity.Set(0,0,0);
	s_MngTex.Delete(&m_pTex);
	if (m_pSnowParticle) {delete [] m_pSnowParticle; m_pSnowParticle = nullptr;}
	CN3GlobalEffect::Release();
}

void CN3GESnow::Tick()
{
	if (m_bActive == FALSE || m_iVC <= 0 || m_pVB == nullptr) return;
	CN3GlobalEffect::Tick();

	int iCount = m_iVC/3;
	int iActiveCount = iCount;
	if(m_iFadeMode > 0)
	{
		if(m_fFadeTime > 0 && m_fFadeTimeCur < m_fFadeTime)
		{
			iActiveCount = (int)(iCount * m_fFadeTimeCur / m_fFadeTime);
			if(iActiveCount > iCount) iActiveCount = iCount;
			else if(iActiveCount < 0) iActiveCount = 0;
		}
	}
	else if(m_iFadeMode < 0)
	{
		if(m_fFadeTime > 0 && m_fFadeTimeCur < m_fFadeTime)
		{
			iActiveCount = (int)(iCount * (1.0f - m_fFadeTimeCur / m_fFadeTime));
			if(iActiveCount > iCount) iActiveCount = iCount;
			else if(iActiveCount < 0) iActiveCount = 0;
		}
	}
	if(iActiveCount <= 0) return;

	int i;
	__VertexXyzT1* pVertices;
	HRESULT hr = m_pVB->Map(0, D3D11_MAP_WRITE_DISCARD, 0, (void**)&pVertices);
	if (FAILED(hr))
		return;

	__Vector3	vN = m_vVelocity;	vN.Normalize();
	__Vector3	vAdd = m_vVelocity*s_fSecPerFrm;
	float		fAddRadian = XM_PI*s_fSecPerFrm*0.1f;

	const float fHalfWidth = m_fWidth/2.0f;
	const float fHalfHeight = m_fHeight/2.0f;
	const float fCurY = s_CameraData.vEye.y;

	static const float sqrt3 = sqrtf(3.0f);

	for (i=0; i<iActiveCount; ++i)
	{
		__VertexXyzT1* pV1 = pVertices+i*3+0;
		__VertexXyzT1* pV2 = pVertices+i*3+1;
		__VertexXyzT1* pV3 = pVertices+i*3+2;

		__SnowParticle* pParticle = m_pSnowParticle + i;
		pParticle->vPos += vAdd;

		float fDiff = pParticle->vPos.y - (fCurY-fHalfHeight);
		if (fDiff < 0)
		{
			pParticle->vPos.y -= (((int)(fDiff/m_fHeight)-1)*m_fHeight);
			pParticle->vPos.x = m_fWidth*(rand()%10000-5000)/10000.f;
			pParticle->vPos.z = m_fWidth*(rand()%10000-5000)/10000.f;

			pParticle->fRadius = (rand()%10000)/10000.f;
			pParticle->fRadian = 2*XM_PI*((rand()%10000)/10000.f);

			float		fRadian = XM_PI*((rand()%10000)/10000.f);
			pParticle->vOffset1.Set(0, sqrt3*m_fSnowSize/3.f, 0);
			pParticle->vOffset2.Set(cosf(fRadian)*m_fSnowSize/2, -sqrt3*m_fSnowSize/6.f, sinf(fRadian)*m_fSnowSize/2);
			pParticle->vOffset3.Set(-cosf(fRadian)*m_fSnowSize/2, -sqrt3*m_fSnowSize/6.f, -sinf(fRadian)*m_fSnowSize/2);
		}
		else
		{
			fDiff = pParticle->vPos.y - (fCurY+fHalfHeight);
			if (fDiff > 0)
				pParticle->vPos.y -= ((int)(fDiff/m_fHeight)+1)*m_fHeight;
			fDiff = pParticle->vPos.x - fHalfWidth;
			if (fDiff > 0) pParticle->vPos.x -= ((int)(fDiff/m_fWidth)+1)*m_fWidth;
			fDiff = pParticle->vPos.x + fHalfWidth;
			if (fDiff < 0) pParticle->vPos.x -= ((int)(fDiff/m_fWidth)-1)*m_fWidth;
			fDiff = pParticle->vPos.z - fHalfWidth;
			if (fDiff >  0) pParticle->vPos.z -= ((int)(fDiff/m_fWidth)+1)*m_fWidth;
			fDiff = pParticle->vPos.z + fHalfWidth;
			if (fDiff < 0) pParticle->vPos.z -= ((int)(fDiff/m_fWidth)-1)*m_fWidth;
		}
		pParticle->fRadian += fAddRadian;
		__Vector3 vPos;	vPos.Set(cosf(pParticle->fRadian), 0, sinf(pParticle->fRadian));
		vPos += pParticle->vPos;
		
		pV1->x = vPos.x + pParticle->vOffset1.x;	pV1->y = vPos.y + pParticle->vOffset1.y;	pV1->z = vPos.z + pParticle->vOffset1.z;
		pV2->x = vPos.x + pParticle->vOffset2.x;	pV2->y = vPos.y + pParticle->vOffset2.y;	pV2->z = vPos.z + pParticle->vOffset2.z;
		pV3->x = vPos.x + pParticle->vOffset3.x;	pV3->y = vPos.y + pParticle->vOffset3.y;	pV3->z = vPos.z + pParticle->vOffset3.z;
	}
	m_pVB->Unmap();
}

void CN3GESnow::Render(__Vector3& vPos)
{
	if (m_bActive == FALSE || m_iVC <= 0 || m_pVB == nullptr) return;
	
	CN3GlobalEffect::Render(vPos);

	int iCount = m_iVC / 3;
	int iActiveCount = iCount;
	if(m_iFadeMode > 0)
	{
		if(m_fFadeTime > 0 && m_fFadeTimeCur < m_fFadeTime)
		{
			iActiveCount = (int)(iCount * m_fFadeTimeCur / m_fFadeTime);
			if(iActiveCount > iCount) iActiveCount = iCount;
			else if(iActiveCount < 0) iActiveCount = 0;
		}
	}
	else if(m_iFadeMode < 0)
	{
		if(m_fFadeTime > 0 && m_fFadeTimeCur < m_fFadeTime)
		{
			iActiveCount = (int)(iCount * (1.0f - m_fFadeTimeCur / m_fFadeTime));
			if(iActiveCount > iCount) iActiveCount = iCount;
			else if(iActiveCount < 0) iActiveCount = 0;
		}
	}
	if(iActiveCount <= 0) return;

	s_RenderStateMgr.SetBlendState("AlphaBlend");
	s_RenderStateMgr.SetRasterizerState("NoCull");

	__ASSERT(m_pTex, "Texture pointer is nullptr!");
	ID3D11ShaderResourceView* pSRV = m_pTex->GetSRV();
	s_pd3dDeviceContext->PSSetShaderResources(0, 1, &pSRV);

	UINT stride = sizeof(__VertexXyzT1);
	UINT offset = 0;
	s_pd3dDeviceContext->IASetVertexBuffers(0, 1, &m_pVB, &stride, &offset);
	s_pd3dDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	s_pd3dDeviceContext->Draw(iActiveCount * 3, 0);

	s_RenderStateMgr.SetBlendState("Default");
	s_RenderStateMgr.SetRasterizerState("Default");
}

void CN3GESnow::Create(float fDensity, float fWidth, float fHeight, float fSnowSize, const __Vector3& vVelocity, float fTimeToFade)
{
	if(nullptr == s_pd3dDevice) return;

	Release();

	CN3GlobalEffect::FadeSet(fTimeToFade, true);

	m_fWidth = fWidth;	m_fHeight = fHeight;	m_fSnowSize = fSnowSize;
	m_vVelocity = vVelocity;
	float fVolume = m_fWidth*m_fWidth*fHeight;
	__ASSERT(fVolume>0, "Snow volume is less than 0");
	int iSnowCount = (int)(fVolume*fDensity);

	__ASSERT(s_pd3dDevice, "D3D Device pointer is nullptr!");
	m_iVC = iSnowCount*3;

	D3D11_BUFFER_DESC bd;
	ZeroMemory(&bd, sizeof(bd));
	bd.Usage = D3D11_USAGE_DYNAMIC;
	bd.ByteWidth = m_iVC * sizeof(__VertexXyzT1);
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	HRESULT hr = s_lpD3DDev->CreateBuffer(&bd, nullptr, &m_pVB);
	if (FAILED(hr)) return;

	__VertexXyzT1* pVertices;
	hr = m_pVB->Map(0, D3D11_MAP_WRITE_DISCARD, 0, (void**)&pVertices);
	if (FAILED(hr)) return;

	m_pSnowParticle = new __SnowParticle[iSnowCount];

	const float sqrt3 = sqrtf(3.0f);
	int i;
	for (i=0; i<iSnowCount; ++i)
	{
		m_pSnowParticle[i].vPos.Set(fWidth*(rand()%10000-5000)/10000.f,
									fHeight*(rand()%10000-5000)/10000.f,
									fWidth*(rand()%10000-5000)/10000.f);
		m_pSnowParticle[i].fRadius = (rand()%10000)/10000.f;
		m_pSnowParticle[i].fRadian = 2*XM_PI*((rand()%10000)/10000.f);

		float		fRadian = XM_PI*((rand()%10000)/10000.f);

		m_pSnowParticle[i].vOffset1.Set(0, fSnowSize/2.f, 0);
		m_pSnowParticle[i].vOffset2.Set(cosf(fRadian)*fSnowSize/2.f, -fSnowSize/2.f, sinf(fRadian)*fSnowSize/2.f);
		m_pSnowParticle[i].vOffset3.Set(-cosf(fRadian)*fSnowSize/2.f, -fSnowSize/2.f, -sinf(fRadian)*fSnowSize/2.f);

		__VertexXyzT1* pV1 = pVertices + i*3,	*pV2 = pVertices + i*3+1,	*pV3 = pVertices + i*3+2;

		pV1->tu = 0.5f;	pV1->tv = 0.0f;
		pV2->tu = 1.0f;	pV2->tv = 1.0f;
		pV3->tu = 0.0f;	pV3->tv = 1.0f;
	}

	m_pVB->Unmap();
	m_pTex = s_MngTex.Get("Misc\\Snow.DXT", TRUE);
}
