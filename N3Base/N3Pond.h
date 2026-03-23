#pragma once

#define MAX_PONDMESH_LINE		200
#define MAX_PONDMESH_VERTEX		200*4
#define MAX_POND_TEX	32

#include "N3BaseFileAccess.h"

class CN3Pond : public CN3BaseFileAccess
{
public:
	CN3Pond();
	virtual		~CN3Pond();

	struct __VertexPond
	{
	public:
		float x,y,z;
		float nx,ny,nz;
		D3DCOLOR	color;
		float u,v, u2,v2;
		void Set(float sx, float sy,float sz, float snx, float sny, float snz, D3DCOLOR scolor, float su, float sv, float su2, float sv2)
		{
			x = sx, y = sy, z = sz;
			nx = snx, ny = sny, nz = snz;
			color = scolor;
			u = su, v = sv;
			u2 = su2, v2 = sv2;
		}
	};

	class CPongMesh
	{
	public:
		CN3Texture*		m_pTexWave;
		BOOL			m_bTick2Rand;
		__VertexPond*	m_pVertices;
		float*			m_pfVelocityArray;
		float			m_pfMaxHeight;
		uint16_t*			m_wpIndex;
		int				m_iIC;
		int				m_iVC;

		int				m_iWidthVtx,m_iHeightVtx;
		float			m_fmin,m_fmax,m_fmaxcal,m_fmincal;

		__Vector3		m_vCenterPo;
		float			m_fRadius;

		CPongMesh() {m_bTick2Rand=FALSE;m_pVertices=NULL,m_wpIndex=NULL;m_pfVelocityArray=NULL;m_pTexWave=NULL;};
		virtual ~CPongMesh() 
		{
			if(m_pVertices) delete []m_pVertices;m_pVertices=NULL;
			if(m_wpIndex) delete []m_wpIndex;m_wpIndex=NULL;
			if(m_pfVelocityArray) delete []m_pfVelocityArray;m_pfVelocityArray=NULL;
			if(m_pTexWave)	{CN3Base::s_MngTex.Delete(&m_pTexWave); m_pTexWave = NULL;}
		};
	};

public:
	int				m_iPondMeshNum;
	CPongMesh*		m_pCPondMesh;

	CN3Texture*		m_pTexPond[MAX_POND_TEX];	
	float			m_fTexIndex;

	int				m_iMaxVtxNum;
	float*			m_pfMaxVtx;

public:
	void		Release();
	bool		Load(HANDLE hFile);
	void		Render();
	void		Tick();

private:
	void		CheckHeight(float& ChkHeight)
	{
		if ( ChkHeight < -0.01f )	ChkHeight +=  0.01f;
		else if ( ChkHeight >  0.01f )	ChkHeight += -0.01f;
	};

	void		UpdateWaterPositions();
};
