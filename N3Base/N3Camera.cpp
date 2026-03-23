#include "StdAfxBase.h"
#include "N3Camera.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3Camera::CN3Camera()
{
	m_dwType |= OBJ_CAMERA;

	m_Data.Release();
	m_Data.vEye = m_vPos = __Vector3(15,5,-15);
	m_Data.vAt = m_vAt = __Vector3(0,0,0);
	m_Data.vUp = m_vScale = __Vector3(0,1,0);

	m_Data.fFOV = XMConvertToRadians(55.0f);
	m_Data.fNP = 0.7f;
	m_Data.fFP = 512.0f;

	m_bFogUse = TRUE;
	m_FogColor = D3DCOLOR_ARGB(255,255,255,255);

	m_fRadianX = 0.0f;
	m_bOrtho = false;
}

CN3Camera::~CN3Camera()
{
}

void CN3Camera::Release()
{
	m_Data.Release();
	m_Data.vEye = m_vPos = __Vector3(15,5,-15);
	m_Data.vAt = m_vAt = __Vector3(0,0,0);
	m_Data.vUp = m_vScale = __Vector3(0,1,0);

	m_Data.fFOV = XMConvertToRadians(55.0f);
	m_Data.fNP = 0.7f;
	m_Data.fFP = 512.0f;

	m_bFogUse = FALSE;
	m_FogColor = D3DCOLOR_ARGB(255,255,255,255);

	m_fRadianX = 0.0f;

	CN3Transform::Release();
}

bool CN3Camera::Load(HANDLE hFile)
{
	CN3Transform::Load(hFile);

	DWORD dwRWC = 0;
	ReadFile(hFile, &m_vAt, sizeof(__Vector3), &dwRWC, NULL);
	ReadFile(hFile, &m_Data, sizeof(__CameraData), &dwRWC, NULL);
	ReadFile(hFile, &m_bFogUse, 4, &dwRWC, NULL);
	ReadFile(hFile, &m_FogColor, 4, &dwRWC, NULL);

	return true;
}

#ifdef _N3TOOL
BOOL CN3Camera::MoveByWindowMessage(MSG* pMsg)
{
	if (pMsg->message == WM_MOUSEWHEEL)
	{
		int16_t zDelta = (int16_t)((pMsg->wParam>>16)&0x0000ffff);
		float fD = (m_vPos - m_vAt).Magnitude();
		float fzD = fD * zDelta * 0.001f;
		bool bSmall = false;
#ifdef _N3INDOOR
		if (0.0f < fzD && fzD < 0.6f)
		{
			fzD = 0.6f;
			bSmall = true;
		}
		if (0.0f > fzD && fzD > -0.6f)
		{
			fzD = -0.6f;
			bSmall = true;
		}
#endif 
		this->MoveStraight(fzD, bSmall);
		this->Apply();
		return TRUE;
	}
	else if (pMsg->message == WM_KEYDOWN)
	{
		switch(pMsg->wParam)
		{
		case VK_UP: { __Vector3 vDir = m_vAt - m_vPos; vDir.Normalize(); this->Move(vDir*10.0f); this->Apply(); return TRUE; }
			break;
		case VK_DOWN: { __Vector3 vDir = m_vAt - m_vPos; vDir.Normalize(); this->Move(vDir*-10.0f); this->Apply(); return TRUE; }
			break;
		case VK_RIGHT: { this->Rotate(0, -0.1f); this->Apply(); return TRUE; }
			break;
		case VK_LEFT: { this->Rotate(0, 0.1f); this->Apply(); return TRUE; }
			break;
		case '0':
		case '1':
		case '2':
		case '3':
		case '4':
		case '5':
		case '6':
		case '7':
		case '8':
		case '9':
			{
				static __Vector3 vEyes[10] = { m_vPos, m_vPos, m_vPos, m_vPos, m_vPos, m_vPos, m_vPos, m_vPos, m_vPos, m_vPos };
				static __Vector3 vAts[10] = { m_vAt, m_vAt, m_vAt, m_vAt, m_vAt, m_vAt, m_vAt, m_vAt, m_vAt, m_vAt};
				static __Vector3 vUps[10] = { m_vScale, m_vScale, m_vScale, m_vScale, m_vScale, m_vScale, m_vScale, m_vScale, m_vScale, m_vScale };
				
				int nCamIndex = pMsg->wParam - '0';

				if (::_IsKeyDown(VK_CONTROL))
				{
					vEyes[nCamIndex] = m_vPos;
					vAts[nCamIndex] = m_vAt;
					vUps[nCamIndex] = m_vScale;
					return FALSE;
				}
				else
				{
					this->EyePosSet(vEyes[nCamIndex]);
					this->AtPosSet(vAts[nCamIndex]);
					this->UpVectorSet(vUps[nCamIndex]);
					this->Apply();
					return TRUE;
				}
			}
			break;
		}
	}
	else if(::_IsKeyDown(VK_MENU))
	{
		static POINT ptPrev;
	
		POINT point = { (int16_t)LOWORD(pMsg->lParam), (int16_t)HIWORD(pMsg->lParam) };
		POINT ptDelta = { point.x - ptPrev.x, point.y - ptPrev.y };

		switch(pMsg->message)
		{
		case WM_LBUTTONDOWN:
		case WM_RBUTTONDOWN:
		case WM_MBUTTONDOWN:
			{
				ptPrev.x = int16_t(LOWORD(pMsg->lParam));
				ptPrev.y = int16_t(HIWORD(pMsg->lParam));
				return TRUE;
			}
			break;
		case WM_LBUTTONUP:
		case WM_RBUTTONUP:
		case WM_MBUTTONUP:
			{
				return TRUE;
			}
			break;
		case WM_MOUSEMOVE:
			{
				uint32_t nFlags = pMsg->wParam;
				ptPrev = point;

				if(	(nFlags & MK_LBUTTON) && (nFlags & MK_MBUTTON) )
				{
					float fZoom = (float)(ptDelta.x)/500.0f;
					this->Zoom(fZoom);
					this->Apply();
					return TRUE;
				}
				else if((nFlags & MK_LBUTTON) )
				{
					float fRX = (float)(ptDelta.y)/200.0f;
					float fRY = -(float)(ptDelta.x)/200.0f;
					this->LookAround(fRX, -fRY);
					this->Apply();
					return TRUE;
				}
				else if((nFlags & MK_RBUTTON) )
				{
					float fRX = (float)(ptDelta.y)/200.0f;
					float fRY = (float)(ptDelta.x)/200.0f;
					this->Rotate(fRX, -fRY);
					this->Apply();
					return TRUE;
				}
				else if((nFlags & MK_MBUTTON) )
				{
					__Vector3 vDelta = m_vPos - m_vAt;
					float fDelta = vDelta.Magnitude() * 0.002f / m_Data.fFOV;
					__Vector3 vD1;
					vD1.Set(-(float)(ptDelta.x), (float)(ptDelta.y), 0 );

					vD1 *= fDelta;

					this->MovePlane(vD1.x, -vD1.y);
					this->Apply();
					return TRUE;
				}
			}
		default:
			return FALSE;
		}
	}

	return FALSE;
}
#endif

#ifdef _N3TOOL
void CN3Camera::Zoom(float fDelta)
{
	__Vector3 vD = m_vAt - m_vPos;

	float fD2 = sqrtf(vD.Magnitude());
	fDelta *= fD2 / 5.0f;

	__Vector3 vPos = m_vPos + vD * fDelta;
	float fDist = (vPos - m_Data.vAt).Magnitude();
#ifndef _N3INDOOR
	if(fDist < 0.3f) return;
	else if(fDist > m_Data.fFP * 2.0f) return;
#endif

	m_vPos = vPos;
#ifdef _N3INDOOR
	if (fDist <6.6f)
		m_vAt = m_vAt + vD * fDelta;
#endif	
}
#endif

void CN3Camera::Rotate(float fRadianX, float fRadianY)
{
	__Matrix44 mtx;
	mtx.RotationY(fRadianY);

	__Vector3 v1 = m_vAt - m_vPos, v2;
	v1 *= mtx;
	m_vScale *= mtx;

	v2.Cross(v1, m_vScale);
	__Quaternion qt;
	qt.RotationAxis(v2, fRadianX);
	mtx = qt;

	v1 *= mtx;
	m_vScale *= mtx;

	m_vAt = m_vPos + v1;
}

#ifdef _N3TOOL
void CN3Camera::LookAround(float fRadianX, float fRadianY)
{
	__Matrix44 mtx;
	__Vector3 v1, v2;
	__Quaternion qt;

	v1 = m_vPos - m_vAt;
	mtx.RotationY(fRadianY);
	v1 *= mtx;
	m_vScale *= mtx;

	v2.Cross(v1, m_vScale);
	qt.RotationAxis(v2, fRadianX);
	mtx = qt;
	
	v1 *= mtx;
	m_vScale *= mtx;

	m_vPos = m_vAt + v1;
}
#endif

#ifdef _N3TOOL
void CN3Camera::Move(const __Vector3& vDelta)
{
	m_vPos += vDelta;
	m_vAt += vDelta;
}
#endif

#ifdef _N3TOOL
void CN3Camera::MoveStraight(float fDistance, bool bSmall)
{
	__Vector3 vDelta = m_vAt - m_vPos;
	vDelta.Normalize();
	m_vPos += vDelta * fDistance;
#ifdef _N3INDOOR
	if (bSmall)
		m_vAt += vDelta * fDistance;
#endif 
}
#endif

#ifdef _N3TOOL
void CN3Camera::MovePlane(float fX, float fY)
{
	__Vector3 vDir = m_vAt - m_vPos;
	vDir.Normalize();

	__Vector3 vHoriz;
	vHoriz.Cross(m_vScale, vDir);
	vHoriz.Normalize();
	
	__Vector3 vDown;
	vDown.Cross(vHoriz, vDir);
	vDown.Normalize();
	m_vScale = vDown*(-1);

	__Vector3 vMove = (vHoriz*fX) + (vDown*fY);
	
	m_vPos += vMove;
	m_vAt += vMove;
}
#endif

#ifdef _N3TOOL
bool CN3Camera::Save(HANDLE hFile)
{
	CN3Transform::Save(hFile);

	DWORD dwRWC = 0;
	WriteFile(hFile, &m_vAt, sizeof(__Vector3), &dwRWC, NULL);
	WriteFile(hFile, &m_Data, sizeof(__CameraData), &dwRWC, NULL);
	WriteFile(hFile, &m_bFogUse, 4, &dwRWC, NULL);
	WriteFile(hFile, &m_FogColor, 4, &dwRWC, NULL);

	return true;
}
#endif

void CN3Camera::Apply()
{
	XMStoreFloat4x4(&s_CameraData.mtxView, XMLoadFloat4x4(&m_Data.mtxView));
	XMStoreFloat4x4(&s_CameraData.mtxProjection, XMLoadFloat4x4(&m_Data.mtxProjection));
	memcpy(&(CN3Base::s_CameraData), &m_Data, sizeof(__CameraData));

	s_RenderStateMgr.SetFogEnabled(m_bFogUse);
	s_RenderStateMgr.SetFogColor(m_FogColor);

	float fFogDensity = 1.0f / (0.37f*m_Data.fFP);
	float fFogStart = m_Data.fFP * 0.75f;
	float fFogEnd = m_Data.fFP;

	s_RenderStateMgr.SetFogStart(fFogStart);
	s_RenderStateMgr.SetFogEnd(fFogEnd);
	s_RenderStateMgr.SetFogDensity(fFogDensity);
}

void CN3Camera::Render(float fUnitSize)
{
}

void CN3Camera::Tick(float fFrm)
{
	CN3Transform::Tick(fFrm);

	m_Data.vEye = m_vPos.v;
	m_Data.vAt  = m_vAt.v;
	m_Data.vUp  = m_vScale.v;

	XMVECTOR vEye = XMLoadFloat3(&m_Data.vEye);
	XMVECTOR vAt = XMLoadFloat3(&m_Data.vAt);
	XMVECTOR vUp = XMLoadFloat3(&m_Data.vUp);
	
	XMMATRIX mtxView = XMMatrixLookAtLH(vEye, vAt, vUp);
	XMStoreFloat4x4(&m_Data.mtxView, mtxView);
	XMMATRIX mtxViewInverse = XMMatrixInverse(nullptr, mtxView);
	XMStoreFloat4x4(&m_Data.mtxViewInverse, mtxViewInverse);
	
	m_Data.vp = s_ViewPort;
	
	m_Data.fAspect = (float)m_Data.vp.Width / (float)m_Data.vp.Height;
	if(m_bOrtho)
	{
		__Vector3 vAtTmp, vEyeTmp;
		vAtTmp.v = m_Data.vAt;
		vEyeTmp.v = m_Data.vEye;
		float fL = (vAtTmp - vEyeTmp).Magnitude() / 2.0f;
		XMMATRIX mtxProj = XMMatrixOrthographicLH(fL, fL / m_Data.fAspect, m_Data.fNP * (1.0f + fL / 1000.0f), m_Data.fFP);
		XMStoreFloat4x4(&m_Data.mtxProjection, mtxProj);
	}
	else
	{
		XMMATRIX mtxProj = XMMatrixPerspectiveFovLH(m_Data.fFOV, m_Data.fAspect, m_Data.fNP, m_Data.fFP);
		XMStoreFloat4x4(&m_Data.mtxProjection, mtxProj);
	}

	XMMATRIX mtx = XMMatrixMultiply(XMLoadFloat4x4(&m_Data.mtxView), XMLoadFloat4x4(&m_Data.mtxProjection));
	XMFLOAT4X4 mtxStore;
	XMStoreFloat4x4(&mtxStore, mtx);
	
	float frustum [6][4];
	frustum[0][0] = mtxStore._14 - mtxStore._11;
	frustum[0][1] = mtxStore._24 - mtxStore._21;
	frustum[0][2] = mtxStore._34 - mtxStore._31;
	frustum[0][3] = mtxStore._44 - mtxStore._41;

	float t = sqrt( frustum[0][0] * frustum[0][0] + frustum[0][1] * frustum[0][1] + frustum[0][2] * frustum[0][2] );
	frustum[0][0] /= t;
	frustum[0][1] /= t;
	frustum[0][2] /= t;
	frustum[0][3] /= t;

	frustum[1][0] = mtxStore._14 + mtxStore._11;
	frustum[1][1] = mtxStore._24 + mtxStore._21;
	frustum[1][2] = mtxStore._34 + mtxStore._31;
	frustum[1][3] = mtxStore._44 + mtxStore._41;

	t = sqrt( frustum[1][0] * frustum[1][0] + frustum[1][1] * frustum[1][1] + frustum[1][2] * frustum[1][2] );
	frustum[1][0] /= t;
	frustum[1][1] /= t;
	frustum[1][2] /= t;
	frustum[1][3] /= t;

	frustum[2][0] = mtxStore._14 + mtxStore._12;
	frustum[2][1] = mtxStore._24 + mtxStore._22;
	frustum[2][2] = mtxStore._34 + mtxStore._32;
	frustum[2][3] = mtxStore._44 + mtxStore._42;

	t = sqrt( frustum[2][0] * frustum[2][0] + frustum[2][1] * frustum[2][1] + frustum[2][2] * frustum[2][2] );
	frustum[2][0] /= t;
	frustum[2][1] /= t;
	frustum[2][2] /= t;
	frustum[2][3] /= t;

	frustum[3][0] = mtxStore._14 - mtxStore._12;
	frustum[3][1] = mtxStore._24 - mtxStore._22;
	frustum[3][2] = mtxStore._34 - mtxStore._32;
	frustum[3][3] = mtxStore._44 - mtxStore._42;

	t = sqrt( frustum[3][0] * frustum[3][0] + frustum[3][1] * frustum[3][1] + frustum[3][2] * frustum[3][2] );
	frustum[3][0] /= t;
	frustum[3][1] /= t;
	frustum[3][2] /= t;
	frustum[3][3] /= t;

	frustum[4][0] = mtxStore._14 - mtxStore._13;
	frustum[4][1] = mtxStore._24 - mtxStore._23;
	frustum[4][2] = mtxStore._34 - mtxStore._33;
	frustum[4][3] = mtxStore._44 - mtxStore._43;

	t = sqrt( frustum[4][0] * frustum[4][0] + frustum[4][1] * frustum[4][1] + frustum[4][2] * frustum[4][2] );
	frustum[4][0] /= t;
	frustum[4][1] /= t;
	frustum[4][2] /= t;
	frustum[4][3] /= t;

	frustum[5][0] = mtxStore._14 + mtxStore._13;
	frustum[5][1] = mtxStore._24 + mtxStore._23;
	frustum[5][2] = mtxStore._34 + mtxStore._33;
	frustum[5][3] = mtxStore._44 + mtxStore._43;

	t = sqrt( frustum[5][0] * frustum[5][0] + frustum[5][1] * frustum[5][1] + frustum[5][2] * frustum[5][2] );
	frustum[5][0] /= t;
	frustum[5][1] /= t;
	frustum[5][2] /= t;
	frustum[5][3] /= t;

	memcpy(m_Data.fFrustum, frustum, sizeof(float)*6*4);
}

void CN3Camera::LookAt(const __Vector3 &vEye, __Vector3 &vAt, __Vector3 &vUp)
{
	m_vPos = vEye;
	m_vAt = vAt;
	m_vScale = vUp;
}
