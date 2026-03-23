#pragma once

#include "MachineBase.h"

class CCatapult : public CMachineBase
{
public:
    CCatapult();
    virtual ~CCatapult();

    struct __Thrower
    {
        CN3SPart* pThrowerPart;
        float fLimitRadian;
        float fRadianAccel;
        float fRadianSpeed2Reload;
        float fReloadDelayTime;
        float fRecoilRadian;
        class CN3Shape* pStone;
        __Vector3 vStoneOffset;

        float fReleaseTime;

        float fTime;
        BOOL bFire;
        float fCurRadian;
        BOOL bDontRenderStone;
    };

protected:
    __Thrower m_Thrower;

public:
    virtual void Release();
    virtual void Tick(float fFrm);
    virtual void LoadMachine(FILE* stream);
    virtual void Render();
protected:
    virtual void ReCalcMatrix4AnimatedPart();
    void ThrowStone(__Vector3& vPos, __Vector3& vVel, CN3Shape* pShape) const;

public:
    virtual void Fire();
};
