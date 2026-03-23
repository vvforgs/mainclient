#include "StdAfxBase.h"
#include "N3GERain.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3GERain::CN3GERain()
{
	m_dwEffectType = GETYPE_RAIN;
	CN3GERain::Release();
}

CN3GERain::~CN3GERain()
{
	CN3GERain::Release();
}

void CN3GERain::Release()
{
	m_fWidth = m_fHeight = m_fRainLength = 0.0f;
	m_vVelocity.Set(0,0,0);
	CN3GlobalEffect::Release();
}

void CN3GERain::Tick()
{
	if (m_bActive == FALSE || m_iVC <= 0 || m_pVB == nullptr) return;

	CN3GlobalEffect::Tick();

	int iCount = m_iVC/2;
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

	__VertexXyzColor* pVertices;
	HRESULT hr = m_pVB->Map(0, D3D11_MAP_WRITE_DISCARD, 0, (void**)&pVertices);
	if (FAILED(hr))
		return;

	__Vector3 vN = m_vVelocity;	vN.Normalize();
	__Vector3 vAdd = m_vVelocity*s_fSecPerFrm;
	__Vector3 vAddLength = vN*m_fRainLength;

	const float fHalfWidth = m_fWidth/2.0f;
	const float fHalfHeight = m_fHeight/2.0f;
	const float fCurY = s_CameraData.vEye.y;

	for (i=0; i<iActiveCount; ++i)
	{
		__VertexXyzColor* pVTail = pVertices+i*2+0;
		__VertexXyzColor* pVHead = pVertices+i*2+1;
		pVTail->x += vAdd.x;	pVTail->y += vAdd.y;	pVTail->z += vAdd.z;

		float fDiff = pVTail->y - (fCurY-fHalfHeight);
		if (fDiff < 0)
		{
			pVTail->y -= (((int)(fDiff/m_fHeight)-1)*m_fHeight);
			pVTail->x = m_fWidth*(rand()%10000-5000)/10000.f;
			pVTail->z = m_fWidth*(rand()%10000-5000)/10000.f;
		}
		else
		{
			fDiff = pVTail->y - (fCurY+fHalfHeight);
			if (fDiff > 0)
				pVTail->y -= ((int)(fDiff/m_fHeight)+1)*m_fHeight;
			fDiff = pVTail->x - fHalfWidth;
			if (fDiff > 0) pVTail->x -= ((int)(fDiff/m_fWidth)+1)*m_fWidth;
			fDiff = pVTail->x + fHalfWidth;
			if (fDiff < 0) pVTail->x -= ((int)(fDiff/m_fWidth)-1)*m_fWidth;
			fDiff = pVTail->z - fHalfWidth;
			if (fDiff >  0) pVTail->z -= ((int)(fDiff/m_fWidth)+1)*m_fWidth;
			fDiff = pVTail->z + fHalfWidth;
			if (fDiff < 0) pVTail->z -= ((int)(fDiff/m_fWidth)-1)*m_fWidth;
		}
		pVHead->x = pVTail->x + vAddLength.x;
		pVHead->y = pVTail->y + vAddLength.y;
		pVHead->z = pVTail->z + vAddLength.z;
	}
	m_pVB->Unmap();
}

void CN3GERain::Render(__Vector3& vPos)
{
	if (m_bActive == FALSE || m_iVC <= 0 || m_pVB == nullptr) return;
	
	CN3GlobalEffect::Render(vPos);
	
	int iCount = m_iVC / 2;
	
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

	ID3D11ShaderResourceView* pNullSRV = nullptr;
	s_pd3dDeviceContext->PSSetShaderResources(0, 1, &pNullSRV);

	UINT stride = sizeof(__VertexXyzColor);
	UINT offset = 0;
	s_pd3dDeviceContext->IASetVertexBuffers(0, 1, &m_pVB, &stride, &offset);
	s_pd3dDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST);
	s_pd3dDeviceContext->Draw(iActiveCount * 2, 0);

	s_RenderStateMgr.SetBlendState("Default");
}

void CN3GERain::Create(float fDensity, 
					   float fWidth,
					   float fHeight, 
					   float fRainLength, 
					   const __Vector3& vVelocity,
					   float fTimeToFade)
{
	if(nullptr == s_pd3dDevice) return;

	Release();

	CN3GlobalEffect::FadeSet(fTimeToFade, true);

	m_fFadeTime = fTimeToFade;
	m_fFadeTimeCur = 0;

	float fVolume = fWidth*fWidth*fHeight;
	__ASSERT(fVolume > 0, "Rain volume is less than 0");
	if(fVolume <= 0) return;

	m_fWidth = fWidth;	m_fHeight = fHeight;	m_fRainLength = fRainLength;
	m_vVelocity = vVelocity;
	int iRainCount = (int)(fVolume*fDensity);

	m_iVC = iRainCount*2;

	D3D11_BUFFER_DESC bd;
	ZeroMemory(&bd, sizeof(bd));
	bd.Usage = D3D11_USAGE_DYNAMIC;
	bd.ByteWidth = m_iVC * sizeof(__VertexXyzColor);
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	HRESULT hr = s_lpD3DDev->CreateBuffer(&bd, nullptr, &m_pVB);
	if (FAILED(hr)) return;

	__VertexXyzColor* pVertices;
	hr = m_pVB->Map(0, D3D11_MAP_WRITE_DISCARD, 0, (void**)&pVertices);
	if (FAILED(hr)) return;

	const uint32_t dwColorA = 0x00bfbfbf;
	const uint32_t dwColorB = 0x80bfbfbf;
	int i;
	__Vector3 vN = vVelocity; vN.Normalize();
	__Vector3 vAdd = vN*fRainLength;
	for (i=0; i<iRainCount; ++i)
	{
		pVertices[i*2+0].Set(	fWidth*(rand()%10000-5000)/10000.f,
								fHeight*(rand()%10000-5000)/10000.f,
								fWidth*(rand()%10000-5000)/10000.f,
								dwColorA);
		pVertices[i*2+1].Set(	pVertices[i*2+0].x + vAdd.x, pVertices[i*2+0].y + vAdd.y, pVertices[i*2+0].z + vAdd.z,
								dwColorB);
	}
	m_pVB->Unmap();
}
