#pragma once

#include "N3Base.h"

const uint32_t MS_STOP      = 0x00000000;
const uint32_t MS_FORWARD   = 0x00000001;
const uint32_t MS_BACKWARD  = 0x00000002;
const uint32_t MS_TURNRIGHT = 0x00000004;
const uint32_t MS_TURNLEFT  = 0x00000008;

const uint32_t MACHINE_TYPE_CATAPULT = 0x21;

class CN3Texture;
class CN3PMeshInstance;

#include "N3Shape.h"

class CMachineBase : public CN3Shape
{
public:
    CMachineBase();
    virtual ~CMachineBase();

public:
    enum {WHEEL_FL=0, WHEEL_FR=1, WHEEL_BL=2, WHEEL_BR=3, NUM_WHEEL=4};
    struct __Wheel
    {
        CN3SPart*   pPart;
        float       fRadius;
        float       fRotateRatio;
        float       fRadian;
    };

    std::string     m_szID;

protected:
    __Wheel         m_Wheel[NUM_WHEEL];
    float           m_fSpeed;
    float           m_fRotateSpeed;
    float           m_fDirRadian;
    uint32_t        m_dwMachineState;
    bool*           m_bSkipCalcPartMtx;
    __Vector3       m_vBalancePoint[4];

    float           m_fFireRadian;
    float           m_fFireSpeed;

public:
    void SetFireRadian(float fFireRadian) { m_fFireRadian = fFireRadian; }
    void SetFireSpeed(float fFireSpeed) { m_fFireSpeed = fFireSpeed; }
    void SetDirRadian(float fDirRadian) { m_fDirRadian = fDirRadian; ReCalcMatrix(); }
    uint32_t GetMachineState() const { return m_dwMachineState; }

public:
    void Release() override;
    void Render() override;
    void ReCalcMatrix() override;
    void Tick(float fFrm) override;
    virtual void LoadMachine(FILE* stream);

protected:
    CN3SPart* GetPartByPMeshName(const std::string& szName);
    virtual void ReCalcMatrix4AnimatedPart();

public:
    void Stop() { m_dwMachineState = MS_STOP; }
    void ToggleMoveForward(bool bOn) { if (bOn) m_dwMachineState |= MS_FORWARD; else m_dwMachineState &= (~MS_FORWARD); }
    void ToggleMoveBackward(bool bOn) { if (bOn) m_dwMachineState |= MS_BACKWARD; else m_dwMachineState &= (~MS_BACKWARD); }
    void ToggleTurnRight(bool bOn) { if (bOn) m_dwMachineState |= MS_TURNRIGHT; else m_dwMachineState &= (~MS_TURNRIGHT); }
    void ToggleTurnLeft(bool bOn) { if (bOn) m_dwMachineState |= MS_TURNLEFT; else m_dwMachineState &= (~MS_TURNLEFT); }

    virtual void Fire();
};
