#include "StdAfxBase.h"
#include "N3Transform.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3Transform::CN3Transform()
{
    m_dwType |= OBJ_TRANSFORM;

    m_vPos.Set(0,0,0);
    m_vScale.Set(1,1,1);
    m_qRot.Identity();
    XMStoreFloat4x4(&m_Matrix.m, XMMatrixIdentity());

    m_fFrmCur = 0;
    m_fFrmWhole = 0;
}

CN3Transform::~CN3Transform()
{
}

void CN3Transform::Release()
{
    m_vPos.Set(0,0,0);
    m_vScale.Set(1,1,1);
    m_qRot.Identity();
    XMStoreFloat4x4(&m_Matrix.m, XMMatrixIdentity());

    m_fFrmCur = 0;
    m_fFrmWhole = 0;

    m_KeyPos.Release();
    m_KeyRot.Release();
    m_KeyScale.Release();

    CN3Base::Release();
}

bool CN3Transform::Load(HANDLE hFile)
{
    CN3BaseFileAccess::Load(hFile);

    DWORD dwRWC = 0;
    ReadFile(hFile, &m_vPos, sizeof(__Vector3), &dwRWC, NULL);
    ReadFile(hFile, &m_qRot, sizeof(__Quaternion), &dwRWC, NULL);
    ReadFile(hFile, &m_vScale, sizeof(__Vector3), &dwRWC, NULL);

    m_KeyPos.Load(hFile);
    m_KeyRot.Load(hFile);
    m_KeyScale.Load(hFile);

    m_fFrmCur = 0;
    m_fFrmWhole = 0;

    float fFrmWhole = 0;
    
    fFrmWhole = m_KeyPos.Count() * m_KeyPos.SamplingRate() / 30.0f;
    if(fFrmWhole > m_fFrmWhole) m_fFrmWhole = fFrmWhole;
    fFrmWhole = m_KeyRot.Count() * m_KeyRot.SamplingRate() / 30.0f;
    if(fFrmWhole > m_fFrmWhole) m_fFrmWhole = fFrmWhole;
    fFrmWhole = m_KeyScale.Count() * m_KeyScale.SamplingRate() / 30.0f;
    if(fFrmWhole > m_fFrmWhole) m_fFrmWhole = fFrmWhole;

    this->ReCalcMatrix();

    return true;
}

#ifdef _N3TOOL
bool CN3Transform::Save(HANDLE hFile)
{
    CN3BaseFileAccess::Save(hFile);

    DWORD dwRWC = 0;
    WriteFile(hFile, &m_vPos, sizeof(__Vector3), &dwRWC, NULL);
    WriteFile(hFile, &m_qRot, sizeof(__Quaternion), &dwRWC, NULL);
    WriteFile(hFile, &m_vScale, sizeof(__Vector3), &dwRWC, NULL);

    m_KeyPos.Save(hFile);
    m_KeyRot.Save(hFile);
    m_KeyScale.Save(hFile);

    return true;
}
#endif

void CN3Transform::Tick(float fFrm)
{
    if(FRAME_SELFPLAY == fFrm)
    {
        m_fFrmCur += s_fSecPerFrm;
        if(m_fFrmCur < 0) m_fFrmCur = 0.0f;
        if(m_fFrmCur >= m_fFrmWhole) m_fFrmCur = 0.0f;
        fFrm = m_fFrmCur;
    }
    else
    {
        m_fFrmCur = fFrm;
    }

    bool bNeedReCalcMatrix = this->TickAnimationKey(m_fFrmCur);
    
    if(m_dwType & OBJ_JOINT) return;

    if(bNeedReCalcMatrix) this->ReCalcMatrix();
}

void CN3Transform::ReCalcMatrix()
{
    XMMATRIX mScale = XMMatrixScaling(m_vScale.x, m_vScale.y, m_vScale.z);
    XMMATRIX mRot = XMMatrixRotationQuaternion(XMLoadFloat4((XMFLOAT4*)&m_qRot));
    XMMATRIX mTrans = XMMatrixTranslation(m_vPos.x, m_vPos.y, m_vPos.z);
    
    XMMATRIX mResult = XMMatrixMultiply(mScale, mRot);
    mResult = XMMatrixMultiply(mResult, mTrans);
    XMStoreFloat4x4(&m_Matrix.m, mResult);
}

bool CN3Transform::TickAnimationKey(float fFrm)
{
    int nKCP = m_KeyPos.Count();
    int nKCR = m_KeyRot.Count();
    int nKCS = m_KeyScale.Count();
    if(nKCP <= 0 && nKCR <= 0 && nKCS <= 0) return false;

    bool bNeedReCalcMatrix = false;
    if(m_KeyPos.DataGet(fFrm, m_vPos) == true) bNeedReCalcMatrix = true;
    if(m_KeyRot.DataGet(fFrm, m_qRot) == true) bNeedReCalcMatrix = true;
    if(m_KeyScale.DataGet(fFrm, m_vScale) == true) bNeedReCalcMatrix = true;

    return bNeedReCalcMatrix;
}

#ifdef _N3TOOL
void CN3Transform::Render(const __Matrix44* pMtxParent, float fUnitSize)
{
    static __Vector3 vAxis[9];
    static bool bAxisCreated = false;
    if(false == bAxisCreated)
    {
        __Vector3 v0(0,0,0), v1(1,0,0), v2(0.8f,0.2f,0);
        __Matrix44 mtxRot;
        for(int i = 0; i < 3; i++)
        {
            if(i == 0) { XMStoreFloat4x4(&mtxRot, XMMatrixIdentity()); }
            else if(i == 1) { XMMATRIX m = XMMatrixRotationZ(XMConvertToRadians(90.0f)); XMStoreFloat4x4(&mtxRot, m); }
            else if(i == 2) { XMMATRIX m = XMMatrixRotationY(XMConvertToRadians(-90.0f)); XMStoreFloat4x4(&mtxRot, m); }
            
            XMMATRIX mRot = XMLoadFloat4x4(&mtxRot);
            XMVECTOR v0Vec = XMLoadFloat3((XMFLOAT3*)&v0);
            XMVECTOR v1Vec = XMLoadFloat3((XMFLOAT3*)&v1);
            XMVECTOR v2Vec = XMLoadFloat3((XMFLOAT3*)&v2);
            
            XMStoreFloat3((XMFLOAT3*)&vAxis[i*3+0], XMVector3Transform(v0Vec, mRot));
            XMStoreFloat3((XMFLOAT3*)&vAxis[i*3+1], XMVector3Transform(v1Vec, mRot));
            XMStoreFloat3((XMFLOAT3*)&vAxis[i*3+2], XMVector3Transform(v2Vec, mRot));
        }

        bAxisCreated = true;
    }

    __Matrix44 mtxBox;
    XMMATRIX mBoxScale = XMMatrixScaling(fUnitSize, fUnitSize, fUnitSize);
    XMMATRIX mMat = XMLoadFloat4x4(&m_Matrix);
    XMMATRIX mResult = XMMatrixMultiply(mBoxScale, mMat);
    XMStoreFloat4x4(&mtxBox, mResult);

    s_RenderStateMgr.SetWorldMatrix(mtxBox);
    CN3Base::RenderLines(&(vAxis[0]), 2, 0xffff0000);
    CN3Base::RenderLines(&(vAxis[3]), 2, 0xff00ff00);
    CN3Base::RenderLines(&(vAxis[6]), 2, 0xff0000ff);
}
#endif
