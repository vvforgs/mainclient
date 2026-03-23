#include "stdafx.h"
#include "Catapult.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CCatapult::CCatapult()
{
    m_Thrower.pStone = nullptr;
    Release();
}

CCatapult::~CCatapult()
{
    Release();
}

void CCatapult::Release()
{
    CMachineBase::Release();
    if (m_Thrower.pStone) { delete m_Thrower.pStone; m_Thrower.pStone = nullptr;}
    ZeroMemory(&m_Thrower, sizeof(m_Thrower));
}

void CCatapult::ReCalcMatrix4AnimatedPart()
{
    CMachineBase::ReCalcMatrix4AnimatedPart();

    if (m_Thrower.bFire == TRUE)
    {
        int iSize = m_Parts.size();
        for(int i = 0; i < iSize; i++)
        {
            if (m_Parts[i] == m_Thrower.pThrowerPart)
            {
                m_Parts[i]->m_Matrix.RotationX(m_Thrower.fCurRadian);
                m_Parts[i]->m_Matrix.PosSet(m_Parts[i]->m_vPivot);
                m_Parts[i]->m_Matrix *= m_Matrix;
                m_bSkipCalcPartMtx[i] = TRUE;
                break;
            }
        }
    }
}

void CCatapult::Render()
{
    CMachineBase::Render();

    __ASSERT(m_Thrower.pStone, "Catapult has no stone");
    if (m_Thrower.bDontRenderStone == FALSE ) m_Thrower.pStone->Render();
}

void CCatapult::Tick(float fFrm)
{
    CMachineBase::Tick(fFrm);
}

void CCatapult::LoadMachine(FILE* stream)
{
    if (stream == nullptr) return;
    Release();
    CMachineBase::LoadMachine(stream);

    char szThrowerName[_MAX_PATH];
    char szStoneShapeName[_MAX_PATH];

    int result;
    float x, y, z;
    result = fscanf(stream, "Thrower_Name = %s\n", &szThrowerName);
    result = fscanf(stream, "Thrower_LimitRadian = %f\n", &(m_Thrower.fLimitRadian));
    result = fscanf(stream, "Thrower_RadianAccel = %f\n", &(m_Thrower.fRadianAccel));
    result = fscanf(stream, "Thrower_RadianSpeed2Reload = %f\n", &(m_Thrower.fRadianSpeed2Reload));
    result = fscanf(stream, "Thrower_ReloadDelayTime = %f\n", &(m_Thrower.fReloadDelayTime));
    result = fscanf(stream, "Thrower_RecoilRadian = %f\n", &(m_Thrower.fRecoilRadian));
    result = fscanf(stream, "Thrower_StoneShapeName = %s\n", szStoneShapeName);
    result = fscanf(stream, "Thrower_StoneOffset = %f %f %f\n", &x, &y, &z);

    __ASSERT(m_Thrower.pStone == nullptr, "Catapult memory leak possible");
    m_Thrower.pStone = new CN3Shape;
    m_Thrower.pStone->Load(szStoneShapeName);
    m_Thrower.vStoneOffset.Set(x, y, z);

    m_Thrower.fReleaseTime = sqrtf(m_Thrower.fLimitRadian/m_Thrower.fRadianAccel);

    m_Thrower.pThrowerPart = GetPartByPMeshName(szThrowerName);
}

void CCatapult::Fire()
{
    if (m_Thrower.bFire == TRUE) return;

    m_Thrower.bFire = TRUE;
    m_Thrower.fTime = 0;
    m_Thrower.fCurRadian = 0;
    m_Thrower.bDontRenderStone = FALSE;
}
