#pragma once

#include "N3SndDef.h"
#include <xaudio2.h>
#include <string>

class CN3SndMgr;

class CN3SndObj2D
{
    friend class CN3SndEng;

protected:
    IXAudio2SourceVoice* m_pSourceVoice;
    IXAudio2SourceVoice* m_pSubmixVoice;
    bool m_bIsLoop;
    int m_iVol;
    int m_iType;
    CN3SndMgr* m_pRefMgr;
    
    float m_fFadeInTime;
    float m_fFadeOutTime;
    float m_fStartDelayTime;
    float m_fTmpSecPerFrm;
    e_SndState m_ePlayState;
    
    int m_iMaxVolume;
    float m_fCurrentVolume;

public:
    int m_iID;
    bool m_bUse;
    std::string m_szFileName;

protected:
    virtual void RealPlay();

public:
    IXAudio2SourceVoice* GetSourceVoice() { return m_pSourceVoice; }
    IXAudio2SourceVoice* GetSubmixVoice() { return m_pSubmixVoice; }
    
    void SetRefMgr(CN3SndMgr* pRefMgr) { m_pRefMgr = pRefMgr; }
    
    bool IsPlaying();
    
    void SetType(int type) { m_iType = type; }
    int GetType() { return m_iType; }
    
    void Looping(bool loop) { m_bIsLoop = loop; }
    bool IsLoop() { return m_bIsLoop; }
    
    int GetVolume() { return m_iVol; }
    void SetVolume(int Vol);
    
    void SetMaxVolume(int vol) { m_iMaxVolume = vol; }
    int GetMaxVolume() { return m_iMaxVolume; }
    
    virtual void Init();
    virtual void Release();
    virtual void Play(const DirectX::XMFLOAT3* pvPos = nullptr, float delay = 0.0f, float fFadeInTime = 0.0f, bool bImmediately = true);
    virtual void Stop(float fFadeOutTime = 0.0f);
    virtual void Tick();
    
    virtual void SetConeOutSizeVolume(int32_t vol) {}
    virtual void SetMaxDistance(float max) {}
    virtual void SetMinDistance(float min) {}
    virtual void SetPos(const DirectX::XMFLOAT3* pPos) {}
    
    CN3SndObj2D();
    virtual ~CN3SndObj2D();
};
