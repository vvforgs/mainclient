#pragma once

#include "N3SndObj.h"

class CN3SndEng;

class CN3SndObjStream : public CN3SndObj
{
private:
	int					m_PlayTime;
	int					m_FinalByte;

	DSBUFFERDESC		m_dsbd;
	uint32_t			m_BufferSize;
	uint32_t			m_BlockSize;

	int					m_CurrState;
	int					m_PrevState;
	DWORD				m_CurrPos;
	int					m_PastTime;

	WAVEFORMATEX		m_WaveFormat;
	uint32_t			m_WaveSize;
	LPSTR				m_pWaveMem;
	HGLOBAL				m_hWaveMem;
	MMCKINFO			mmCkInfoRIFF;
	MMCKINFO			mmCkInfoChunk;
	HMMIO				hMMIO;

public:
	bool Create(const std::string& szFN, e_SndType eType = SNDTYPE_STREAM);

	void Tick();
	void Release();

	CN3SndObjStream();
	virtual ~CN3SndObjStream();

private:
	void RealPlay();

	BOOL LoadWave(LPCSTR pFileName);
	BOOL WriteBuffer();
	BOOL InitWriteBuffer();
	void Reset();
};
