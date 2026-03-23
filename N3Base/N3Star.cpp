#include "StdAfxBase.h"
#include "N3Star.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3Star::CN3Star()
{
	m_iCurNumStar = 0;
	m_iNextNumStar = 0;
	m_fAddTime = 0;
}

CN3Star::~CN3Star()
{
}

void CN3Star::Release()
{
	CN3Base::Release();
	m_iCurNumStar = 0;
	m_iNextNumStar = 0;
	m_fAddTime = 0;
}

void CN3Star::Tick()
{
	static float fSec = 0.0f;
	if (0.0f == m_fAddTime) return;

	fSec += s_fSecPerFrm;
	if (fSec > m_fAddTime)
	{
		int iCount = (int)(fSec/m_fAddTime);
		fSec -= m_fAddTime*iCount;
		if (m_bIncrease)
		{
			m_iCurNumStar += iCount;
			if (m_iCurNumStar>=m_iNextNumStar)
			{
				m_iCurNumStar = m_iNextNumStar;
				m_fAddTime = 0.0f;
				fSec = 0.0f;
			}
		}
		else
		{
			m_iCurNumStar -= iCount;
			if (m_iCurNumStar<=m_iNextNumStar)
			{
				m_iCurNumStar = m_iNextNumStar;
				m_fAddTime = 0.0f;
				fSec = 0.0f;
			}
		}
	}
}

void CN3Star::Render()
{
	if (0 == m_iCurNumStar) return;

	__Matrix44 matWorld;
	XMStoreFloat4x4(&matWorld, XMMatrixIdentity());
	s_RenderStateMgr.SetWorldMatrix(matWorld);

	s_RenderStateMgr.SetTexture(0, nullptr);
	s_RenderStateMgr.SetLighting(false);

	uint32_t stride = sizeof(__VertexXyzColor);
	uint32_t offset = 0;

	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DYNAMIC;
	bd.ByteWidth = sizeof(__VertexXyzColor) * m_iCurNumStar;
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	ID3D11Buffer* pVB = nullptr;
	HRESULT hr = s_lpD3DDev->CreateBuffer(&bd, nullptr, &pVB);
	if (SUCCEEDED(hr) && pVB)
	{
		D3D11_MAPPED_SUBRESOURCE mapped;
		if (SUCCEEDED(s_lpD3DDevCtx->Map(pVB, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
		{
			memcpy(mapped.pData, m_Stars, sizeof(__VertexXyzColor) * m_iCurNumStar);
			s_lpD3DDevCtx->Unmap(pVB, 0);
		}
		s_lpD3DDevCtx->IASetVertexBuffers(0, 1, &pVB, &stride, &offset);
		s_lpD3DDevCtx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_POINTLIST);
		s_lpD3DDevCtx->Draw(m_iCurNumStar, 0);
		pVB->Release();
	}
}

void CN3Star::Init()
{
	Release();

	int i;
	uint8_t alpha = 0xff;
	uint8_t alpha_min = 0x80;
	uint8_t alpha_max = 0xff;
	float fInc = ((float)(alpha_max - alpha_min))/MAX_STAR;
	for (i=0; i<MAX_STAR; ++i)
	{
		float fX = ((float)(rand()%10000))/1000.f - 5.0f;
		float fY = ((float)(rand()%10000))/1000.f - 2.0f;
		float fZ = ((float)(rand()%10000))/1000.f - 5.0f;

		while ( (fX*fX + fY*fY + fZ*fZ) < 2.0f*2.0f )
		{
			fX = ((float)(rand()%10000))/1000.f - 5.0f;
			fY = ((float)(rand()%10000))/1000.f - 2.0f;
			fZ = ((float)(rand()%10000))/1000.f - 5.0f;
		}

		alpha = alpha_max - (uint8_t)(fInc*i);
		m_Stars[i].Set(fX, fY, fZ, (alpha<<24)|0x00ffffff);
	}
	m_iCurNumStar = 0;
}

void CN3Star::SetStar(int iNum, float fSec)
{
	if (iNum>MAX_STAR) iNum = MAX_STAR;
	else if (iNum<0) iNum = 0;
	m_iNextNumStar = iNum;
	if (0.0f>=fSec)
	{
		m_iCurNumStar = iNum;
		m_fAddTime = 0;
		return;
	}

	int iDiff = m_iNextNumStar - m_iCurNumStar;
	if (0 == iDiff) return;
	else if (iDiff>0)
	{
		m_bIncrease = TRUE;
		m_fAddTime = fSec/iDiff;
	}
	else
	{
		m_bIncrease = FALSE;
		m_fAddTime = fSec/(-iDiff);
	}
}
