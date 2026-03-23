#pragma once

#include "N3BaseFileAccess.h"
#include "N3FXDef.h"
#include "N3Texture.h"

class CN3FXBundle;

class CN3FXPartBase : public CN3BaseFileAccess  
{
public:
	int				m_iVersion;
	int				m_iBaseVersion;

	CN3FXBundle*	m_pRefBundle;
	CN3FXPartBase*	m_pRefPrevPart;

	int				m_iType;
	float			m_fLife;

	std::string		m_strName;

	__Vector3		m_vVelocity;
	__Vector3		m_vAcceleration;
	__Vector3		m_vRotVelocity;

	float			m_fCurrLife;			
	__Vector3		m_vCurrVelocity;
	__Vector3		m_vCurrPos;

	uint32_t		m_dwState;
	__Vector3		m_vPos;

	bool			m_bOnGround;

	char			m_pTexName[MAX_PATH];
	CN3Texture**	m_ppRefTex;
	int				m_iNumTex;
	float			m_fTexFPS;

	float			m_fFadeOut;
	float			m_fFadeIn;

	uint32_t		m_dwRenderFlag;

	uint32_t		m_dwSrcBlend;
	uint32_t		m_dwDestBlend;
	BOOL			m_bAlpha;

	uint32_t		m_dwZEnable;
	uint32_t		m_dwZWrite;
	uint32_t		m_dwLight;
	uint32_t		m_dwDoubleSide;
		
protected:
	virtual bool	IsDead();

public:
	virtual float	GetGroundHeight(float x, float z) { return 0.01f; }

	virtual void	Init();
	virtual void	Start();
	virtual void	Stop();
	virtual bool	Tick();
	virtual void	Render();
	virtual bool	Load(HANDLE hFile);
	virtual bool	Save(HANDLE hFile);
	void	Duplicate(CN3FXPartBase* pSrc);

#ifdef _N3TOOL
protected:
	virtual bool	ParseScript(char* szCommand, char* szBuff0, char* szBuff1, char* szBuff2, char* szBuff3);
	
public:
	bool	DecodeScriptFile(const char* lpPathName);
#endif

public:
	CN3FXPartBase();
	virtual ~CN3FXPartBase();
};
