#pragma once

#include "N3SndObj.h"

class CN3Snd3dObj : public CN3SndObj
{
protected:
	LPDIRECTSOUND3DBUFFER	m_pDS3DBuff;
	DS3DBUFFER              m_dsBufferParams;

public:
	void SetConeOrientation(D3DVECTOR* pDir);
	void SetConeOutSizeVolume(int32_t vol);
	void SetMaxDistance(D3DVALUE max);
	void SetMinDistance(D3DVALUE min);
	void SetPos(const D3DVECTOR* pvPos);

	void Init();
	void Release();

	DS3DBUFFER*				Get3DBuffParams() { return &m_dsBufferParams; }
	LPDIRECTSOUND3DBUFFER*	Get3DBuff() { return &m_pDS3DBuff; }

	CN3Snd3dObj();
	virtual ~CN3Snd3dObj();
};
