#include "StdAfxBase.h"
#include "N3River2.h"
#include "N3Texture.h"

#define WAVE_TOP		0.02f
#define WAVE_STEP		0.001f

CN3River2::CN3River2()
{
	m_fTexIndex = 0.0f;
	m_pRiverInfo = nullptr;
	m_iRiverCount = 0;
}

CN3River2::~CN3River2()
{
	if (m_pRiverInfo)
		delete[] m_pRiverInfo, m_pRiverInfo = nullptr;
}

bool CN3River2::Load(HANDLE hFile)
{
	DWORD dwNum;
	uint16_t wIndex[18] = {4,0,1,4,1,5,5,1,2,5,2,6,6,2,3,6,3,7};

	ReadFile(hFile, &m_iRiverCount, sizeof(m_iRiverCount), &dwNum, NULL);
	if (m_iRiverCount == 0) return true;
	
	m_pRiverInfo = new _RIVER_INFO[m_iRiverCount];

	_RIVER_INFO* pInfo = nullptr;
	for (int i=0;i<m_iRiverCount;i++)
	{
		pInfo = m_pRiverInfo+i;
		ReadFile(hFile, &pInfo->iVC, sizeof(int), &dwNum, NULL);
		__ASSERT(pInfo->iVC, "CN3River2 : nVertexCount is zero!!");
		__ASSERT(pInfo->iVC%4==0, "RiverVertex is a multiple of 4");

		pInfo->pVertices = new __VertexRiver[pInfo->iVC];
		ReadFile(hFile, pInfo->pVertices, pInfo->iVC*sizeof(__VertexRiver), &dwNum, NULL);
		ReadFile(hFile, &pInfo->iIC, sizeof(int), &dwNum, NULL);
		__ASSERT(pInfo->iIC%18==0, "River-Vertex-Index is a multiple of 18");

		pInfo->pwIndex = new uint16_t[pInfo->iIC];		
		for (int l=0;l<pInfo->iIC/18;l++)
		{
			for (int j=0;j<18;j++)
			{
				pInfo->pwIndex[l*18+j] = wIndex[j] + l*4;
			}
		}

		pInfo->pDiff = new _RIVER_DIFF[pInfo->iVC];
		float fAdd = 0.0f;
		float fMul = 0.002f;
		for (int l=0;l<pInfo->iVC;l++)
		{
			pInfo->pDiff[l].fDiff = fAdd;
			if (l%2==0)
				pInfo->pDiff[l].fWeight = 1.0f;
			else
				pInfo->pDiff[l].fWeight = -1.0f;
			if (l%4==0)
			{
				fAdd += fMul;
				if (fAdd > WAVE_TOP)
					fMul = -0.002f;
				else if (fAdd < -WAVE_TOP)
					fMul = 0.002f;
			}
		}

		int j,k;
		__VertexRiver* ptVtx = pInfo->pVertices;
		float StX,EnX,StZ,EnZ;
		StX = ptVtx[0].x, EnX = ptVtx[4].x;
		StZ = ptVtx[0].z, EnZ = ptVtx[pInfo->iVC/4].z;
		for (j=0; j<pInfo->iVC/4; j++)
		{
			for (k=0; k<4; k++)
			{
				if(StX>ptVtx->x) StX = ptVtx->x;
				if(EnX<ptVtx->x) EnX = ptVtx->x;
				if(StZ>ptVtx->z) StZ = ptVtx->z;
				if(EnZ<ptVtx->z) EnZ = ptVtx->z;
				ptVtx++;
			}
		}

		pInfo->m_vCenterPo.Set(((EnX-StX)/2.0f) + StX, pInfo->pVertices[0].y, ((EnZ-StZ)/2.0f) + StZ);

		if(EnX-StX > EnZ-StZ)
			pInfo->m_fRadius = (float)(EnX-StX)*2.0f;
		else pInfo->m_fRadius = (float)(EnZ-StZ)*2.0f;

		CreateBuffers(pInfo);
	}

	return true;
}

bool CN3River2::CreateBuffers(_RIVER_INFO* pInfo)
{
	if (!pInfo || !s_lpD3DDev) return false;

	D3D11_BUFFER_DESC bd;
	ZeroMemory(&bd, sizeof(bd));
	bd.Usage = D3D11_USAGE_DYNAMIC;
	bd.ByteWidth = sizeof(__VertexRiver) * pInfo->iVC;
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	D3D11_SUBRESOURCE_DATA initData;
	ZeroMemory(&initData, sizeof(initData));
	initData.pSysMem = pInfo->pVertices;

	HRESULT hr = s_lpD3DDev->CreateBuffer(&bd, &initData, pInfo->VertexBuffer.GetAddressOf());
	if (FAILED(hr)) return false;

	ZeroMemory(&bd, sizeof(bd));
	bd.Usage = D3D11_USAGE_IMMUTABLE;
	bd.ByteWidth = sizeof(uint16_t) * pInfo->iIC;
	bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
	bd.CPUAccessFlags = 0;

	initData.pSysMem = pInfo->pwIndex;

	hr = s_lpD3DDev->CreateBuffer(&bd, &initData, pInfo->IndexBuffer.GetAddressOf());
	if (FAILED(hr)) return false;

	return true;
}

void CN3River2::Render()
{
	if (m_iRiverCount == 0) return;

	int iTex = (int)m_fTexIndex;
	__ASSERT(iTex < MAX_RIVER_TEX, "River Texture index overflow..");
	if (iTex >= MAX_RIVER_TEX) return;

	if (!m_pTexRiverSRV[iTex]) return;

	XMFLOAT4X4 matWorld;
	XMStoreFloat4x4(&matWorld, XMMatrixIdentity());

	s_RenderStateMgr.SetAlphaBlend(true);
	s_RenderStateMgr.SetZWrite(false);

	ID3D11DeviceContext* pContext = s_lpD3DDevContext;
	if (!pContext) return;

	pContext->PSSetShaderResources(0, 1, &m_pTexRiverSRV[iTex]);
	if (m_pTexWaveSRV)
		pContext->PSSetShaderResources(1, 1, &m_pTexWaveSRV);
	else
	{
		ID3D11ShaderResourceView* pNullSRV = nullptr;
		pContext->PSSetShaderResources(1, 1, &pNullSRV);
	}

	UINT strides = sizeof(__VertexRiver);
	UINT offsets = 0;

	_RIVER_INFO* pInfo = nullptr;
	for (int i=0;i<m_iRiverCount;i++)
	{
		pInfo = m_pRiverInfo + i;
		if (pInfo->m_bTick2Rand)
		{
			pContext->IASetVertexBuffers(0, 1, pInfo->VertexBuffer.GetAddressOf(), &strides, &offsets);
			pContext->IASetIndexBuffer(pInfo->IndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);
			pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
			pContext->DrawIndexed(pInfo->iIC, 0, 0);
		}
	}

	ID3D11ShaderResourceView* pNullSRV[2] = { nullptr, nullptr };
	pContext->PSSetShaderResources(0, 2, pNullSRV);

	s_RenderStateMgr.SetAlphaBlend(false);
	s_RenderStateMgr.SetZWrite(true);
}

void CN3River2::Tick()
{
	if (m_iRiverCount == 0) return;

	_RIVER_INFO* pInfo = nullptr;
	for (int i=0;i<m_iRiverCount;i++)
	{
		pInfo = m_pRiverInfo+i;
		if (CN3Base::s_CameraData.IsOutOfFrustum(pInfo->m_vCenterPo, pInfo->m_fRadius))
		{
			pInfo->m_bTick2Rand = false;
			continue;
		}
		else pInfo->m_bTick2Rand = true;

		for (int j=0;j<pInfo->iVC;j++)
		{
			(pInfo->pVertices+j)->v += 0.01f*s_fSecPerFrm;
			(pInfo->pVertices+j)->v2 += 0.01f*s_fSecPerFrm;
		}

		UpdateVertexBuffer(pInfo);
	}

	m_fTexIndex += s_fSecPerFrm*15.0f;
	if (m_fTexIndex >= 32.0f)
	{
		m_fTexIndex -= 32.0f;
	}

	static float fWave = 0.0f;
	fWave += s_fSecPerFrm;
	if (fWave > 0.1f)
	{
		fWave = 0.0f;
		UpdateWaterPositions();
	}
}

void CN3River2::Init(const std::string& TexPath)
{
	if (m_iRiverCount == 0) return;

	char szFileName[_MAX_PATH];
	for (int i=0;i<MAX_RIVER_TEX;i++)
	{
		sprintf(szFileName, "misc\\river\\caust%02d.dxt", i);
		CN3Texture* pTex = s_MngTex.Get(szFileName);
		__ASSERT(pTex, "CN3River2::texture load failed");
		if (pTex)
			m_pTexRiverSRV[i] = pTex->GetShaderResourceView();
	}

	CN3Texture* pTexWave = s_MngTex.Get(TexPath);
	__ASSERT(pTexWave, "CN3River2::texture load failed");
	if (pTexWave)
		m_pTexWaveSRV = pTexWave->GetShaderResourceView();
}

void CN3River2::UpdateWaterPositions()
{
	if (m_iRiverCount == 0) return;

	_RIVER_INFO* pInfo = nullptr;
	_RIVER_DIFF* pDiff = nullptr;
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
			if (tmp==0 || tmp==3)	
			{
				pDiff++;
				continue;
			}

			pDiff->fDiff += WAVE_STEP*pDiff->fWeight;
			if (pDiff->fDiff > WAVE_TOP)
				pDiff->fWeight = -1.0f;
			else if (pDiff->fDiff < -WAVE_TOP)
				pDiff->fWeight = 1.0f;

			pVertex[j].y += pDiff->fDiff;
			pDiff++;
		}
	}
}

void CN3River2::UpdateVertexBuffer(_RIVER_INFO* pInfo)
{
	if (!pInfo || !pInfo->VertexBuffer || !s_lpD3DDevContext) return;

	D3D11_MAPPED_SUBRESOURCE mapped;
	HRESULT hr = s_lpD3DDevContext->Map(pInfo->VertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
	if (SUCCEEDED(hr))
	{
		memcpy(mapped.pData, pInfo->pVertices, sizeof(__VertexRiver) * pInfo->iVC);
		s_lpD3DDevContext->Unmap(pInfo->VertexBuffer.Get(), 0);
	}
}
