// N3Cloud.cpp: implementation of the CN3Cloud class.
//
//////////////////////////////////////////////////////////////////////

#include "StdAfxBase.h"
#include "N3Cloud.h"
#include "N3Texture.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3Cloud::CN3Cloud()
{
	for(int i = 0; i < NUM_CLOUD; i++) 
	{
		m_pTextures[i] = NULL;
		m_szTextures[i] = "";
	}

	m_Color1.ChangeColor(0xffffffff);
	m_Color2.ChangeColor(0xffffffff);
	m_Alpha.ChangeColor(0xffffffff);
	m_eCloud1 = CLOUD_WISPS;
	m_eCloud2 = CLOUD_PUFFS;
	m_eCloud3 = CLOUD_NONE;

	m_fCloudTexTime = 0.0f;
	m_eBackupCloud = CLOUD_NONE;
	m_fBackupTime = 0.0f;
}

CN3Cloud::~CN3Cloud()
{
	int i;
	for (i=0; i<NUM_CLOUD; ++i)
	{
		if (m_pTextures[i])
		{
			s_MngTex.Delete(m_pTextures[i]->FileName());
			m_pTextures[i] = nullptr;
		}
	}
}

void CN3Cloud::Release()
{
	CN3Base::Release();
	int i;
	for (i=0; i<NUM_CLOUD; ++i)
	{
		if (m_pTextures[i])
		{
			s_MngTex.Delete(m_pTextures[i]->FileName());
			m_pTextures[i] = nullptr;
			m_szTextures[i] = "";
		}
	}
	m_Color1.ChangeColor(0xffffffff);
	m_Color2.ChangeColor(0xffffffff);
	m_Alpha.ChangeColor(0xffffffff);
	m_eCloud1 = CLOUD_WISPS;
	m_eCloud2 = CLOUD_PUFFS;
	m_eCloud3 = CLOUD_NONE;

	m_fCloudTexTime = 0.0f;
	m_eBackupCloud = CLOUD_NONE;
	m_fBackupTime = 0.0f;
}

void CN3Cloud::Tick()
{
	int i;
	static float fCloudLayer = 0.0f;
	fCloudLayer += s_fSecPerFrm;

	if (fCloudLayer>=0.05)
	{
		float du = 0.005f*fCloudLayer;
		float dv = 0.015f*fCloudLayer;
		float du2 = 0.015f*fCloudLayer;
		float dv2 = 0.025f*fCloudLayer;

		for (i=0; i<NUM_CLOUD_VERTEX; ++i)
		{
			m_pVertices[i].tu1 += du;
			m_pVertices[i].tv1 += dv;
			m_pVertices[i].tu2 += du2;
			m_pVertices[i].tv2 += dv2;
		}

		fCloudLayer = 0.0f;

		if (m_pVertices[0].tu1 > 10.0f)
		{
			for (i=0; i<NUM_CLOUD_VERTEX; ++i)	m_pVertices[i].tu1 -= 10.0f;
		}
		if (m_pVertices[0].tv1 > 10.0f)
		{
			for (i=0; i<NUM_CLOUD_VERTEX; ++i)	m_pVertices[i].tv1 -= 10.0f;
		}
	}

	m_Color1.Tick();
	m_Color2.Tick();

	if (CLOUD_NONE != m_eCloud3)
	{
		m_Alpha.Tick();
		m_fCloudTexTime -= s_fSecPerFrm;
		if (m_fCloudTexTime < 0.0f)
		{
			m_fCloudTexTime = 0.0f;
			m_eCloud2 = m_eCloud3;
			m_eCloud3 = CLOUD_NONE;
			m_Alpha.ChangeColor(0xffffffff);

			if (CLOUD_NONE != m_eBackupCloud)
			{
				e_CLOUDTEX eTmp = m_eCloud1;
				m_eCloud1 = m_eCloud2;
				m_eCloud2 = eTmp;

				m_eCloud3 = m_eBackupCloud;
				m_fCloudTexTime = m_fBackupTime;
				m_eBackupCloud = CLOUD_NONE;
				m_fBackupTime = 0.0f;
				m_Alpha.ChangeColor(0x00ffffff, m_fCloudTexTime);

				for (i=0; i<NUM_CLOUD_VERTEX; ++i)
				{
					float fTempUV = m_pVertices[i].tu;
					m_pVertices[i].tu = m_pVertices[i].tu2;
					m_pVertices[i].tu2 = fTempUV;
					fTempUV = m_pVertices[i].tv;
					m_pVertices[i].tv = m_pVertices[i].tv2;
					m_pVertices[i].tv2 = fTempUV;
				}
			}
		}
	}
}

void CN3Cloud::Render()
{
	__Matrix44 matWorld; matWorld.Identity();
	s_RenderStateMgr->SetWorldMatrix(matWorld);

	static uint16_t CloudIndex[30] = {0,1,4,1,2,5,2,3,6,3,0,7,5,4,1,6,5,2,7,6,3,4,7,0,4,5,7,5,6,7};

	D3DCOLOR color1 = m_Color1.GetCurColor();
	D3DCOLOR color2 = m_Color2.GetCurColor();
	__ASSERT(CLOUD_NONE != m_eCloud1 && CLOUD_NONE != m_eCloud2, "no cloud texture type");
	
	int i;
	for (i=0; i<4; ++i) m_pVertices[i].color = color1&0x00ffffff;
	for (i=4; i<NUM_CLOUD_VERTEX; ++i) m_pVertices[i].color = color1;
	
	ID3D11ShaderResourceView* pSRV1 = GetTex(m_eCloud1);
	s_RenderStateMgr->SetTexture(0, pSRV1);
	s_RenderStateMgr->DrawIndexedPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST, 0, 8, 10, CloudIndex, m_pVertices, sizeof(__VertexXyzColorT2));

	if (CLOUD_NONE != m_eCloud3)
	{
		D3DCOLOR Alpha = m_Alpha.GetCurColor();
		if (Alpha<color2) color2 = (Alpha&0xff000000) | (color2&0x00ffffff);
		
		for (i=0; i<4; ++i) m_pVertices[i].color = color2&0x00ffffff;
		for (i=4; i<NUM_CLOUD_VERTEX; ++i) m_pVertices[i].color = color2;
		
		ID3D11ShaderResourceView* pSRV2 = GetTex(m_eCloud2);
		s_RenderStateMgr->SetTexture(0, pSRV2);
		s_RenderStateMgr->DrawIndexedPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST, 0, 8, 10, CloudIndex, m_pVertices, sizeof(__VertexXyzColorT2));

		D3DCOLOR color3 = ((0xff-(color2>>24))<<24) | (color2&0x00ffffff);
		for (i=4; i<NUM_CLOUD_VERTEX; ++i) m_pVertices[i].color = color3;			
		
		ID3D11ShaderResourceView* pSRV3 = GetTex(m_eCloud3);
		s_RenderStateMgr->SetTexture(0, pSRV3);
		s_RenderStateMgr->DrawIndexedPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST, 0, 8, 10, CloudIndex, m_pVertices, sizeof(__VertexXyzColorT2));
	}
	else
	{
		for (i=0; i<4; ++i) m_pVertices[i].color = color2&0x00ffffff;
		for (i=4; i<NUM_CLOUD_VERTEX; ++i) m_pVertices[i].color = color2;
		
		ID3D11ShaderResourceView* pSRV2 = GetTex(m_eCloud2);
		s_RenderStateMgr->SetTexture(0, pSRV2);
		s_RenderStateMgr->DrawIndexedPrimitiveUP(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST, 0, 8, 10, CloudIndex, m_pVertices, sizeof(__VertexXyzColorT2));
	}
}

ID3D11ShaderResourceView* CN3Cloud::GetTex(e_CLOUDTEX tex)
{
	if (NULL == m_pTextures[tex])
	{
		m_pTextures[tex] = s_MngTex.Get(m_szTextures[tex]);
		if (NULL == m_pTextures[tex]) return NULL;
	}

	return m_pTextures[tex]->GetSRV();
}

void CN3Cloud::Init(const std::string* pszFNs)
{
	Release();

	for(int i = 0; i < NUM_CLOUD; i++) m_szTextures[i] = pszFNs[i];

	const float fSqrt3 = 1.0f/sqrtf(3.0f);
	float fBigLenth = 16.0f;
	const float fSmallLength = 8.0f;
	const float fBigHeight = 5.0f;
	const float fSmallHeight = fBigHeight + (fBigLenth-fSmallLength)*fSqrt3;

	fBigLenth = 24.0f;

	D3DCOLOR BigColor = 0x00ffffff;
	D3DCOLOR SmallColor = 0xffffffff;

	float fTexUVLeft = 0.0f, fTexUVTop = 0.0f, fTexUVRight = 4.0f, fTexUVBottom = 4.0f;
	float fTmp1 = fBigLenth - fSmallLength;
	float fTmp2 = fSmallHeight - fBigHeight;
	const float fTexOffsetU = (1.0f - fSmallLength/fBigLenth)*(fTexUVRight-fTexUVLeft)/2;
	const float fTexOffsetV = (1.0f - fSmallLength/fBigLenth)*(fTexUVBottom-fTexUVTop)/2;

	m_pVertices[0].Set(-fBigLenth, fBigHeight,-fBigLenth, BigColor, fTexUVLeft,		fTexUVTop,		fTexUVLeft,		fTexUVTop);
	m_pVertices[1].Set( fBigLenth, fBigHeight,-fBigLenth, BigColor, fTexUVRight,	fTexUVTop,		fTexUVRight,	fTexUVTop);
	m_pVertices[2].Set( fBigLenth, fBigHeight, fBigLenth, BigColor, fTexUVRight,	fTexUVBottom,	fTexUVRight,	fTexUVBottom);
	m_pVertices[3].Set(-fBigLenth, fBigHeight, fBigLenth, BigColor, fTexUVLeft,		fTexUVBottom,	fTexUVLeft,		fTexUVBottom);
	m_pVertices[4].Set(-fSmallLength, fSmallHeight,-fSmallLength, SmallColor, fTexUVLeft+fTexOffsetU,	fTexUVTop+fTexOffsetV,		fTexUVLeft+fTexOffsetU,	fTexUVTop+fTexOffsetV);
	m_pVertices[5].Set( fSmallLength, fSmallHeight,-fSmallLength, SmallColor, fTexUVRight-fTexOffsetU, fTexUVTop+fTexOffsetV,		fTexUVRight-fTexOffsetU, fTexUVTop+fTexOffsetV);
	m_pVertices[6].Set( fSmallLength, fSmallHeight, fSmallLength, SmallColor, fTexUVRight-fTexOffsetU, fTexUVBottom-fTexOffsetV,	fTexUVRight-fTexOffsetU, fTexUVBottom-fTexOffsetV);
	m_pVertices[7].Set(-fSmallLength, fSmallHeight, fSmallLength, SmallColor, fTexUVLeft+fTexOffsetU,	fTexUVBottom-fTexOffsetV,	fTexUVLeft+fTexOffsetU,	fTexUVBottom-fTexOffsetV);
}


void CN3Cloud::SetCloud(e_CLOUDTEX eCloud1, e_CLOUDTEX eCloud2, float fSec)
{
	if (CLOUD_NONE == eCloud1 || CLOUD_NONE == eCloud2) return;

	m_Alpha.ChangeColor(0xffffffff);
	m_fCloudTexTime = 0.0f;
	m_eCloud3 = CLOUD_NONE;
	m_eBackupCloud = CLOUD_NONE;
	m_fBackupTime = 0.0f;

	int iSameCount = 0;
	if (eCloud1 == m_eCloud1) ++iSameCount;
	else if (eCloud1 == m_eCloud2) ++iSameCount;
	if (eCloud2 == m_eCloud1) ++iSameCount;
	else if (eCloud2 == m_eCloud2) ++iSameCount;

	if (2 == iSameCount)
	{
		return;
	}

	if (1 == iSameCount)
	{
		if (m_eCloud1 == eCloud1)
		{
			m_eCloud3 = eCloud2;
		}
		else if (m_eCloud1 == eCloud2)
		{
			m_eCloud3 = eCloud1;
		}
		else if (m_eCloud2 == eCloud1)
		{
			m_eCloud2 = m_eCloud1;
			m_eCloud1 = eCloud1;
			m_eCloud3 = eCloud2;
		}
		else
		{
			m_eCloud2 = m_eCloud1;
			m_eCloud1 = eCloud2;
			m_eCloud3 = eCloud1;
		}
		if (0.0f == fSec)
		{
			m_eCloud2 = m_eCloud3;
			m_eCloud3 = CLOUD_NONE;
		}
		else
		{
			m_Alpha.ChangeColor(0x00ffffff, fSec);
			m_fCloudTexTime = fSec;
		}
		return;
	}

	if (0.0f == fSec)
	{
		m_eCloud1 = eCloud1;
		m_eCloud2 = eCloud2;
		m_eCloud3 = CLOUD_NONE;
		return;
	}
	m_eCloud3 = eCloud1;
	m_eBackupCloud = eCloud2;
	m_fCloudTexTime = fSec*0.5f;
	m_fBackupTime = m_fCloudTexTime;
	m_Alpha.ChangeColor(0x00ffffff, m_fCloudTexTime);
}
