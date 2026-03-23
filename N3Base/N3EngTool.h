#pragma once

#include "N3Eng.h"

struct __EXPORT_OPTION
{
	char szID[8];
	char szRemark[64];
	
	int nNodeCount;
	
	bool bAnimationKey; 
	int nFrmStart;
	int nFrmEnd;
	float fSamplingRate;

	D3DCOLORVALUE dcvBackground;
	D3DCOLORVALUE dcvAmbientLight;

	bool bExportCamera;
	bool bExportLight;
	bool bExportGeometry;
	bool bExportDummy;
	bool bExportCharacter;
	
	bool bExportSelectedOnly;

	bool bGenerateFileName;
	bool bGenerateSmoothNormal;
	bool bGenerateHalfSizeTexture;
	bool bGenerateCompressedTexture;

	char szSubDir[_MAX_DIR];
};

class CN3EngTool : public CN3Eng  
{
public:
	int					m_nGridLineCount;
	__VertexColor*		m_pVGrids;

	__VertexColor		m_VAxis[60];
	__VertexColor		m_VDir[6];
	__VertexTransformed m_VPreview[6];

public:
	void GridCreate(int nWidth, int nHeight);
	void RenderTexturePreview(CN3Texture* pTex, HWND hDlgWndDiffuse, RECT* pRCSrc = nullptr);
	void RenderGrid(const __Matrix44& mtxWorld);
	void RenderAxis(bool bShowDir = false);

	CN3EngTool();
	virtual ~CN3EngTool();

};
