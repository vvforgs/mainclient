#include "StdAfxBase.h"
#include "N3Sun.h"
#include "N3Texture.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3Sun::CN3Sun()
{
	memset(m_Parts, 0, sizeof(__SunPart)*NUM_SUNPART);
	int i;
	for(i=0; i<NUM_SUNPART; ++i)
	{
		m_Parts[i].Color.ChangeColor(0xffffffff);
	}
	m_fCurRadian = 0.0f;
}

CN3Sun::~CN3Sun()
{
	int i;
	for(i=0; i<NUM_SUNPART; ++i)
	{
		__SunPart* pSP = m_Parts+i;
		s_MngTex.Delete(&(pSP->pTex));
	}
}

void CN3Sun::Release()
{
	CN3Base::Release();

	memset(m_Parts, 0, sizeof(__SunPart) * NUM_SUNPART);
	int i;
	for(i=0; i<NUM_SUNPART; ++i)
	{
		s_MngTex.Delete(&m_Parts[i].pTex);
		m_Parts[i].Color.ChangeColor(0xffffffff);
	}

	m_fCurRadian = 0.0f;
}

void CN3Sun::Render(__Matrix44& matView, __Matrix44& matProj)
{
	__Matrix44 matWorld;
	XMStoreFloat4x4(&matWorld, XMMatrixRotationZ(m_fCurRadian));

	__Matrix44 matFinal;
	XMMATRIX mWorld = XMLoadFloat4x4(&matWorld);
	XMMATRIX mView = XMLoadFloat4x4(&matView);
	XMMATRIX mProj = XMLoadFloat4x4(&matProj);
	XMMATRIX mFinal = XMMatrixMultiply(mWorld, mView);
	mFinal = XMMatrixMultiply(mFinal, mProj);
	XMStoreFloat4x4(&matFinal, mFinal);

	__Vector3 vSun;	vSun.Set(5, 0, 0);
	XMVECTOR vSunVec = XMLoadFloat3((XMFLOAT3*)&vSun);
	XMVECTOR vOut = XMVector3Transform(vSunVec, mFinal);

	float w = XMVectorGetW(vOut);
	float rhw = 1.0f / w;
	float z = XMVectorGetZ(vOut) * rhw;
	if (z < 0.0f || z > 1.0f) return;

	int Width = s_CameraData.vp.Width;
	int Height = s_CameraData.vp.Height;
	int X = s_CameraData.vp.X;
	int Y = s_CameraData.vp.Y;

	float x = XMVectorGetX(vOut) * rhw;
	float y = XMVectorGetY(vOut) * rhw;

	float screenX = (float)X + int((x + 1)*Width*0.5f);
	float screenY = (float)Y + int((-y + 1)*Height*0.5f);

	s_RenderStateMgr.SetAlphaBlend(true);
	s_RenderStateMgr.SetZEnable(false);

	RECT rcSun[NUM_SUNPART];
	RECT rcScreen;	SetRect(&rcScreen, X, Y, X+Width, Y+Width);

	for (int i=0; i<NUM_SUNPART; ++i)
	{
		__SunPart* pSP = &(m_Parts[i]);

		float iWTmp = (Width * pSP->Delta.GetCurDelta())/2;
		SetRect(&(rcSun[i]), (int)(screenX - iWTmp), (int)(screenY - iWTmp), (int)(screenX + iWTmp), (int)(screenY + iWTmp));

		if ( rcSun[i].right < rcScreen.left ||
			rcSun[i].bottom < rcScreen.top ||
			rcSun[i].left > rcScreen.right ||
			rcSun[i].top > rcScreen.bottom) continue;

		pSP->pVertices[0].x = (float)rcSun[i].left;		pSP->pVertices[0].y = (float)rcSun[i].top;
		pSP->pVertices[1].x = (float)rcSun[i].right;	pSP->pVertices[1].y = (float)rcSun[i].top;
		pSP->pVertices[2].x = (float)rcSun[i].right;	pSP->pVertices[2].y = (float)rcSun[i].bottom;
		pSP->pVertices[3].x = (float)rcSun[i].left;		pSP->pVertices[3].y = (float)rcSun[i].bottom;

		ID3D11ShaderResourceView* pSRV = nullptr;
		if(pSP->pTex) pSRV = pSP->pTex->GetSRV();
		s_RenderStateMgr.SetTexture(0, pSRV);

		uint32_t stride = sizeof(__VertexTransformed);
		uint32_t offset = 0;

		D3D11_BUFFER_DESC bd = {};
		bd.Usage = D3D11_USAGE_DYNAMIC;
		bd.ByteWidth = sizeof(pSP->pVertices);
		bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
		bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

		ID3D11Buffer* pVB = nullptr;
		HRESULT hr = s_lpD3DDev->CreateBuffer(&bd, nullptr, &pVB);
		if (SUCCEEDED(hr) && pVB)
		{
			D3D11_MAPPED_SUBRESOURCE mapped;
			if (SUCCEEDED(s_lpD3DDevCtx->Map(pVB, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
			{
				memcpy(mapped.pData, pSP->pVertices, sizeof(pSP->pVertices));
				s_lpD3DDevCtx->Unmap(pVB, 0);
			}
			s_lpD3DDevCtx->IASetVertexBuffers(0, 1, &pVB, &stride, &offset);
			s_lpD3DDevCtx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLEFAN);
			s_lpD3DDevCtx->Draw(4, 0);
			pVB->Release();
		}
	}
}

void CN3Sun::Tick()
{
	int i;
	for(i=0; i<NUM_SUNPART; ++i)
	{
		m_Parts[i].Color.Tick();
		m_Parts[i].Delta.Tick();
		__VertexTransformed* pV = m_Parts[i].pVertices;
		pV[0].color = pV[1].color = pV[2].color = pV[3].color = m_Parts[i].Color.GetCurColor();
	}
}

void CN3Sun::Init(const std::string* pszFNs)
{
	Release();

	const float fZ = 0.9f;
	const float rhw = 1.0f;
	const D3DCOLOR color = 0xffffffff;
	for(int i=0; i<NUM_SUNPART; ++i)
	{
		m_Parts[i].pTex = s_MngTex.Get(pszFNs[i]);

		m_Parts[i].pVertices[0].Set( 0, 0, fZ, rhw, color, 0.0f, 0.0f);
		m_Parts[i].pVertices[1].Set( 0, 0, fZ, rhw, color, 1.0f, 0.0f);
		m_Parts[i].pVertices[2].Set( 0, 0, fZ, rhw, color, 1.0f, 1.0f);
		m_Parts[i].pVertices[3].Set( 0, 0, fZ, rhw, color, 0.0f, 1.0f);
	}

	m_Parts[SUNPART_SUN].Delta.ChangeDelta(0.1f);
	m_Parts[SUNPART_GLOW].Delta.ChangeDelta(0.25f);
	m_Parts[SUNPART_FLARE].Delta.ChangeDelta(0.13f);
}
