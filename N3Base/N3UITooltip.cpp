#include "StdAfxBase.h"
#include "N3UITooltip.h"
#include "N3UIString.h"
#include "N3UIStatic.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3UITooltip::CN3UITooltip()
{
	m_eType = UI_TYPE_TOOLTIP;

	m_fHoverTime = 0.0f;
	m_bVisible = false;
	m_bSetText = false;
	ZeroMemory(&m_ptCursor, sizeof(m_ptCursor));
}

CN3UITooltip::~CN3UITooltip()
{
}

void CN3UITooltip::Release()
{
	CN3UIBase::Release();
	m_fHoverTime = 0.0f;
	m_bVisible = false;
	m_bSetText = false;
	ZeroMemory(&m_ptCursor, sizeof(m_ptCursor));
}

void CN3UITooltip::Render()
{
	if(!m_bVisible || !m_bSetText) return;
	if (NULL == m_pImageBkGnd)
	{
		struct TooltipVertex
		{
			XMFLOAT3 Position;
			XMFLOAT4 Color;
		};

		TooltipVertex pVB[8];
		static const XMFLOAT4 BkColor = XMFLOAT4(0.0f, 0.0f, 0.0f, 0.5f);
		static const XMFLOAT4 BorderColorOut = XMFLOAT4(0.5f, 0.5f, 0.5f, 1.0f);
		static const XMFLOAT4 BorderColorIn = XMFLOAT4(0.75f, 0.75f, 0.75f, 1.0f);

		pVB[0].Position = XMFLOAT3((float)m_rcRegion.left, (float)m_rcRegion.top, UI_DEFAULT_Z);
		pVB[0].Color = BkColor;
		pVB[1].Position = XMFLOAT3((float)m_rcRegion.right, (float)m_rcRegion.top, UI_DEFAULT_Z);
		pVB[1].Color = BkColor;
		pVB[2].Position = XMFLOAT3((float)m_rcRegion.right, (float)m_rcRegion.bottom, UI_DEFAULT_Z);
		pVB[2].Color = BkColor;
		pVB[3].Position = XMFLOAT3((float)m_rcRegion.left, (float)m_rcRegion.bottom, UI_DEFAULT_Z);
		pVB[3].Color = BkColor;
		pVB[4].Position = XMFLOAT3((float)m_rcRegion.left+1, (float)m_rcRegion.top+1, UI_DEFAULT_Z);
		pVB[4].Color = BorderColorIn;
		pVB[5].Position = XMFLOAT3((float)m_rcRegion.right-1, (float)m_rcRegion.top+1, UI_DEFAULT_Z);
		pVB[5].Color = BorderColorIn;
		pVB[6].Position = XMFLOAT3((float)m_rcRegion.right-1, (float)m_rcRegion.bottom-1, UI_DEFAULT_Z);
		pVB[6].Color = BorderColorIn;
		pVB[7].Position = XMFLOAT3((float)m_rcRegion.left+1, (float)m_rcRegion.bottom-1, UI_DEFAULT_Z);
		pVB[7].Color = BorderColorIn;

		if (s_pd3dDeviceContext)
		{
			D3D11_BUFFER_DESC bd = {};
			bd.Usage = D3D11_USAGE_DYNAMIC;
			bd.ByteWidth = sizeof(TooltipVertex) * 8;
			bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
			bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

			ComPtr<ID3D11Buffer> pVertexBuffer;
			s_pd3dDevice->CreateBuffer(&bd, nullptr, &pVertexBuffer);

			if (pVertexBuffer)
			{
				D3D11_MAPPED_SUBRESOURCE mapped;
				if (SUCCEEDED(s_pd3dDeviceContext->Map(pVertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
				{
					memcpy(mapped.pData, pVB, sizeof(pVB));
					s_pd3dDeviceContext->Unmap(pVertexBuffer.Get(), 0);
				}

				UINT stride = sizeof(TooltipVertex);
				UINT offset = 0;
				s_pd3dDeviceContext->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride, &offset);
				s_pd3dDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
				s_pd3dDeviceContext->Draw(4, 0);

				for (int i = 0; i < 4; ++i) pVB[i].Color = BorderColorOut;

				if (SUCCEEDED(s_pd3dDeviceContext->Map(pVertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
				{
					memcpy(mapped.pData, pVB, sizeof(TooltipVertex) * 4);
					s_pd3dDeviceContext->Unmap(pVertexBuffer.Get(), 0);
				}

				s_pd3dDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP);
				s_pd3dDeviceContext->Draw(4, 0);
			}

			if (m_pBuffOutRef) m_pBuffOutRef->Render();
		}
	}
	else CN3UIStatic::Render();
}

void CN3UITooltip::SetText(const std::string& szText)
{
	if(!m_bVisible || m_bSetText) return;

	int iStrLen = szText.size();
	if (0 == iStrLen || NULL == m_pBuffOutRef) return;

	m_pBuffOutRef->ClearOnlyStringBuffer();
	SIZE size;
	if (m_pBuffOutRef->GetTextExtent(szText, iStrLen, &size))
	{
		if (std::string::npos != szText.find('\n'))
		{
			m_pBuffOutRef->SetStyle(UISTYLE_STRING_ALIGNLEFT|UISTYLE_STRING_ALIGNTOP);
		}
		else if (iStrLen<25)
		{
			m_pBuffOutRef->SetStyle(UISTYLE_STRING_SINGLELINE|UISTYLE_STRING_ALIGNCENTER|UISTYLE_STRING_ALIGNVCENTER);
		}
		else
		{
			SIZE CharSize = {0,0};
			if (FALSE == m_pBuffOutRef->GetTextExtent("가", 2, &CharSize)) return;

			int iDiv = 25;
			int iLineCount = (iStrLen + iDiv-1)/iDiv;
			while (iLineCount > (iDiv/2))
			{
				iDiv += 5;
				iLineCount = (iStrLen + iDiv-1)/iDiv;
			}
			size.cx = ((iDiv+1)*CharSize.cx + 1)/2;
			size.cy = iLineCount*CharSize.cy;
		}

		size.cx += 12;
		size.cy += 12;
		SetSize(size.cx, size.cy);
	}
	m_pBuffOutRef->SetString(szText);

	POINT	ptNew = m_ptCursor;
	ptNew.x -= (m_rcRegion.right - m_rcRegion.left) / 2;
	ptNew.y -= (m_rcRegion.bottom - m_rcRegion.top) + 10;

	D3D11_VIEWPORT vp = s_CameraData.vp;
	int iRegionWidth = m_rcRegion.right - m_rcRegion.left;
	int iRegionHeight = m_rcRegion.bottom - m_rcRegion.top;

	if (ptNew.x + iRegionWidth > (int)(vp.TopLeftX+vp.Width))
		ptNew.x = (int)(vp.TopLeftX+vp.Width) - iRegionWidth;
	if (ptNew.x < (int)vp.TopLeftX)	ptNew.x = (int)vp.TopLeftX;

	if (ptNew.y + iRegionHeight >(int)(vp.TopLeftY+vp.Height))
		ptNew.y = (int)(vp.TopLeftY+vp.Height) - iRegionHeight;
	if (ptNew.y < (int)vp.TopLeftY) ptNew.y = (int)vp.TopLeftY;

	SetPos(ptNew.x, ptNew.y);

	m_bSetText = true;
}

void CN3UITooltip::Tick()
{
	float fOldTime = m_fHoverTime;
	m_fHoverTime += s_fSecPerFrm;
	static const float fDisplayTime = 0.3f;
	if (fOldTime < fDisplayTime && m_fHoverTime >= fDisplayTime)
	{
		SetVisible(true);
	}
}

uint32_t CN3UITooltip::MouseProc(uint32_t dwFlags, const POINT& ptCur, const POINT& ptOld)
{
	uint32_t dwRet = UI_MOUSEPROC_NONE;
	if (!m_bVisible) return dwRet;

	if (ptCur.x != ptOld.x || ptCur.y != ptOld.y)
	{
		m_fHoverTime = 0.0f;
		m_bSetText = false;
		SetVisible(false);
	}
	else
	{
		m_ptCursor = ptCur;
	}

	dwRet |= CN3UIBase::MouseProc(dwFlags, ptCur, ptOld);
	return dwRet;
}
