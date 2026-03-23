#pragma once

#include "N3BaseFileAccess.h"
#include <vector>

constexpr float TIME_REAL_PER_GAME = 10.0f;
constexpr float TIME_GAME_PER_REAL = 1.0f/TIME_REAL_PER_GAME;
#define CONVERT_SEC(h, m, s) ((h)*3600 + (m)*60 + (s))

enum eSKY_DAYCHANGE {
	SDC_SKYCOLOR=0,
	SDC_FOGCOLOR,
	SDC_STARCOUNT,
	SDC_MOONPHASE,
	SDC_SUNCOLOR,
	SDC_GLOWCOLOR,
	SDC_FLARECOLOR,
	SDC_CLOUD1COLOR,
	SDC_CLOUD2COLOR,
	SDC_CLOUDTEX,
	SDC_LIGHT0COLOR,
	SDC_LIGHT1COLOR,
	SDC_LIGHT2COLOR,
	NUM_SKYDAYCHANGE,
	SDC_UNKNOWN = 0xffffffff
};

struct __SKY_DAYCHANGE
{
	std::string szName;
	eSKY_DAYCHANGE eSkyDayChange;
	uint32_t dwWhen;
	uint32_t dwParam1;
	uint32_t dwParam2;
	float fHowLong;

	void Init()
	{
		szName = "";
		eSkyDayChange = SDC_UNKNOWN;
		dwWhen = dwParam1 = dwParam2 = 0;
		fHowLong = 0;
	}

	void Init(const std::string& szName_Arg, eSKY_DAYCHANGE eSDC_Arg, uint32_t dwWhen_Arg, uint32_t dwParam1_Arg, uint32_t dwParam2_Arg, float fHowLong_Arg)
	{
		szName = szName_Arg;
		eSkyDayChange = eSDC_Arg;
		dwWhen = dwWhen_Arg;
		dwParam1 = dwParam1_Arg;
		dwParam2 = dwParam2_Arg;
		fHowLong = fHowLong_Arg;
	}

	bool Load(HANDLE hFile)
	{
		szName = "";

		DWORD dwRWC = 0;
		int nL = 0;
		ReadFile(hFile, &nL, 4, &dwRWC, NULL);
		if(nL > 0)
		{
			std::vector<char> buffer(nL+1, 0);
			ReadFile(hFile, &buffer[0], nL, &dwRWC, NULL);
			szName = &buffer[0];
		}

		ReadFile(hFile, &eSkyDayChange, 4, &dwRWC, NULL);
		ReadFile(hFile, &dwWhen, 4, &dwRWC, NULL);
		ReadFile(hFile, &dwParam1, 4, &dwRWC, NULL);
		ReadFile(hFile, &dwParam2, 4, &dwRWC, NULL);
		ReadFile(hFile, &fHowLong, 4, &dwRWC, NULL);

		return true;
	}

	bool Save(HANDLE hFile)
	{
		DWORD dwRWC = 0;

		int nL = (int)szName.size();
		WriteFile(hFile, &nL, 4, &dwRWC, NULL);
		if(nL > 0) WriteFile(hFile, szName.c_str(), nL, &dwRWC, NULL);

		WriteFile(hFile, &eSkyDayChange, 4, &dwRWC, NULL);
		WriteFile(hFile, &dwWhen, 4, &dwRWC, NULL);
		WriteFile(hFile, &dwParam1, 4, &dwRWC, NULL);
		WriteFile(hFile, &dwParam2, 4, &dwRWC, NULL);
		WriteFile(hFile, &fHowLong, 4, &dwRWC, NULL);

		return true;
	}

	__SKY_DAYCHANGE() { this->Init(); }
};

constexpr int MAX_GAME_LIGHT = 3;

class CN3SkyMng : public CN3BaseFileAccess
{
public:
	CN3SkyMng();
	virtual ~CN3SkyMng();

	enum eSKY_WEATHER {
		SW_CLEAR=1,
		SW_RAINY,
		SW_SNOW
	};

protected:
	class CN3Sky* m_pSky;
	class CN3Moon* m_pMoon;
	class CN3Sun* m_pSun;
	class CN3Cloud* m_pCloud;
	class CN3Star* m_pStar;
	class CN3ColorChange* m_pLightColorDiffuses[MAX_GAME_LIGHT];
	class CN3ColorChange* m_pLightColorAmbients[MAX_GAME_LIGHT];

	std::vector<__SKY_DAYCHANGE> m_DayChanges;
	size_t m_iDayChangeCurPos;

	std::vector<__SKY_DAYCHANGE> m_WeatherChanges;
	size_t m_iWeatherChangeCurPos;

	uint32_t m_dwCheckTick;
	uint32_t m_dwCheckGameTime;
	eSKY_WEATHER m_eWeather;

	int m_iYear;
	int m_iMonth;
	int m_iDay;

	int m_iHourFix;

	float m_fCellSize;
	POINT m_CurCellPos;
	__Vector3 m_vPos[9];

	class CN3GERain* m_pGERain;
	class CN3GESnow* m_pGESnow;
#ifdef _N3GAME
	class CN3SndObj* m_pSnd_Weather_Rain;
	class CN3SndObj* m_pSnd_Weather_Snow;
#endif

public:
#ifdef _N3TOOL
	void InitToDefaultHardCoding();
	bool LoadFromTextFile(const char* szIniFN);
	bool SaveToTextFile(const char* szIniFN);
	bool DayChangeParse(FILE* fp, __SKY_DAYCHANGE* pDayChange);
	bool DayChangeWrite(FILE* fp, __SKY_DAYCHANGE* pDayChange);

	int DayChangeCount() { return (int)m_DayChanges.size(); }
	__SKY_DAYCHANGE* DayChangeGet(int iIndex);
	__SKY_DAYCHANGE* DayChangeAdd();
	__SKY_DAYCHANGE* DayChangeInsert(int iIndex);
	bool DayChangeDelete(int iIndex);

	CN3Texture* SunTextureSet(int iIndex, const char* szPath);
	CN3Texture* MoonTextureSet(const char* szPath);
	CN3Texture* CloudTextureSet(int iIndex, const char* szPath);

	CN3Texture* SunTextureGet(int iIndex);
	CN3Texture* MoonTextureGet();
	CN3Texture* CloudTextureGet(int iIndex);
	const char* CloudTextureFileName(int iIndex);
#endif

	bool Load(HANDLE hFile) override;

#ifdef _N3GAME
	void ReleaseSound();
#endif

#ifdef _N3TOOL
	bool Save(HANDLE hFile);
#endif

	D3DCOLOR GetFogColor();
	D3DCOLOR GetSkyColor();
	D3DCOLOR GetSunColor();
	D3DCOLOR GetGlowColor();
	D3DCOLOR GetFlareColor();
	float GetSunRatio();
	float GetGlowRatio();
	float GetFlareRatio();

	D3DCOLOR GetCloud1Color();
	D3DCOLOR GetCloud2Color();

	float GetSunAngleByRadin();

	D3DCOLOR GetLightDiffuseColor(int iIndex);
	D3DCOLOR GetLightAmbientColor(int iIndex);

	void Release() override;
	void Render();
	void RenderWeather();
	void Tick();

	void GetGameTime(int* piYear, int* piMonth, int* piDay, int* piHour, int*piMin);
	void SetGameTime(int iYear, int iMonth, int iDay, int iHour, int iMin);
	void SetWeather(eSKY_WEATHER eWeather, int iPercentage);

	void SunAndMoonDirectionFixByHour(int iHour);

	CN3Sun* GetSunPointer() { return m_pSun; }

protected:
	void SetCheckGameTime(uint32_t dwCheckGameTime);
	int GetLatestChange(eSKY_DAYCHANGE eSDC, int iPos);
	void ChangeSky(__SKY_DAYCHANGE* pSDC, float fTakeTime);
	int GetDayChangePos_AfterNSec(uint32_t dwCurGameTime, float fSec);
	static int CompareTime(const void* pArg1, const void* pArg2);
};
