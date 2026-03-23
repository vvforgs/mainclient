#pragma once

#include "GameBase.h"
#include "PlayerNPC.h"

class CPlayerOther : public CPlayerNPC
{
    friend class CPlayerOtherMgr;
public:
    __InfoPlayerOther m_InfoExt;
    bool m_bSit;

public:
    void InitFace() override;
    void InitHair() override;
    void KnightsInfoSet(int iID, const std::string& szName, int iGrade, int iRank) override;
    void SetSoundAndInitFont(uint32_t dwFontFlag = 0UL) override;

    bool Init(enum e_Race eRace, int iFace, int iHair, uint32_t* pdwItemIDs, int* piItenDurabilities);
    void Tick() override;

    CPlayerOther();
    virtual ~CPlayerOther();
};
