#include "StdAfxBase.h"
#include "N3Mesh.h"
#include "N3VMesh.h"
#include "N3PMesh.h"
#include "N3FXPMesh.h"
#include "N3FXShape.h"
#include "N3Chr.h"
#include "N3Base.h"
#include "mmsystem.h"
#include <d3d11.h>
#include <DirectXMath.h>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

ComPtr<ID3D11Device> CN3Base::s_pd3dDevice = nullptr;
ComPtr<ID3D11DeviceContext> CN3Base::s_pd3dDeviceContext = nullptr;
ComPtr<IDXGISwapChain> CN3Base::s_pSwapChain = nullptr;
ComPtr<ID3D11RenderTargetView> CN3Base::s_pRenderTargetView = nullptr;
ComPtr<ID3D11DepthStencilView> CN3Base::s_pDepthStencilView = nullptr;

D3D11_VIEWPORT CN3Base::s_ViewPort = {};
D3D_FEATURE_LEVEL CN3Base::s_FeatureLevel = D3D_FEATURE_LEVEL_11_0;
DXGI_SWAP_CHAIN_DESC CN3Base::s_SwapChainDesc = {};

float CN3Base::s_fFrmPerSec				= 30.0f;
float CN3Base::s_fSecPerFrm				= 1.0f/30.0f;
HWND CN3Base::s_hWndBase				= NULL;

std::string CN3Base::s_szPath;

__CameraData CN3Base::s_CameraData;
__ResrcInfo CN3Base::s_ResrcInfo;
__Options CN3Base::s_Options;
#ifdef _DEBUG
__RenderInfo CN3Base::s_RenderInfo;
#endif

#ifdef _N3GAME
CN3SndMgr CN3Base::s_SndMgr;
#endif
#ifdef _N3TOOL
CN3SndMgr CN3Base::s_SndMgr;
#endif

CN3Mng<CN3Texture>		CN3Base::s_MngTex;
CN3Mng<CN3Mesh>			CN3Base::s_MngMesh;
CN3Mng<CN3VMesh>		CN3Base::s_MngVMesh;
CN3Mng<CN3PMesh>		CN3Base::s_MngPMesh;
CN3Mng<CN3Joint>		CN3Base::s_MngJoint;
CN3Mng<CN3CPartSkins>	CN3Base::s_MngSkins;
CN3Mng<CN3AnimControl>	CN3Base::s_MngAniCtrl;
CN3Mng<CN3FXPMesh>		CN3Base::s_MngFXPMesh;
CN3Mng<CN3FXShape>		CN3Base::s_MngFXShape;

CN3AlphaPrimitiveManager	CN3Base::s_AlphaMgr;

CN3ShaderMgr CN3Base::s_ShaderMgr;
CN3VertexBufferMgr CN3Base::s_VertexBufferMgr;
CN3TextureMgr CN3Base::s_TextureMgr;
CN3RenderStateMgr CN3Base::s_RenderStateMgr;

CN3Base::CN3Base()
{
}

CN3Base::~CN3Base()
{
    Release();
}

void CN3Base::Release()
{
	m_szName = "";
}

#ifdef _N3TOOL
void CN3Base::SaveResrc()
{
	s_MngTex.SaveToFiles();
	s_MngMesh.SaveToFiles();
	s_MngPMesh.SaveToFiles();
	s_MngVMesh.SaveToFiles();
	
	s_MngJoint.SaveToFiles();
	s_MngSkins.SaveToFiles();
	s_MngAniCtrl.SaveToFiles();

	s_MngFXPMesh.SaveToFiles();
	s_MngFXShape.SaveToFiles();
}
#endif

float CN3Base::TimerProcess( TIMER_COMMAND command )
{
    static BOOL     m_bTimerInitialized = FALSE;
    static BOOL     m_bUsingQPF         = FALSE;
    static LONGLONG m_llQPFTicksPerSec  = 0;

    if( FALSE == m_bTimerInitialized )
    {
        m_bTimerInitialized = TRUE;

        LARGE_INTEGER qwTicksPerSec;
        m_bUsingQPF = QueryPerformanceFrequency( &qwTicksPerSec );
        if( m_bUsingQPF )
            m_llQPFTicksPerSec = qwTicksPerSec.QuadPart;
    }

    if( m_bUsingQPF )
    {
        static LONGLONG m_llStopTime        = 0;
        static LONGLONG m_llLastElapsedTime = 0;
        static LONGLONG m_llBaseTime        = 0;
        double fTime;
        double fElapsedTime;
        LARGE_INTEGER qwTime;
        
        if( m_llStopTime != 0 && command != TIMER_START && command != TIMER_GETABSOLUTETIME)
            qwTime.QuadPart = m_llStopTime;
        else
            QueryPerformanceCounter( &qwTime );

        if( command == TIMER_GETELAPSEDTIME )
        {
            fElapsedTime = (double) ( qwTime.QuadPart - m_llLastElapsedTime ) / (double) m_llQPFTicksPerSec;
            m_llLastElapsedTime = qwTime.QuadPart;
            return (FLOAT) fElapsedTime;
        }
    
        if( command == TIMER_GETAPPTIME )
        {
            double fAppTime = (double) ( qwTime.QuadPart - m_llBaseTime ) / (double) m_llQPFTicksPerSec;
            return (FLOAT) fAppTime;
        }
    
        if( command == TIMER_RESET )
        {
            m_llBaseTime        = qwTime.QuadPart;
            m_llLastElapsedTime = qwTime.QuadPart;
            return 0.0f;
        }
    
        if( command == TIMER_START )
        {
            m_llBaseTime += qwTime.QuadPart - m_llStopTime;
            m_llStopTime = 0;
            m_llLastElapsedTime = qwTime.QuadPart;
            return 0.0f;
        }
    
        if( command == TIMER_STOP )
        {
            m_llStopTime = qwTime.QuadPart;
            m_llLastElapsedTime = qwTime.QuadPart;
            return 0.0f;
        }
    
        if( command == TIMER_ADVANCE )
        {
            m_llStopTime += m_llQPFTicksPerSec/10;
            return 0.0f;
        }

        if( command == TIMER_GETABSOLUTETIME )
        {
            fTime = qwTime.QuadPart / (double) m_llQPFTicksPerSec;
            return (FLOAT) fTime;
        }

        return -1.0f;
    }
    else
    {
        static double m_fLastElapsedTime  = 0.0;
        static double m_fBaseTime         = 0.0;
        static double m_fStopTime         = 0.0;
        double fTime;
        double fElapsedTime;
        
        if( m_fStopTime != 0.0 && command != TIMER_START && command != TIMER_GETABSOLUTETIME)
            fTime = m_fStopTime;
        else
            fTime = timeGetTime() * 0.001;
    
        if( command == TIMER_GETELAPSEDTIME )
        {   
            fElapsedTime = (double) (fTime - m_fLastElapsedTime);
            m_fLastElapsedTime = fTime;
            return (FLOAT) fElapsedTime;
        }
    
        if( command == TIMER_GETAPPTIME )
        {
            return (FLOAT) (fTime - m_fBaseTime);
        }
    
        if( command == TIMER_RESET )
        {
            m_fBaseTime         = fTime;
            m_fLastElapsedTime  = fTime;
            return 0.0f;
        }
    
        if( command == TIMER_START )
        {
            m_fBaseTime += fTime - m_fStopTime;
            m_fStopTime = 0.0f;
            m_fLastElapsedTime  = fTime;
            return 0.0f;
        }
    
        if( command == TIMER_STOP )
        {
            m_fStopTime = fTime;
            return 0.0f;
        }
    
        if( command == TIMER_ADVANCE )
        {
            m_fStopTime += 0.1f;
            return 0.0f;
        }

        if( command == TIMER_GETABSOLUTETIME )
        {
            return (FLOAT) fTime;
        }

        return -1.0f;
    }
}

void CN3Base::PathSet(const std::string& szPath)
{
	s_szPath = szPath;
	if(s_szPath.size() <= 0) return;

	for(size_t i = 0; i < s_szPath.size(); i++)
	{
		s_szPath[i] = (char)tolower((unsigned char)s_szPath[i]);
	}
	if(s_szPath.size() > 1)
	{
		if(s_szPath[s_szPath.size()-1] != '\\') s_szPath += '\\';
	}
}

void CN3Base::RenderLines(const XMVECTOR* pvLines, int nCount, D3DCOLOR color)
{
    if (nullptr == s_pd3dDeviceContext || nullptr == pvLines || nCount <= 0) return;

    struct LineVertex
    {
        XMFLOAT3 pos;
        D3DCOLOR color;
    };

    std::vector<LineVertex> vertices;
    vertices.reserve(nCount);

    for (int i = 0; i < nCount; ++i)
    {
        LineVertex v;
        XMStoreFloat3(&v.pos, pvLines[i]);
        v.color = color;
        vertices.push_back(v);
    }

    D3D11_BUFFER_DESC bd;
    ZeroMemory(&bd, sizeof(bd));
    bd.Usage = D3D11_USAGE_DEFAULT;
    bd.ByteWidth = sizeof(LineVertex) * nCount;
    bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bd.CPUAccessFlags = 0;

    D3D11_SUBRESOURCE_DATA InitData;
    ZeroMemory(&InitData, sizeof(InitData));
    InitData.pSysMem = vertices.data();

    ComPtr<ID3D11Buffer> pVertexBuffer;
    HRESULT hr = s_pd3dDevice->CreateBuffer(&bd, &InitData, pVertexBuffer.GetAddressOf());
    if (FAILED(hr))
        return;

    UINT stride = sizeof(LineVertex);
    UINT offset = 0;
    s_pd3dDeviceContext->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride, &offset);
    s_pd3dDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST);

    s_pd3dDeviceContext->Draw(nCount, 0);
}

void CN3Base::RenderLines(const RECT& rc, D3DCOLOR color)
{
    XMVECTOR lines[5];
    lines[0] = XMVectorSet((float)rc.left, (float)rc.top, 0.0f, 1.0f);
    lines[1] = XMVectorSet((float)rc.right, (float)rc.top, 0.0f, 1.0f);
    lines[2] = XMVectorSet((float)rc.right, (float)rc.bottom, 0.0f, 1.0f);
    lines[3] = XMVectorSet((float)rc.left, (float)rc.bottom, 0.0f, 1.0f);
    lines[4] = XMVectorSet((float)rc.left, (float)rc.top, 0.0f, 1.0f);

    RenderLines(lines, 5, color);
}

void CN3Base::RenderLines(const __VertexXyzColor* pVerts, int nCount, D3DCOLOR color)
{
    if (!pVerts || nCount == 0) return;
    
    std::vector<XMVECTOR> lines(nCount);
    for (int i = 0; i < nCount; i++)
    {
        lines[i] = XMVectorSet(pVerts[i].x, pVerts[i].y, pVerts[i].z, 1.0f);
    }
    RenderLines(lines.data(), nCount, color);
}

float CN3Base::TimeGet()
{
	static bool bInit = false;
	static bool bUseHWTimer = FALSE;
	static LARGE_INTEGER nTime, nFrequency;
	
	if(bInit == false)
	{
		if(TRUE == ::QueryPerformanceCounter(&nTime))
		{
			::QueryPerformanceFrequency(&nFrequency);
			bUseHWTimer = TRUE;
		}
		else 
		{
			bUseHWTimer = FALSE;
		}

		bInit = true;
	}

	if(bUseHWTimer)
	{
		::QueryPerformanceCounter(&nTime);
		return (float)((double)(nTime.QuadPart)/(double)nFrequency.QuadPart);
	}

	return (float)timeGetTime();
}
