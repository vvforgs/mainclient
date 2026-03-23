#include "stdafx.h"
#include "MachineBase.h"
#include "N3Terrain.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CMachineBase::CMachineBase()
{
    m_fRotateSpeed = 0.15f;
    m_fSpeed = 1.0f;
    m_bSkipCalcPartMtx = nullptr;
    Release();
}

CMachineBase::~CMachineBase()
{
    Release();
}

void CMachineBase::Release()
{
    CN3Shape::Release();
    ZeroMemory( m_Wheel, sizeof(m_Wheel) );
    m_dwMachineState = MS_STOP;
    m_fDirRadian = 0.0f;
    m_szID = "";
    if (m_bSkipCalcPartMtx) { delete [] m_bSkipCalcPartMtx; m_bSkipCalcPartMtx = nullptr; }

    m_fFireRadian = 0.0f;
    m_fFireSpeed = 0.0f;
}

void CMachineBase::ReCalcMatrix4AnimatedPart()
{
    int iPC = m_Parts.size();
    for(int i = 0; i < iPC; i++)
    {
        for (int j=0; j<NUM_WHEEL; ++j)
        {
            if (m_Parts[i] == m_Wheel[j].pPart)
            {
                m_Parts[i]->m_Matrix.RotationX(m_Wheel[j].fRadian);
                m_Parts[i]->m_Matrix.PosSet(m_Parts[i]->m_vPivot);
                m_Parts[i]->m_Matrix *= m_Matrix;
                m_bSkipCalcPartMtx[j] = true;
                break;
            }
        }
    }
}

void CMachineBase::ReCalcMatrix()
{
}

void CMachineBase::Render()
{
    CN3Shape::Render();
    if (m_bSkipCalcPartMtx) ZeroMemory(m_bSkipCalcPartMtx, sizeof(m_bSkipCalcPartMtx[0])*PartCount());
}

void CMachineBase::Tick(float fFrm)
{
}

CN3SPart* CMachineBase::GetPartByPMeshName(const std::string& szName)
{
    if(szName.empty()) return nullptr;

    int iPC = m_Parts.size();
    for(int i = 0; i < iPC; i++)
    {
        CN3PMesh* pPMesh = m_Parts[i]->Mesh();
        if (pPMesh == nullptr) continue;
        if (pPMesh->m_szName == szName) return m_Parts[i];
    }
    
    return nullptr;
}

void CMachineBase::LoadMachine(FILE* stream)
{
    if (stream == nullptr) return;

    Release();
    char szSrcName[_MAX_PATH];
    char szWheel[NUM_WHEEL][_MAX_PATH];

    int result;
    result = fscanf(stream, "Speed = %f\n", &m_fSpeed);
    result = fscanf(stream, "RotateSpeed = %f\n", &m_fRotateSpeed);
    result = fscanf(stream, "Shape_Name = %s\n", szSrcName);
    result = fscanf(stream, "Wheel_FL = %s\n", szWheel[WHEEL_FL]);
    result = fscanf(stream, "Wheel_FR = %s\n", szWheel[WHEEL_FR]);
    result = fscanf(stream, "Wheel_BL = %s\n", szWheel[WHEEL_BL]);
    result = fscanf(stream, "Wheel_BR = %s\n", szWheel[WHEEL_BR]);

    this->Load(szSrcName);

    __ASSERT(m_bSkipCalcPartMtx == nullptr, "Machine에서 메모리 릭 가능성");
    int iPartCount = PartCount();
    if (iPartCount>0) m_bSkipCalcPartMtx = new bool[iPartCount];
    ZeroMemory(m_bSkipCalcPartMtx, sizeof(m_bSkipCalcPartMtx[0])*iPartCount);

    int i;
    for (i=0; i<NUM_WHEEL; ++i)
    {
        m_Wheel[i].pPart = GetPartByPMeshName(szWheel[i]);
        __ASSERT(m_Wheel[i].pPart, "Machine의 바퀴 파트가 NULL입니다.");
        CN3PMesh* pPMesh = m_Wheel[i].pPart->Mesh();
        __ASSERT(pPMesh, "machine 바퀴의 PMesh가 없어요.");
        m_Wheel[i].fRadius = (pPMesh->Max().y - pPMesh->Min().y)/2.0f;
    }

    for (i=0; i<NUM_WHEEL; ++i)
    {
        if (i == WHEEL_FL || i == WHEEL_BL)
            m_Wheel[i].fRotateRatio = m_Wheel[i].pPart->m_vPivot.Magnitude() / m_Wheel[i].fRadius;
        else
            m_Wheel[i].fRotateRatio = -m_Wheel[i].pPart->m_vPivot.Magnitude() / m_Wheel[i].fRadius;
    }

    m_vBalancePoint[0] = m_Wheel[WHEEL_FL].pPart->m_vPivot +
                         0.5*(m_Wheel[WHEEL_FR].pPart->m_vPivot - m_Wheel[WHEEL_FL].pPart->m_vPivot);
    m_vBalancePoint[1] = m_Wheel[WHEEL_BL].pPart->m_vPivot +
                         0.5*(m_Wheel[WHEEL_BR].pPart->m_vPivot - m_Wheel[WHEEL_BL].pPart->m_vPivot);
    m_vBalancePoint[2] = m_Wheel[WHEEL_FL].pPart->m_vPivot +
                         0.5*(m_Wheel[WHEEL_BL].pPart->m_vPivot - m_Wheel[WHEEL_FL].pPart->m_vPivot);
    m_vBalancePoint[3] = m_Wheel[WHEEL_FR].pPart->m_vPivot +
                         0.5*(m_Wheel[WHEEL_BR].pPart->m_vPivot - m_Wheel[WHEEL_FR].pPart->m_vPivot);
}

void CMachineBase::Fire()
{
}
