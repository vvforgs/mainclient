#include "StdAfxBase.h"
#include "DFont.h"
#include <d3dcompiler.h>

const int MAX_NUM_VERTICES = 50*6;
const float Z_DEFAULT = 0.9f;
const float RHW_DEFAULT = 1.0f;

HDC CDFont::s_hDC = NULL;
int CDFont::s_iInstanceCount = 0;
HFONT CDFont::s_hFontOld = NULL;

struct FontVertex
{
    XMFLOAT3 Position;
    XMFLOAT2 TexCoord;
    XMFLOAT4 Color;
};

static const char* g_FontVS = 
"cbuffer FontConstants : register(b0)\n"
"{\n"
"    matrix Transform;\n"
"};\n"
"\n"
"struct VS_INPUT\n"
"{\n"
"    float3 Position : POSITION;\n"
"    float2 TexCoord : TEXCOORD;\n"
"    float4 Color    : COLOR;\n"
"};\n"
"\n"
"struct VS_OUTPUT\n"
"{\n"
"    float4 Position : SV_POSITION;\n"
"    float2 TexCoord : TEXCOORD;\n"
"    float4 Color    : COLOR;\n"
"};\n"
"\n"
"VS_OUTPUT main(VS_INPUT input)\n"
"{\n"
"    VS_OUTPUT output;\n"
"    output.Position = mul(float4(input.Position, 1.0f), Transform);\n"
"    output.TexCoord = input.TexCoord;\n"
"    output.Color = input.Color;\n"
"    return output;\n"
"}\n";

static const char* g_FontPS = 
"Texture2D FontTexture : register(t0);\n"
"SamplerState FontSampler : register(s0);\n"
"\n"
"struct PS_INPUT\n"
"{\n"
"    float4 Position : SV_POSITION;\n"
"    float2 TexCoord : TEXCOORD;\n"
"    float4 Color    : COLOR;\n"
"};\n"
"\n"
"float4 main(PS_INPUT input) : SV_Target\n"
"{\n"
"    float4 texColor = FontTexture.Sample(FontSampler, input.TexCoord);\n"
"    return texColor * input.Color;\n"
"}\n";

CDFont::CDFont(const std::string& szFontName, uint32_t dwHeight, uint32_t dwFlags)
{
	if(0 == s_iInstanceCount)
	{
		s_hDC = CreateCompatibleDC(NULL);
		HFONT hFont = CreateFontW( 0, 0, 0, 0, 0, FALSE,
							  FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
							  CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
							  VARIABLE_PITCH, L"Gulim");
		if(hFont)
		{
			s_hFontOld = (HFONT)(SelectObject( s_hDC, hFont ));
			SelectObject( s_hDC, s_hFontOld );
			DeleteObject(hFont);
		}
	}
	s_iInstanceCount++;

	__ASSERT(!szFontName.empty(), "??");

	m_szFontName		= szFontName;
    m_dwFontHeight		= dwHeight;
    m_dwFontFlags       = dwFlags;

	m_dwTexWidth = 0;
	m_dwTexHeight = 0;
	m_fTextScale = 1.0f;
	m_dwFontColor = 0xffffffff;
	m_dwVertexCount = 0;
	m_dwIndexCount = 0;
	m_Size.cx = 0; 
	m_Size.cy = 0;
	m_PrevLeftTop.x = m_PrevLeftTop.y = 0;
}

CDFont::~CDFont()
{
    InvalidateDeviceObjects();
    DeleteDeviceObjects();

	s_iInstanceCount--;
	if(s_iInstanceCount <= 0)
	{
		if (s_hFontOld) SelectObject(s_hDC, s_hFontOld);
		DeleteDC(s_hDC);
		s_hDC = NULL;
	}
}

void CDFont::Release()
{
	m_pTexture.Reset();
	m_pTextureSRV.Reset();
	m_pVertexBuffer.Reset();
	m_pIndexBuffer.Reset();
	m_pInputLayout.Reset();
	m_pVertexShader.Reset();
	m_pPixelShader.Reset();
	m_pBlendState.Reset();
	m_pSamplerState.Reset();
	m_dwVertexCount = 0;
	m_dwIndexCount = 0;
}

HRESULT CDFont::SetFont(const std::string& szFontName, uint32_t dwHeight, uint32_t dwFlags)
{
	__ASSERT(!szFontName.empty(), "");
	if(NULL == s_hDC)
	{
		__ASSERT(0, "NULL DC Handle");
		return E_FAIL;
	}

	m_szFontName = szFontName;
    m_dwFontHeight = dwHeight;
    m_dwFontFlags = dwFlags;

	return S_OK;
}

HRESULT CDFont::InitDeviceObjects()
{
	m_fTextScale = 1.0f;
	return CreateShaders();
}

HRESULT CDFont::RestoreDeviceObjects()
{
	return S_OK;
}

HRESULT CDFont::InvalidateDeviceObjects()
{
	return S_OK;
}

HRESULT CDFont::DeleteDeviceObjects()
{
	return S_OK;
}

HRESULT CDFont::CreateShaders()
{
	if (!s_pd3dDevice)
		return E_FAIL;

	UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef _DEBUG
	flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

	ComPtr<ID3DBlob> pVSCode;
	ComPtr<ID3DBlob> pErrorMsgs;

	HRESULT hr = D3DCompile(g_FontVS, strlen(g_FontVS), "FontVS", nullptr, nullptr, "main", "vs_5_0", flags, 0, &pVSCode, &pErrorMsgs);
	if (FAILED(hr))
	{
		if (pErrorMsgs)
			OutputDebugStringA((const char*)pErrorMsgs->GetBufferPointer());
		return hr;
	}

	hr = s_pd3dDevice->CreateVertexShader(pVSCode->GetBufferPointer(), pVSCode->GetBufferSize(), nullptr, &m_pVertexShader);
	if (FAILED(hr))
		return hr;

	ComPtr<ID3DBlob> pPSCode;
	hr = D3DCompile(g_FontPS, strlen(g_FontPS), "FontPS", nullptr, nullptr, "main", "ps_5_0", flags, 0, &pPSCode, &pErrorMsgs);
	if (FAILED(hr))
	{
		if (pErrorMsgs)
			OutputDebugStringA((const char*)pErrorMsgs->GetBufferPointer());
		return hr;
	}

	hr = s_pd3dDevice->CreatePixelShader(pPSCode->GetBufferPointer(), pPSCode->GetBufferSize(), nullptr, &m_pPixelShader);
	if (FAILED(hr))
		return hr;

	D3D11_INPUT_ELEMENT_DESC layout[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 20, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};
	
	hr = s_pd3dDevice->CreateInputLayout(layout, 3, pVSCode->GetBufferPointer(), pVSCode->GetBufferSize(), &m_pInputLayout);
	if (FAILED(hr))
		return hr;

	D3D11_BLEND_DESC blendDesc = {};
	blendDesc.RenderTarget[0].BlendEnable = TRUE;
	blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
	blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
	blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

	hr = s_pd3dDevice->CreateBlendState(&blendDesc, &m_pBlendState);
	if (FAILED(hr))
		return hr;

	D3D11_SAMPLER_DESC samplerDesc = {};
	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
	samplerDesc.MinLOD = 0;
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

	hr = s_pd3dDevice->CreateSamplerState(&samplerDesc, &m_pSamplerState);
	if (FAILED(hr))
		return hr;

	D3D11_BUFFER_DESC vbDesc = {};
	vbDesc.Usage = D3D11_USAGE_DYNAMIC;
	vbDesc.ByteWidth = MAX_NUM_VERTICES * sizeof(FontVertex);
	vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	vbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	hr = s_pd3dDevice->CreateBuffer(&vbDesc, nullptr, &m_pVertexBuffer);
	return hr;
}

HRESULT CDFont::CreateTexture()
{
	if (!s_pd3dDevice)
		return E_FAIL;

	D3D11_TEXTURE2D_DESC texDesc = {};
	texDesc.Width = m_dwTexWidth;
	texDesc.Height = m_dwTexHeight;
	texDesc.MipLevels = 1;
	texDesc.ArraySize = 1;
	texDesc.Format = DXGI_FORMAT_B4G4R4A4_UNORM;
	texDesc.SampleDesc.Count = 1;
	texDesc.SampleDesc.Quality = 0;
	texDesc.Usage = D3D11_USAGE_DYNAMIC;
	texDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	texDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	HRESULT hr = s_pd3dDevice->CreateTexture2D(&texDesc, nullptr, &m_pTexture);
	if (FAILED(hr))
		return hr;

	D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
	srvDesc.Format = texDesc.Format;
	srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
	srvDesc.Texture2D.MipLevels = 1;

	hr = s_pd3dDevice->CreateShaderResourceView(m_pTexture.Get(), &srvDesc, &m_pTextureSRV);
	return hr;
}

HRESULT CDFont::SetText(const std::string& szText, uint32_t dwFlags)
{
	if(NULL == s_hDC) return E_FAIL;

	if (szText.empty())
	{
		m_dwVertexCount = 0;
		m_pTexture.Reset();
		m_pTextureSRV.Reset();
		return S_OK;
	}

	int iStrLen = szText.size();

	HRESULT hr;
	int iCount=0;
	int iTempCount = 0;
	SIZE size;

	std::string szTemp(iStrLen, '?');
	while(iCount<iStrLen)
	{
		if ('\n' == szText[iCount])
		{
			++iCount;
		}
		else if (0x80 & szText[iCount])
		{
			if((iCount + 2) > iStrLen)
			{
				break;
			}
			else
			{
				memcpy(&(szTemp[iTempCount]), &(szText[iCount]), 2);
				iTempCount += 2; iCount += 2;
			}
		}
		else
		{
			memcpy(&(szTemp[iTempCount]), &(szText[iCount]), 1);
			++iTempCount; ++iCount;
		}
		__ASSERT(iCount<=iStrLen, "??");
	}

	int iFontHeight = m_dwFontHeight;
	HFONT hFont = CreateFontW(iFontHeight, 0, 0, 0, 
		(m_dwFontFlags&D3DFONT_BOLD) ? FW_BOLD : FW_NORMAL, 
		(m_dwFontFlags&D3DFONT_ITALIC) ? TRUE : FALSE,
		FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
		VARIABLE_PITCH, L"Arial");
	
	HGDIOBJ hOldFont = SelectObject(s_hDC, hFont);
	GetTextExtentPoint32A( s_hDC, szTemp.c_str(), (int)szTemp.size(), &size );
	szTemp = "";

	if(size.cx <= 0 || size.cy <= 0)
	{
		SelectObject(s_hDC, hOldFont);
		DeleteObject(hFont);
		__ASSERT(0, "Invalid Text Size");
		return E_FAIL;
	}
	int	iExtent = size.cx*size.cy;

	SIZE size2;
	GetTextExtentPoint32A( s_hDC, "Jin", 3, &size2 );
	size2.cx = ((size2.cx/2) + (size2.cx%2));

	int iTexSizes[7] = {32, 64, 128, 256, 512, 1024, 2048};
	for (int i=0; i<7; ++i)
	{
		if (iExtent <= (iTexSizes[i] - size2.cx-size2.cy-1)*iTexSizes[i])
		{
			m_dwTexWidth = m_dwTexHeight = iTexSizes[i];
			break;
		}
	}

    m_fTextScale  = 1.0f;

	if (m_pTexture)
	{
		D3D11_TEXTURE2D_DESC desc;
		m_pTexture->GetDesc(&desc);
		if (desc.Width != m_dwTexWidth)
		{
			m_pTexture.Reset();
			m_pTextureSRV.Reset();
		}
	}

	if (!m_pTexture)
	{
		hr = CreateTexture();
		if( FAILED(hr) )
		{
			SelectObject(s_hDC, hOldFont);
			DeleteObject(hFont);
			return hr;
		}
	}

    uint32_t* pBitmapBits;
    BITMAPINFO bmi;
    ZeroMemory( &bmi.bmiHeader,  sizeof(BITMAPINFOHEADER) );
    bmi.bmiHeader.biSize        = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth       =  (int)m_dwTexWidth;
    bmi.bmiHeader.biHeight      = -(int)m_dwTexHeight;
    bmi.bmiHeader.biPlanes      = 1;
    bmi.bmiHeader.biCompression = BI_RGB;
    bmi.bmiHeader.biBitCount    = 32;

    HBITMAP hbmBitmap = CreateDIBSection( s_hDC, &bmi, DIB_RGB_COLORS, (VOID**)&pBitmapBits, NULL, 0 );

	if (NULL == hbmBitmap)
	{
		SelectObject(s_hDC, hOldFont);
		DeleteObject(hFont);
		__ASSERT(0, "CreateDIBSection failed");
		m_pTexture.Reset();
		m_pTextureSRV.Reset();
		return E_FAIL;
	}

    HGDIOBJ hObjPrev = ::SelectObject( s_hDC, hbmBitmap );

    SetTextColor( s_hDC, RGB(255,255,255) );
    SetBkColor(   s_hDC, RGB(0,0,0) );
    SetTextAlign( s_hDC, TA_TOP );

	Make2DVertex(iFontHeight, szText);

	D3D11_MAPPED_SUBRESOURCE mapped;
	hr = s_pd3dDeviceContext->Map(m_pTexture.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
	if (SUCCEEDED(hr))
	{
		uint16_t* pDst16 = (uint16_t*)mapped.pData;
		uint8_t bAlpha;

		uint32_t x, y;
		for( y=0; y < m_dwTexHeight; y++ )
		{
			for( x=0; x < m_dwTexWidth; x++ )
			{
				bAlpha = (uint8_t)((pBitmapBits[m_dwTexWidth*y + x] & 0xff) >> 4);
				if (bAlpha > 0)
				{
					*pDst16++ = (bAlpha << 12) | 0x0fff;
				}
				else
				{
					*pDst16++ = 0x0000;
				}
			}
		}
		s_pd3dDeviceContext->Unmap(m_pTexture.Get(), 0);
	}
	
	::SelectObject(s_hDC, hObjPrev);
	DeleteObject( hbmBitmap );
	SelectObject(s_hDC, hOldFont);
	DeleteObject(hFont);

	return S_OK;
}

void CDFont::Make2DVertex(const int iFontHeight, const std::string& szText)
{
	if(NULL == s_hDC)
	{
		__ASSERT(0, "NULL DC Handle");
		return;
	}
	if(szText.empty()) return;
	int iStrLen = szText.size();

	int iFontHeightActual = m_dwFontHeight;
	HFONT hFont = CreateFontW(iFontHeightActual, 0, 0, 0, 
		(m_dwFontFlags&D3DFONT_BOLD) ? FW_BOLD : FW_NORMAL, 
		(m_dwFontFlags&D3DFONT_ITALIC) ? TRUE : FALSE,
		FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
		VARIABLE_PITCH, L"Arial");
	
	HGDIOBJ hOldFont = SelectObject(s_hDC, hFont);

	uint32_t sx = 0;
	uint32_t x = 0;
	uint32_t y = 0;
	float vtx_sx = 0;
	float vtx_sy = 0;
	int iCount = 0;

	char szTempChar[3] = "";
	SIZE size;

	float fMaxX = 0.0f, fMaxY = 0.0f;
	uint32_t dwNumTriangles = 0;

	FontVertex vertices[MAX_NUM_VERTICES];
	uint32_t vertexIndex = 0;

	while(iCount<iStrLen && vertexIndex < MAX_NUM_VERTICES - 6)
	{
		if ('\n' == szText[iCount])
		{
			++iCount;

			if (sx != x)
			{
				FLOAT tx1 = ((FLOAT)(sx))/m_dwTexWidth;
				FLOAT ty1 = ((FLOAT)(y))/m_dwTexHeight;
				FLOAT tx2 = ((FLOAT)(x))/m_dwTexWidth;
				FLOAT ty2 = ((FLOAT)(y+iFontHeightActual))/m_dwTexHeight;

				FLOAT w = (tx2-tx1) * m_dwTexWidth / m_fTextScale;
				FLOAT h = (ty2-ty1) * m_dwTexHeight / m_fTextScale;

				FLOAT fLeft = vtx_sx - 0.5f;
				FLOAT fRight = vtx_sx + w - 0.5f;
				FLOAT fTop = vtx_sy - 0.5f;
				FLOAT fBottom = vtx_sy + h - 0.5f;

				XMFLOAT4 colorF = RGBAToFloat4(m_dwFontColor);

				vertices[vertexIndex++] = { XMFLOAT3(fLeft, fBottom, Z_DEFAULT), XMFLOAT2(tx1, ty2), colorF };
				vertices[vertexIndex++] = { XMFLOAT3(fLeft, fTop, Z_DEFAULT), XMFLOAT2(tx1, ty1), colorF };
				vertices[vertexIndex++] = { XMFLOAT3(fRight, fBottom, Z_DEFAULT), XMFLOAT2(tx2, ty2), colorF };
				vertices[vertexIndex++] = { XMFLOAT3(fRight, fTop, Z_DEFAULT), XMFLOAT2(tx2, ty1), colorF };
				vertices[vertexIndex++] = { XMFLOAT3(fRight, fBottom, Z_DEFAULT), XMFLOAT2(tx2, ty2), colorF };
				vertices[vertexIndex++] = { XMFLOAT3(fLeft, fTop, Z_DEFAULT), XMFLOAT2(tx1, ty1), colorF };

				dwNumTriangles += 2;
				if (fMaxX < fRight) fMaxX = fRight;
				if (fMaxY < fBottom) fMaxY = fBottom;
			}
			sx = x;
			vtx_sx = 0;
			vtx_sy = vtx_sy + ((float)(iFontHeightActual)) / m_fTextScale;
			continue;
		}
		else if (0x80 & szText[iCount])
		{
			memcpy(szTempChar, &(szText[iCount]), 2);
			iCount += 2;
			szTempChar[2] = 0x00;
		}
		else
		{
			memcpy(szTempChar, &(szText[iCount]), 1);
			iCount += 1;
			szTempChar[1] = 0x00;
		}

		GetTextExtentPoint32A( s_hDC, szTempChar, lstrlenA(szTempChar), &size );
		if ( (x + size.cx) > m_dwTexWidth)	
		{
			if (sx != x)
			{
				FLOAT tx1 = ((FLOAT)(sx))/m_dwTexWidth;
				FLOAT ty1 = ((FLOAT)(y))/m_dwTexHeight;
				FLOAT tx2 = ((FLOAT)(x))/m_dwTexWidth;
				FLOAT ty2 = ((FLOAT)(y+iFontHeightActual))/m_dwTexHeight;

				FLOAT w = (tx2-tx1) * m_dwTexWidth / m_fTextScale;
				FLOAT h = (ty2-ty1) * m_dwTexHeight / m_fTextScale;

				FLOAT fLeft = vtx_sx - 0.5f;
				FLOAT fRight = vtx_sx + w - 0.5f;
				FLOAT fTop = vtx_sy - 0.5f;
				FLOAT fBottom = vtx_sy + h - 0.5f;

				XMFLOAT4 colorF = RGBAToFloat4(m_dwFontColor);

				vertices[vertexIndex++] = { XMFLOAT3(fLeft, fBottom, Z_DEFAULT), XMFLOAT2(tx1, ty2), colorF };
				vertices[vertexIndex++] = { XMFLOAT3(fLeft, fTop, Z_DEFAULT), XMFLOAT2(tx1, ty1), colorF };
				vertices[vertexIndex++] = { XMFLOAT3(fRight, fBottom, Z_DEFAULT), XMFLOAT2(tx2, ty2), colorF };
				vertices[vertexIndex++] = { XMFLOAT3(fRight, fTop, Z_DEFAULT), XMFLOAT2(tx2, ty1), colorF };
				vertices[vertexIndex++] = { XMFLOAT3(fRight, fBottom, Z_DEFAULT), XMFLOAT2(tx2, ty2), colorF };
				vertices[vertexIndex++] = { XMFLOAT3(fLeft, fTop, Z_DEFAULT), XMFLOAT2(tx1, ty1), colorF };

				dwNumTriangles += 2;
				if (fMaxX < fRight) fMaxX = fRight;
				if (fMaxY < fBottom) fMaxY = fBottom;

				x = sx = 0;
				y += iFontHeightActual;
				vtx_sx = vtx_sx + w;
			}
			else
			{
				x = sx = 0;
				y += iFontHeightActual;
			}
		}
		
		ExtTextOutA( s_hDC, x, y, ETO_OPAQUE, NULL, szTempChar, lstrlenA(szTempChar), NULL );		
		x += size.cx;
	}

	if (sx != x && vertexIndex < MAX_NUM_VERTICES - 6)
	{
		FLOAT tx1 = ((FLOAT)(sx))/m_dwTexWidth;
		FLOAT ty1 = ((FLOAT)(y))/m_dwTexHeight;
		FLOAT tx2 = ((FLOAT)(x))/m_dwTexWidth;
		FLOAT ty2 = ((FLOAT)(y+iFontHeightActual))/m_dwTexHeight;

		FLOAT w = (tx2-tx1) * m_dwTexWidth / m_fTextScale;
		FLOAT h = (ty2-ty1) * m_dwTexHeight / m_fTextScale;

		FLOAT fLeft = vtx_sx - 0.5f;
		FLOAT fRight = vtx_sx + w - 0.5f;
		FLOAT fTop = vtx_sy - 0.5f;
		FLOAT fBottom = vtx_sy + h - 0.5f;

		XMFLOAT4 colorF = RGBAToFloat4(m_dwFontColor);

		vertices[vertexIndex++] = { XMFLOAT3(fLeft, fBottom, Z_DEFAULT), XMFLOAT2(tx1, ty2), colorF };
		vertices[vertexIndex++] = { XMFLOAT3(fLeft, fTop, Z_DEFAULT), XMFLOAT2(tx1, ty1), colorF };
		vertices[vertexIndex++] = { XMFLOAT3(fRight, fBottom, Z_DEFAULT), XMFLOAT2(tx2, ty2), colorF };
		vertices[vertexIndex++] = { XMFLOAT3(fRight, fTop, Z_DEFAULT), XMFLOAT2(tx2, ty1), colorF };
		vertices[vertexIndex++] = { XMFLOAT3(fRight, fBottom, Z_DEFAULT), XMFLOAT2(tx2, ty2), colorF };
		vertices[vertexIndex++] = { XMFLOAT3(fLeft, fTop, Z_DEFAULT), XMFLOAT2(tx1, ty1), colorF };

		dwNumTriangles += 2;
		if (fMaxX < fRight) fMaxX = fRight;
		if (fMaxY < fBottom) fMaxY = fBottom;
	}

	SelectObject(s_hDC, hOldFont);
	DeleteObject(hFont);

	if (m_pVertexBuffer && vertexIndex > 0)
	{
		D3D11_MAPPED_SUBRESOURCE mapped;
		HRESULT hr = s_pd3dDeviceContext->Map(m_pVertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
		if (SUCCEEDED(hr))
		{
			memcpy(mapped.pData, vertices, vertexIndex * sizeof(FontVertex));
			s_pd3dDeviceContext->Unmap(m_pVertexBuffer.Get(), 0);
		}
	}

	m_dwVertexCount = vertexIndex;
	m_Size.cx = (long)fMaxX;
	m_Size.cy = (long)fMaxY;
}

void CDFont::Make3DVertex(const int iFontHeight, const std::string& szText, uint32_t dwFlags)
{
}

HRESULT CDFont::DrawText( FLOAT sx, FLOAT sy, uint32_t dwColor, uint32_t dwFlags, FLOAT fZ )
{
	if (!m_pTextureSRV || m_dwVertexCount == 0)
		return E_FAIL;

	if (!s_pd3dDeviceContext)
		return E_FAIL;

	if (!m_pVertexShader || !m_pPixelShader || !m_pInputLayout || !m_pVertexBuffer)
		return E_FAIL;

	float fScreenWidth = (float)s_Options.iViewWidth;
	float fScreenHeight = (float)s_Options.iViewHeight;

	XMMATRIX ortho = XMMatrixOrthographicOffCenterLH(0, fScreenWidth, fScreenHeight, 0, 0, 1);
	XMMATRIX transform = XMMatrixIdentity();

	struct CBFont
	{
		XMFLOAT4X4 Transform;
	} cbData;

	XMStoreFloat4x4(&cbData.Transform, XMMatrixTranspose(ortho));

	ID3D11Buffer* pConstantBuffer = nullptr;
	D3D11_BUFFER_DESC cbDesc = {};
	cbDesc.Usage = D3D11_USAGE_DYNAMIC;
	cbDesc.ByteWidth = sizeof(CBFont);
	cbDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	cbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	HRESULT hr = s_pd3dDevice->CreateBuffer(&cbDesc, nullptr, &pConstantBuffer);
	if (SUCCEEDED(hr))
	{
		D3D11_MAPPED_SUBRESOURCE mapped;
		hr = s_pd3dDeviceContext->Map(pConstantBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
		if (SUCCEEDED(hr))
		{
			memcpy(mapped.pData, &cbData, sizeof(cbData));
			s_pd3dDeviceContext->Unmap(pConstantBuffer, 0);
		}
	}

	s_pd3dDeviceContext->IASetInputLayout(m_pInputLayout.Get());
	
	UINT stride = sizeof(FontVertex);
	UINT offset = 0;
	s_pd3dDeviceContext->IASetVertexBuffers(0, 1, m_pVertexBuffer.GetAddressOf(), &stride, &offset);
	s_pd3dDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	s_pd3dDeviceContext->VSSetShader(m_pVertexShader.Get(), nullptr, 0);
	if (pConstantBuffer)
	{
		s_pd3dDeviceContext->VSSetConstantBuffers(0, 1, &pConstantBuffer);
	}

	s_pd3dDeviceContext->PSSetShader(m_pPixelShader.Get(), nullptr, 0);
	s_pd3dDeviceContext->PSSetShaderResources(0, 1, m_pTextureSRV.GetAddressOf());
	s_pd3dDeviceContext->PSSetSamplers(0, 1, m_pSamplerState.GetAddressOf());

	float blendFactor[4] = { 0, 0, 0, 0 };
	s_pd3dDeviceContext->OMSetBlendState(m_pBlendState.Get(), blendFactor, 0xFFFFFFFF);

	s_pd3dDeviceContext->Draw(m_dwVertexCount, 0);

	if (pConstantBuffer)
		pConstantBuffer->Release();

	return S_OK;
}

HRESULT CDFont::DrawText3D(uint32_t dwColor, uint32_t dwFlags )
{
	return E_NOTIMPL;
}

BOOL CDFont::GetTextExtent(const std::string& szString, int iStrLen, SIZE* pSize )
{
	if (NULL == s_hDC) return FALSE;

	int iFontHeight = m_dwFontHeight;
	HFONT hFont = CreateFontW(iFontHeight, 0, 0, 0, 
		(m_dwFontFlags&D3DFONT_BOLD) ? FW_BOLD : FW_NORMAL, 
		(m_dwFontFlags&D3DFONT_ITALIC) ? TRUE : FALSE,
		FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
		VARIABLE_PITCH, L"Arial");
	
	HGDIOBJ hOldFont = SelectObject(s_hDC, hFont);
	BOOL bResult = ::GetTextExtentPoint32A( s_hDC, szString.c_str(), iStrLen, pSize );
	SelectObject(s_hDC, hOldFont);
	DeleteObject(hFont);
	return bResult;
}

HRESULT CDFont::SetFontColor(uint32_t dwColor)
{
	m_dwFontColor = dwColor;
	return S_OK;
}

int CDFont::GetFontHeightInLogicalUnit() const
{
	HDC hdc = GetDC(nullptr);
	int nHeight = -MulDiv(m_dwFontHeight, GetDeviceCaps(hdc, LOGPIXELSY), 72);
	ReleaseDC(nullptr, hdc);
	return nHeight;
}

void CDFont::Render2D(const int iFontHeight, const std::string& szText, const int iX, const int iY, const uint32_t dwColor, uint32_t dwFlags)
{
	m_dwFontHeight = iFontHeight;
	m_dwFontColor = dwColor;
	SetText(szText, dwFlags);
	DrawText((FLOAT)iX, (FLOAT)iY, dwColor, dwFlags);
}

void CDFont::Render3D(const int iFontHeight, const std::string& szText, const uint32_t dwColor, float fDist, XMFLOAT4X4& mtxWorld, uint32_t dwFlags)
{
}
