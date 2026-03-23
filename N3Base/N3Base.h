#if !defined(AFX_N3Base_h__INCLUDED_)
#define AFX_N3Base_h__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable : 4786)

#include "My_3DStruct.h"

#include <string>
#include <d3d11.h>
#include <DirectXMath.h>
#include <wrl/client.h>

using namespace DirectX;
using Microsoft::WRL::ComPtr;

template <class T> class CN3Mng;
class CN3ShaderMgr;
class CN3VertexBufferMgr;
class CN3TextureMgr;
class CN3RenderStateMgr;
class CN3SndMgr;
class CN3AlphaPrimitiveManager;
class CN3Texture;
class CN3Mesh;
class CN3VMesh;
class CN3PMesh;
class CN3Joint;
class CN3CPartSkins;
class CN3AnimControl;
class CN3FXPMesh;
class CN3FXShape;

#include "N3AlphaPrimitiveManager.h"
#ifdef _N3GAME
#include "LogWriter.h"
#endif

const uint32_t TEX_CAPS_DXT1 =			0x00000001;
const uint32_t TEX_CAPS_DXT2 =			0x00000002;
const uint32_t TEX_CAPS_DXT3 =			0x00000004;
const uint32_t TEX_CAPS_DXT4 =			0x00000008;
const uint32_t TEX_CAPS_DXT5 =			0x00000010;
const uint32_t TEX_CAPS_SQUAREONLY =	0x00000020;
const uint32_t TEX_CAPS_MIPMAP =		0x00000040;
const uint32_t TEX_CAPS_POW2 =			0x00000080;

const float CAMERA_RADIUS_UNIT = 2.0f;
const int MAX_CAMERA_RADIUS = 512;

enum TIMER_COMMAND { TIMER_RESET, TIMER_START, TIMER_STOP, TIMER_ADVANCE,
                     TIMER_GETABSOLUTETIME, TIMER_GETAPPTIME, TIMER_GETELAPSEDTIME };

struct __CameraData
{
	__CameraData()
	{
		Release();
	}
	void	Release()
	{
		vEye = XMFLOAT3(0, 0, 0);
		vAt = XMFLOAT3(0, 0, 0);
		vUp = XMFLOAT3(0, 1, 0);
		mtxView = XMFLOAT4X4(1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1);
		mtxViewInverse = XMFLOAT4X4(1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1);
		mtxProjection = XMFLOAT4X4(1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1);
		memset(&vp, 0, sizeof(D3D11_VIEWPORT));
	}
	XMFLOAT3 vEye;
	XMFLOAT3 vAt;
	XMFLOAT3 vUp;
	float fFOV;
	float fAspect;
	float fNP;
	float fFP;
	D3D11_VIEWPORT vp;
	XMFLOAT4X4 mtxView;
	XMFLOAT4X4 mtxViewInverse;
	XMFLOAT4X4 mtxProjection;
	float fFrustum[6][4];

	BOOL IsOutOfFrustum(const XMVECTOR& vPosition, float fRadius)
	{
		XMVECTOR vDist = XMVectorSubtract(XMLoadFloat3(&vEye), vPosition);
		float dist = XMVectorGetX(XMVector3Length(vDist));
		if(dist > fFP + fRadius) return TRUE;

		for(int p = 0; p < 6; p++)
		{
			if(fFrustum[p][0] * XMVectorGetX(vPosition) + 
			   fFrustum[p][1] * XMVectorGetY(vPosition) +
			   fFrustum[p][2] * XMVectorGetZ(vPosition) + 
			   fFrustum[p][3] <= -fRadius)
				return TRUE;
		}
		return FALSE;
	}
};

struct __RenderInfo
{
	int nShape;
	int nShape_Part;
	int nShape_Polygon;
	
	int nChr;
	int nChr_Part;
	int nChr_Polygon;
	int nChr_Plug;
	int	nChr_Plug_Polygon;

	int nTerrain_Polygon;
	int nTerrain_Tile_Polygon;

	int nAlpha_Polygon;
	
	int nTexture_32X32;
	int nTexture_64X64;
	int nTexture_128X128;
	int nTexture_256X256;
	int nTexture_512X512;
	int nTexture_Huge;
	int nTexture_OtherSize;
};

struct __ResrcInfo
{
	int nTexture_Loaded_32X32;
	int nTexture_Loaded_64X64;
	int nTexture_Loaded_128X128;
	int nTexture_Loaded_256X256;
	int nTexture_Loaded_512X512;
	int nTexture_Loaded_Huge;
	int nTexture_Loaded_OtherSize;
};

struct __Options
{
	int iUseShadow;
	int iTexLOD_Chr;
	int iTexLOD_Shape;
	int iTexLOD_Terrain;
	int iViewWidth;
	int iViewHeight;
	int iViewColorDepth;
	int iViewDist;
	int iEffectSndDist;

	bool bSndEnable;
	bool bSndDuplicated;
	bool bWindowCursor;
	bool bWindowMode;

	void InitDefault()
	{
		iUseShadow = true;
		iTexLOD_Chr = 0;
		iTexLOD_Shape = 0;
		iTexLOD_Terrain = 0;
		iViewColorDepth = 16;
		iViewWidth = 1024;
		iViewHeight = 768;
		iViewDist = 512;
		iEffectSndDist = 48;
		bSndEnable = 0;
		bSndDuplicated = false;
		bWindowCursor = true;
		bWindowMode = false;
	}
	__Options() { InitDefault(); }
};

class CN3Base
{
public:
    static ComPtr<ID3D11Device> s_pd3dDevice;
    static ComPtr<ID3D11DeviceContext> s_pd3dDeviceContext;
    static ComPtr<IDXGISwapChain> s_pSwapChain;
    static ComPtr<ID3D11RenderTargetView> s_pRenderTargetView;
    static ComPtr<ID3D11DepthStencilView> s_pDepthStencilView;
    
    static D3D11_VIEWPORT s_ViewPort;
    static D3D_FEATURE_LEVEL s_FeatureLevel;
    static DXGI_SWAP_CHAIN_DESC s_SwapChainDesc;

    static CN3ShaderMgr s_ShaderMgr;
    static CN3VertexBufferMgr s_VertexBufferMgr;
    static CN3TextureMgr s_TextureMgr;
    static CN3RenderStateMgr s_RenderStateMgr;

    static __CameraData				s_CameraData;
    static __ResrcInfo				s_ResrcInfo;
    static __Options				s_Options;
#ifdef _DEBUG
    static __RenderInfo				s_RenderInfo;
#endif
    static float					s_fFrmPerSec;
    static float					s_fSecPerFrm;
	
#ifdef _N3GAME
    static CN3SndMgr				s_SndMgr;
#endif
#ifdef _N3TOOL
    static CN3SndMgr				s_SndMgr;
#endif

    static CN3AlphaPrimitiveManager	s_AlphaMgr;

    static CN3Mng<class CN3Texture>		s_MngTex;
    static CN3Mng<class CN3Mesh>		s_MngMesh;
    static CN3Mng<class CN3VMesh>		s_MngVMesh;
    static CN3Mng<class CN3PMesh>		s_MngPMesh;
    static CN3Mng<class CN3Joint>		s_MngJoint;
    static CN3Mng<class CN3CPartSkins>	s_MngSkins;
    static CN3Mng<class CN3AnimControl>	s_MngAniCtrl;
    static CN3Mng<class CN3FXPMesh>		s_MngFXPMesh;
    static CN3Mng<class CN3FXShape>		s_MngFXShape;
    

protected:
    static std::string 				s_szPath;
    static HWND                     s_hWndBase;

protected:
    uint32_t							m_dwType;

public:
    std::string 					m_szName;

public:
    static float		TimeGet();
    static const std::string& 	PathGet() { return s_szPath; }
    static void			PathSet(const std::string& szPath);
	
    static void			RenderLines(const XMVECTOR* pvLines, int nCount, D3DCOLOR color);
    static void			RenderLines(const RECT& rc, D3DCOLOR color);
    static void			RenderLines(const __VertexXyzColor* pVerts, int nCount, D3DCOLOR color); 
	
    static float		TimerProcess( TIMER_COMMAND command );

    uint32_t				Type() { return m_dwType; }

    virtual void Release() = 0;
    void				SaveResrc();
    CN3Base();
    virtual ~CN3Base();
};

inline void _Convert2D_To_3DCoordinate(int ixScreen, int iyScreen, const XMFLOAT4X4& mtxView, const XMFLOAT4X4& mtxProj, const D3D11_VIEWPORT& vp, __Vector3& vPos, __Vector3& vDir)
{
    float x = (2.0f * (float)ixScreen / vp.Width - 1.0f) / mtxProj._11;
    float y = (1.0f - 2.0f * (float)iyScreen / vp.Height) / mtxProj._22;
    
    XMVECTOR vNear = XMVectorSet(x, y, 0.0f, 1.0f);
    XMVECTOR vFar = XMVectorSet(x, y, 1.0f, 1.0f);
    
    XMMATRIX mProj = XMLoadFloat4x4(&mtxProj);
    XMMATRIX mView = XMLoadFloat4x4(&mtxView);
    XMMATRIX mInvProj = XMMatrixInverse(nullptr, mProj);
    XMMATRIX mInvView = XMMatrixInverse(nullptr, mView);
    
    XMVECTOR vNearWorld = XMVector3TransformCoord(XMVector3TransformCoord(vNear, mInvProj), mInvView);
    XMVECTOR vFarWorld = XMVector3TransformCoord(XMVector3TransformCoord(vFar, mInvProj), mInvView);
    
    XMStoreFloat3(&vPos.v, vNearWorld);
    XMVECTOR vDirVec = XMVector3Normalize(XMVectorSubtract(vFarWorld, vNearWorld));
    XMStoreFloat3(&vDir.v, vDirVec);
}

inline POINT _Convert3D_To_2DCoordinate(const __Vector3& vPos3D, const XMFLOAT4X4& mtxView, const XMFLOAT4X4& mtxProj, float fScreenWidth, float fScreenHeight)
{
    XMVECTOR vPos = XMLoadFloat3(&vPos3D.v);
    XMMATRIX mView = XMLoadFloat4x4(&mtxView);
    XMMATRIX mProj = XMLoadFloat4x4(&mtxProj);
    
    XMVECTOR vProj = XMVector3TransformCoord(XMVector3TransformCoord(vPos, mView), mProj);
    
    POINT pt;
    pt.x = (LONG)((vProj.m128_f32[0] + 1.0f) * 0.5f * fScreenWidth);
    pt.y = (LONG)((1.0f - vProj.m128_f32[1]) * 0.5f * fScreenHeight);
    return pt;
}

#include "N3Mng.h"
#include "N3ShaderMgr.h"
#include "N3VertexBufferMgr.h"
#include "N3TextureMgr.h"
#include "N3RenderStateMgr.h"
#include "N3SndMgr.h"

#endif
