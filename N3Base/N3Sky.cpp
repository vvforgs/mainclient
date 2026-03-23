#include "StdAfxBase.h"
#include "N3Sky.h"
#include "N3PMesh.h"
#include "N3PMeshInstance.h"
#include "N3Texture.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3Sky::CN3Sky()
{
	m_SkyColor.ChangeColor(0xFF5284DE);
	m_FogColor.ChangeColor(0xFFB5C6DE);
}

CN3Sky::~CN3Sky()
{
}

void CN3Sky::Release()
{
	CN3Base::Release();
	m_SkyColor.ChangeColor(0xFF5284DE);
	m_FogColor.ChangeColor(0xFFB5C6DE);
}

void CN3Sky::Tick()
{
	m_SkyColor.Tick();
	m_FogColor.Tick();

	D3DCOLOR FogColor = m_FogColor.GetCurColor();
	for (int i = 0; i < 4; ++i)
	{
		m_vFronts[i].color = (m_vFronts[i].color & 0xff000000) | (FogColor & 0x00ffffff);
		m_Bottom[i].color  = FogColor;
	}
}

void CN3Sky::Render()
{
	__Matrix44 matWorld;
	__Vector3 vEye = s_CameraData.vEye;
	__Vector3 vAt = s_CameraData.vAt;
	__Vector3 vDir = vEye - vAt;
	if (0.0f == vDir.x) matWorld.Identity();
	else if( vDir.x > 0.0f ) matWorld.RotationY(-atanf(vDir.z/vDir.x) - (XM_PI * 0.5f));
	else  matWorld.RotationY(-atanf(vDir.z/vDir.x) + (XM_PI * 0.5f));

	s_RenderStateMgr.SetWorldMatrix(matWorld);

	uint32_t stride = sizeof(__VertexXyzColor);
	uint32_t offset = 0;

	ID3D11Buffer* pVB = nullptr;
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DYNAMIC;
	bd.ByteWidth = sizeof(m_Bottom);
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	HRESULT hr = s_lpD3DDev->CreateBuffer(&bd, nullptr, &pVB);
	if (SUCCEEDED(hr) && pVB)
	{
		D3D11_MAPPED_SUBRESOURCE mapped;
		if (SUCCEEDED(s_lpD3DDevCtx->Map(pVB, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
		{
			memcpy(mapped.pData, m_Bottom, sizeof(m_Bottom));
			s_lpD3DDevCtx->Unmap(pVB, 0);
		}
		s_lpD3DDevCtx->IASetVertexBuffers(0, 1, &pVB, &stride, &offset);
		s_lpD3DDevCtx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLEFAN);
		s_lpD3DDevCtx->Draw(4, 0);
		pVB->Release();
	}

	ID3D11Buffer* pVB2 = nullptr;
	bd.ByteWidth = sizeof(m_vFronts);
	hr = s_lpD3DDev->CreateBuffer(&bd, nullptr, &pVB2);
	if (SUCCEEDED(hr) && pVB2)
	{
		D3D11_MAPPED_SUBRESOURCE mapped;
		if (SUCCEEDED(s_lpD3DDevCtx->Map(pVB2, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
		{
			memcpy(mapped.pData, m_vFronts, sizeof(m_vFronts));
			s_lpD3DDevCtx->Unmap(pVB2, 0);
		}
		s_lpD3DDevCtx->IASetVertexBuffers(0, 1, &pVB2, &stride, &offset);
		s_lpD3DDevCtx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLEFAN);
		s_lpD3DDevCtx->Draw(4, 0);
		pVB2->Release();
	}
}

void CN3Sky::Init()
{
	Release();

	const float fWidth        = 3.5f;
	const float fTopY         = 0.5f;
	const float fBottomY      = 0.1f;
	const float fDistance     = 1.5f;
	const float fBottomOffset = -5.0f;
	const D3DCOLOR color      = m_FogColor.GetCurColor();

	m_vFronts[0].Set(  fWidth, fTopY        , fDistance, 0x00ffffff & color);
	m_vFronts[1].Set(  fWidth, fBottomY     , fDistance, color);
	m_vFronts[2].Set( -fWidth, fBottomY     , fDistance, color);
	m_vFronts[3].Set( -fWidth, fTopY        , fDistance, 0x00ffffff & color);

	m_Bottom[0].Set(   fWidth, fBottomY     , fDistance, color);
	m_Bottom[1].Set(   fWidth, fBottomOffset, fDistance, color);
	m_Bottom[2].Set(  -fWidth, fBottomOffset, fDistance, color);
	m_Bottom[3].Set(  -fWidth, fBottomY     , fDistance, color);
}
