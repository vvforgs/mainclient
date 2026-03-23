// N3EngTool.cpp: implementation of the CN3EngTool class.
//
//////////////////////////////////////////////////////////////////////
#include "StdAfxBase.h"
#include "N3Light.h"
#include "N3EngTool.h"
#include "N3Texture.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3EngTool::CN3EngTool()
{
	int i = 0;
	for(i = -10; i < 10; i++)
	{
		m_VAxis[ 0 + i + 10].Set(i * 500.0f, 0, 0, 0xffff0000);
		m_VAxis[20 + i + 10].Set(0, i * 500.0f, 0, 0xff00ff00);
		m_VAxis[40 + i + 10].Set(0, 0, i * 500.0f, 0xff0000ff);
	}

	m_VDir[0].Set(10, 0, 0, 0xffff0000);
	m_VDir[1].Set(7, 3, 0, 0xffff0000);

	m_VDir[2].Set(0, 10, 0, 0xff00ff00);
	m_VDir[3].Set(0, 7, -3, 0xff00ff00);

	m_VDir[4].Set(0, 0, 10, 0xff0000ff);
	m_VDir[5].Set(0, 3, 7, 0xff0000ff);
	
	m_pVGrids = NULL;
	m_nGridLineCount = 0;
}

CN3EngTool::~CN3EngTool()
{
	delete [] m_pVGrids; m_pVGrids = NULL;
}

void CN3EngTool::RenderGrid(const __Matrix44& mtxWorld)
{
	DWORD dwFog = s_RenderStateMgr->GetFogEnable();
	DWORD dwAlpha = s_RenderStateMgr->GetAlphaBlendEnable();
	DWORD dwLight = s_RenderStateMgr->GetLighting();
	
	if(dwFog) s_RenderStateMgr->SetFogEnable(FALSE);
	if(dwAlpha) s_RenderStateMgr->SetAlphaBlendEnable(FALSE);
	if(dwLight) s_RenderStateMgr->SetLighting(FALSE);

	s_RenderStateMgr->SetWorldMatrix(mtxWorld);
	s_RenderStateMgr->SetTexture(0, nullptr);

	if(m_pVGrids)
	{
		s_RenderStateMgr->DrawPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_LINELIST, m_nGridLineCount, m_pVGrids, sizeof(__VertexColor));
	}

	if(dwFog) s_RenderStateMgr->SetFogEnable(dwFog);
	if(dwAlpha) s_RenderStateMgr->SetAlphaBlendEnable(dwAlpha);
	if(dwLight) s_RenderStateMgr->SetLighting(dwLight);
}

void CN3EngTool::RenderAxis(bool bShowDir)
{
	DWORD dwFog = s_RenderStateMgr->GetFogEnable();
	DWORD dwAlpha = s_RenderStateMgr->GetAlphaBlendEnable();
	DWORD dwLight = s_RenderStateMgr->GetLighting();
	
	if(dwFog) s_RenderStateMgr->SetFogEnable(FALSE);
	if(dwAlpha) s_RenderStateMgr->SetAlphaBlendEnable(FALSE);
	s_RenderStateMgr->SetBlendState(D3D11_BLEND_ONE, D3D11_BLEND_ONE);

	if(dwLight) s_RenderStateMgr->SetLighting(FALSE);

	static __Matrix44 stm;
	stm.Identity();

	s_RenderStateMgr->SetWorldMatrix(stm);
	s_RenderStateMgr->SetTexture(0, nullptr);

	s_RenderStateMgr->DrawPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP, 19, &m_VAxis[0], sizeof(__VertexColor));
	s_RenderStateMgr->DrawPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP, 19, &m_VAxis[20], sizeof(__VertexColor));
	s_RenderStateMgr->DrawPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP, 19, &m_VAxis[40], sizeof(__VertexColor));

	if(bShowDir) s_RenderStateMgr->DrawPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_LINELIST, 3, &m_VDir[0], sizeof(__VertexColor));

	if(dwFog) s_RenderStateMgr->SetFogEnable(dwFog);
	if(dwAlpha) s_RenderStateMgr->SetAlphaBlendEnable(dwAlpha);
	if(dwLight) s_RenderStateMgr->SetLighting(dwLight);
}

void CN3EngTool::RenderTexturePreview(CN3Texture *pTex, HWND hWndDiffuse, RECT* pRCSrc)
{
	if(hWndDiffuse == NULL) return;
	
	if(pTex == NULL)
	{
		RECT rcPreview;
		::GetClientRect(hWndDiffuse, &rcPreview);

		int nW = rcPreview.right - rcPreview.left;
		int nH = rcPreview.bottom - rcPreview.top;

		float fRatioDest = (float)nW / (float)nH;
		
		if(fRatioDest > 1.0f)
		{
			int nDec = (nW - nH) / 2;
			rcPreview.left += nDec;
			rcPreview.right -= nDec;
		}
		else if(fRatioDest < 1.0f)
		{
			int nDec = (nH - nW) / 2;
			rcPreview.top += nDec;
			rcPreview.bottom -= nDec;
		}

		float fU_Left = 0.0f, fV_Top = 0.0f, fU_Right = 1.0f, fV_Bottom = 1.0f;
	
		m_VPreview[0].Set((float)rcPreview.left, (float)rcPreview.top, 0.5f, 1.0f, 0xff000000, fU_Left, fV_Top);
		m_VPreview[1].Set((float)rcPreview.right, (float)rcPreview.top, 0.5f, 1.0f, 0xff000000, fU_Right, fV_Top);
		m_VPreview[2].Set((float)rcPreview.right, (float)rcPreview.bottom, 0.5f, 1.0f, 0xff000000, fU_Right, fV_Bottom);
		m_VPreview[3] = m_VPreview[0];
		m_VPreview[4] = m_VPreview[2];
		m_VPreview[5].Set((float)rcPreview.left, (float)rcPreview.bottom, 0.5f, 1.0f, 0xff000000, fU_Left, fV_Bottom);

		s_RenderStateMgr->SetTexture(0, nullptr);
		s_RenderStateMgr->DrawPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST, 2, &m_VPreview, sizeof(__VertexTransformed));
		return;
	}
	
	RECT rcPreview;
	::GetClientRect(hWndDiffuse, &rcPreview);

	int nW = rcPreview.right - rcPreview.left;
	int nH = rcPreview.bottom - rcPreview.top;

	if(pTex->GetSRV() != nullptr)
	{
		RECT rcTex = rcPreview;
		float fRatioDest = (float)nW / (float)nH;
		float fRatioSrc = (float)(pTex->Width()) / (float)(pTex->Height());

		if(fRatioDest > 1.0f)
		{
			int nDec = (nW - nH) / 2;
			rcTex.left += nDec;
			rcTex.right -= nDec;
		}
		else if(fRatioDest < 1.0f)
		{
			int nDec = (nH - nW) / 2;
			rcTex.top += nDec;
			rcTex.bottom -= nDec;
		}

		float fU_Left = 0.0f, fV_Top = 0.0f, fU_Right = 1.0f, fV_Bottom = 1.0f;
		if(pRCSrc)
		{
			float fW = (float)(pTex->Width());
			float fH = (float)(pTex->Height());

			fU_Left = pRCSrc->left / fW;
			fV_Top = pRCSrc->top / fH;
			fU_Right = pRCSrc->right / fW;
			fV_Bottom = pRCSrc->bottom / fH;
		}

		m_VPreview[0].Set((float)rcTex.left, (float)rcTex.top, 0.5f, 1.0f, 0xffffffff, fU_Left, fV_Top);
		m_VPreview[1].Set((float)rcTex.right, (float)rcTex.top, 0.5f, 1.0f, 0xffffffff, fU_Right, fV_Top);
		m_VPreview[2].Set((float)rcTex.right, (float)rcTex.bottom, 0.5f, 1.0f, 0xffffffff, fU_Right, fV_Bottom);
		m_VPreview[3] = m_VPreview[0];
		m_VPreview[4] = m_VPreview[2];
		m_VPreview[5].Set((float)rcTex.left, (float)rcTex.bottom, 0.5f, 1.0f, 0xffffffff, fU_Left, fV_Bottom);

		DWORD dwFog = s_RenderStateMgr->GetFogEnable();
		DWORD dwAlpha = s_RenderStateMgr->GetAlphaBlendEnable();
		DWORD dwLight = s_RenderStateMgr->GetLighting();

		if(	pTex->PixelFormat() != DXGI_FORMAT_BC1_UNORM && 
			pTex->PixelFormat() != DXGI_FORMAT_B8G8R8X8_UNORM )
		{
			s_RenderStateMgr->SetAlphaBlendEnable(TRUE);
			s_RenderStateMgr->SetBlendState(D3D11_BLEND_SRC_ALPHA, D3D11_BLEND_INV_SRC_ALPHA);
		}
		s_RenderStateMgr->SetFogEnable(FALSE);
		s_RenderStateMgr->SetLighting(FALSE);

		s_RenderStateMgr->SetTexture(0, pTex->GetSRV());
		s_RenderStateMgr->DrawPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST, 2, &m_VPreview, sizeof(__VertexTransformed));

		s_RenderStateMgr->SetAlphaBlendEnable(dwAlpha);
		s_RenderStateMgr->SetFogEnable(dwFog);
		s_RenderStateMgr->SetLighting(dwLight);
	}
}

void CN3EngTool::GridCreate(int nWidth, int nHeight)
{
	if(nWidth <= 0 || nHeight <= 0) return;

	delete [] m_pVGrids;
	m_nGridLineCount = (nWidth+1) + (nHeight+1);
	m_pVGrids = new __VertexColor[m_nGridLineCount * 2];

	D3DCOLOR GridColor = 0xff808080;
	int xx = nWidth/2, zz = nHeight/2;
	int nSeq = 0;
	for(int x = -xx; x <= xx; x++)
	{
		m_pVGrids[nSeq++].Set((float)x, 0, (float) zz, GridColor);
		m_pVGrids[nSeq++].Set((float)x, 0, (float)-zz, GridColor);
	}
	for(int z = -zz; z <= zz; z++)
	{
		m_pVGrids[nSeq++].Set((float) xx, 0, (float)z, GridColor);
		m_pVGrids[nSeq++].Set((float)-xx, 0, (float)z, GridColor);
	}
}
