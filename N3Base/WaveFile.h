#pragma once

#include <windows.h>
#include <mmsystem.h>
#include <mmreg.h>
#include <dsound.h>
#include "../shared/types.h"

#define WAVEFILE_READ	1
#define WAVEFILE_WRITE	0

class CWaveFile
{
protected:
    HMMIO           m_hmmio;
    WAVEFORMATEX*   m_pwfx;
    MMCKINFO        m_ckRiff;
    MMCKINFO        m_ck;
    uint32_t        m_dwSize;
    MMIOINFO        m_mmioinfoOut;
    uint32_t        m_dwFlags;
    bool            m_bIsReadingFromMemory;
    uint8_t*        m_pbData;
    uint8_t*        m_pbDataCur;
    uint32_t        m_ulDataSize;
    char*           m_pResourceBuffer;

    HRESULT WriteMMIO(WAVEFORMATEX *pwfxDest);
    HRESULT ResetFile();

public:
    WAVEFORMATEX* GetFormat() { return m_pwfx; }
    uint32_t GetSize();
    
    HRESULT Open(LPCSTR strFileName, WAVEFORMATEX* pwfx = NULL, uint32_t dwFlags = WAVEFILE_READ);
    HRESULT OpenFromMemory(uint8_t* pbData, ULONG ulDataSize, WAVEFORMATEX* pwfx, uint32_t dwFlags);
    HRESULT Read(uint8_t* pBuffer, DWORD dwSizeToRead, DWORD* pdwSizeRead);
    HRESULT Write(UINT nSizeToWrite, uint8_t* pbSrcData, UINT* pnSizeWrote);
    HRESULT Close();
    HRESULT ReadMMIO();

    CWaveFile();
    virtual ~CWaveFile();
};
