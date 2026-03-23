#include "StdAfxBase.h"
#include "Pick.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CPick::CPick()
{
}

CPick::~CPick()
{
}

void CPick::SetPickXY(long x, long y)
{
    XMMATRIX matProj = XMLoadFloat4x4(&CN3Base::s_CameraData.mtxProj);

    XMFLOAT3 v;
    v.x =  ( ( ( 2.0f * x ) / (CN3Base::s_CameraData.vp.Width) ) - 1 ) / matProj._11;
    v.y = -( ( ( 2.0f * y ) / (CN3Base::s_CameraData.vp.Height) ) - 1 ) / matProj._22;
    v.z =  1.0f;

    XMMATRIX matView = XMLoadFloat4x4(&CN3Base::s_CameraData.mtxView);
    XMMATRIX m = XMMatrixInverse(nullptr, matView);

    XMVECTOR vDir = XMVectorSet(v.x, v.y, v.z, 0.0f);
    XMVECTOR vOrig = XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);
    
    XMVECTOR vDirWorld = XMVector3TransformNormal(vDir, m);
    XMVECTOR vOrigWorld = XMVector3TransformCoord(vOrig, m);
    
    XMStoreFloat3(&m_vPickRayDir, XMVector3Normalize(vDirWorld));
    XMStoreFloat3(&m_vPickRayOrig, vOrigWorld);
}

BOOL CPick::PickByBox(__Vector3 &vMin, __Vector3 &vMax, __Vector3& vIntersect)
{
	m_MeshBox.Create_Cube(vMin, vMax);

	__VertexT1* pVs = m_MeshBox.Vertices();
	if(pVs == nullptr) return FALSE;

	float fT, fU, fV;
	__Vector3 vTri[3];
	for(int j = 0; j < 12; j++)
	{
		vTri[0].Set(pVs[j*3+0].x, pVs[j*3+0].y, pVs[j*3+0].z);
		vTri[1].Set(pVs[j*3+1].x, pVs[j*3+1].y, pVs[j*3+1].z);
		vTri[2].Set(pVs[j*3+2].x, pVs[j*3+2].y, pVs[j*3+2].z);

		if(this->IntersectTriangle(vTri[0], vTri[1], vTri[2], fT, fU, fV, &vIntersect) == TRUE) return TRUE;
	}

	return FALSE;
}
