#include "StdAfxBase.h"
#include "N3FXGroup.h"
#include "N3FXBundle.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3FXGroup::CN3FXGroup()
{
}

CN3FXGroup::~CN3FXGroup()
{
	Release();
}

void CN3FXGroup::Release()
{
	for(auto it = FXBList.begin(); it != FXBList.end(); ++it)
	{
		if(*it) delete (*it);
	}
	FXBList.clear();
}

bool CN3FXGroup::Load(HANDLE hFile)
{
	DWORD dwRWC;
	int iFXBCount = 0;
	ReadFile(hFile, &iFXBCount, sizeof(int), &dwRWC, nullptr);

	for(int i = 0; i < iFXBCount; i++)
	{
		__FXBInfo* pFXB = new __FXBInfo;
		ReadFile(hFile, pFXB->FXBName, MAX_PATH, &dwRWC, nullptr);
		ReadFile(hFile, &(pFXB->Joint), sizeof(int), &dwRWC, nullptr);
		FXBList.push_back(pFXB);
	}

	return true;
}

bool CN3FXGroup::Save(HANDLE hFile)
{
	DWORD dwRWC;
	int iFXBCount = (int)FXBList.size();
	WriteFile(hFile, &iFXBCount, sizeof(int), &dwRWC, nullptr);

	for(auto it = FXBList.begin(); it != FXBList.end(); ++it)
	{
		__FXBInfo* pFXB = *it;
		WriteFile(hFile, pFXB->FXBName, MAX_PATH, &dwRWC, nullptr);
		WriteFile(hFile, &(pFXB->Joint), sizeof(int), &dwRWC, nullptr);
	}

	return true;
}

#ifdef _N3TOOL
bool CN3FXGroup::DecodeScriptFile(const char* lpPathName)
{
	FILE* stream = fopen(lpPathName, "r");
	if(!stream) return false;

	char szLine[512] = "", szCommand[80] = "", szBuf[4][80] = { "", "", "", ""};
	char* pResult = fgets(szLine, 512, stream);
	sscanf(szLine, "%s %s %s %s %s", szCommand, szBuf[0], szBuf[1], szBuf[2], szBuf[3]);

	if(lstrcmpi(szCommand, "<n3fxgroup>"))
	{
		fclose(stream);
		return false;
	}

	while(!feof(stream))
	{
		char* pResult = fgets(szLine, 512, stream);
		if(pResult == nullptr) continue;

		ZeroMemory(szCommand,80);
		ZeroMemory(szBuf[0],80);
		ZeroMemory(szBuf[1],80);
		ZeroMemory(szBuf[2],80);
		ZeroMemory(szBuf[3],80);

		sscanf(szLine, "%s %s %s %s %s", szCommand, szBuf[0], szBuf[1], szBuf[2], szBuf[3]);

		if(lstrcmpi(szCommand, "<fxb>")==0)
		{
			__FXBInfo* pFXB = new __FXBInfo;
			sprintf(pFXB->FXBName, "%s", szBuf[0]);
			pFXB->Joint = atoi(szBuf[1]);
			FXBList.push_back(pFXB);
			continue;
		}		
	}
	fclose(stream);

	return true;
}
#endif

__FXBInfo* CN3FXGroup::GetFXBInfo(int idx)
{
	if(idx<0 || idx>=(int)FXBList.size()) return nullptr;

	std::list<__FXBInfo*>::iterator it;
	it = FXBList.begin();
	for(int i=0;i<idx;i++) it++;
	return (*it);
}
