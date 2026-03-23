#pragma once

#include "N3Shape.h"

class CN3ShapeMod : public CN3Shape
{
public:
	CN3ShapeMod();
	virtual ~CN3ShapeMod();

protected:
	struct __ModPosRotScale
	{
		__Vector3 vPos;
		__Quaternion qRot;
		__Vector3 vScale;

		__ModPosRotScale() {vPos.Set(0,0,0); qRot.Set(0,0,0,0); vScale.Set(1,1,1);}
	};
	struct __ModPart
	{
		CN3SPart* pPart;
		bool bPos;
		bool bRot;
		bool bScale;
		__ModPosRotScale* pStateInfos;
		__ModPosRotScale CurStateInfo;

		__ModPart() {pPart = NULL; pStateInfos = NULL; bPos = false; bRot = false; bScale = false; }
		~__ModPart() {pPart = NULL; if (pStateInfos) { delete [] pStateInfos; pStateInfos = NULL;}}
	};

	struct __ModShape
	{
		bool bShapePos;
		bool bShapeRot;
		bool bShapeScale;
		__ModPosRotScale* pShapeStateInfos;
		__ModPosRotScale CurShapeStateInfo;
		__ModShape() {pShapeStateInfos = NULL; bShapePos = false; bShapeRot = false; bShapeScale = false;}
		~__ModShape() {if (pShapeStateInfos) {delete [] pShapeStateInfos; pShapeStateInfos = NULL;}}
	};

protected:
	int m_iStateCount;
	int m_iCurState;
	int m_iPrevState;
	float m_fTimeChanged;
	float m_fTimeChanging;

	__ModShape m_ModShape;
	int m_iModPartCount;
	__ModPart* m_pModParts;

	__ModPart** m_pMatchPart2ModPart;

public:
	BOOL SetState(int iState, float fSec);
	BOOL LoadStateInfo(FILE* stream);
	virtual void Release();
	virtual void ReCalcMatrix();
	virtual void Tick(float fFrm = FRAME_SELFPLAY);
	virtual bool Load(HANDLE hFile);
protected:
	CN3SPart* GetPartByPMeshFileName(const std::string& szFN);
};
