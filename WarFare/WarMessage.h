#pragma once

#if _MSC_VER > 1000
#pragma once
#endif

class CDFont;

class CWarMessage  
{
private:
	float	m_fTime;
	CDFont*	m_pMessageFont;
	POINT	m_ptMessage;

public:
	void Tick();
	void RenderMessage();
	void SetMessage(const std::string& szText, uint32_t dwFlags = 0, uint32_t dwColor = 0xffffffff);
	void InitFont();
	void Release();

	CWarMessage();
	virtual ~CWarMessage();
};
