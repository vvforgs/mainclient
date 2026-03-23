// N3Cloud.h: interface for the CN3Cloud class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_N3CLOUD_H__0C780CD3_38F2_48CD_B36E_E7C64C7893EB__INCLUDED_)
#define AFX_N3CLOUD_H__0C780CD3_38F2_48CD_B36E_E7C64C7893EB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "N3Base.h"
#include "N3ColorChange.h"
#include <string>

const int NUM_CLOUD_VERTEX = 8;

enum	e_CLOUDTEX {CLOUD_NONE=-1,CLOUD_WISPS=0, CLOUD_PUFFS, CLOUD_TATTERS, CLOUD_STREAKS,
	CLOUD_DENSE, CLOUD_OVERCAST, NUM_CLOUD};

class CN3Cloud : public CN3Base  
{
	friend class CN3SkyMng;
public:
	CN3Cloud();
	virtual ~CN3Cloud();

protected:
	__VertexXyzColorT2	m_pVertices[NUM_CLOUD_VERTEX];
	CN3Texture*		m_pTextures[NUM_CLOUD];
	std::string		m_szTextures[NUM_CLOUD];

	CN3ColorChange	m_Color1;
	CN3ColorChange	m_Color2;
	CN3ColorChange	m_Alpha;
	e_CLOUDTEX		m_eCloud1;
	e_CLOUDTEX		m_eCloud2;
	e_CLOUDTEX		m_eCloud3;

	float			m_fCloudTexTime;
	e_CLOUDTEX		m_eBackupCloud;
	float			m_fBackupTime;

public:
	void			ChangeColor1(D3DCOLOR color, float fSec) {m_Color1.ChangeColor(color, fSec);}
	void			ChangeColor2(D3DCOLOR color, float fSec) {m_Color2.ChangeColor(color, fSec);}
	void			SetCloud(e_CLOUDTEX eCloud1, e_CLOUDTEX eCloud2, float fSec);
	void			Init(const std::string* pszFNs);
	virtual void	Release();
	virtual void	Render();
	virtual void	Tick();
protected:
	ID3D11ShaderResourceView*	GetTex(e_CLOUDTEX tex);

};

#endif
