#include "StdAfxBase.h"
#include "N3Scene.h"

CN3Scene::CN3Scene()
{
	m_dwType |= OBJ_SCENE;

	memset(m_pCameras, 0, sizeof(m_pCameras));
	memset(m_pLights, 0, sizeof(m_pLights));

	m_nCameraActive = 0;

	m_fFrmCur = 0.0f;
	m_fFrmStart = 0.0f;
	m_fFrmEnd = 1000.0f;

	m_nCameraCount = 0; 
	m_nLightCount = 0;

	m_bDisableDefaultLight = false;

	m_AmbientLightColor = 0;
}

CN3Scene::~CN3Scene()
{
	int i = 0;
	for(i = 0; i < MAX_SCENE_CAMERA; i++) { if(m_pCameras[i]) { delete m_pCameras[i]; m_pCameras[i] = nullptr; } }
	for(i = 0; i < MAX_SCENE_LIGHT; i++) { if(m_pLights[i]) { delete m_pLights[i]; m_pLights[i] = nullptr; } }
	
	this->ShapeRelease();
	this->ChrRelease();
}

void CN3Scene::Release()
{
	m_nCameraActive = 0;

	m_fFrmCur = 0.0f;
	m_fFrmStart = 0.0f;
	m_fFrmEnd = 1000.0f;

	int i = 0;
	for(i = 0; i < MAX_SCENE_CAMERA; i++) { if(m_pCameras[i]) { delete m_pCameras[i]; m_pCameras[i] = nullptr; } }
	for(i = 0; i < MAX_SCENE_LIGHT; i++) { if(m_pLights[i]) { delete m_pLights[i]; m_pLights[i] = nullptr; } }
	this->ShapeRelease();
	this->ChrRelease();

	m_nCameraCount = 0; 
	m_nLightCount = 0;

	m_bDisableDefaultLight = false;
}

bool CN3Scene::Load(HANDLE hFile)
{
	DWORD dwRWC = 0;
	
	ReadFile(hFile, &m_nCameraActive, 4, &dwRWC, NULL);
	ReadFile(hFile, &m_fFrmCur, 4, &dwRWC, NULL);
	ReadFile(hFile, &m_fFrmStart, 4, &dwRWC, NULL);
	ReadFile(hFile, &m_fFrmEnd, 4, &dwRWC, NULL);

	int i = 0, nL = 0;
	char szName[512] = "";

	int nCC = 0;
	ReadFile(hFile, &nCC, 4, &dwRWC, NULL);
	for(i = 0; i < nCC; i++)
	{
		ReadFile(hFile, &nL, 4, &dwRWC, NULL);
		if(nL <= 0) continue;

		ReadFile(hFile, szName, nL, &dwRWC, NULL);
		szName[nL] = NULL;

		CN3Camera* pCamera = new CN3Camera();
		if(false == pCamera->LoadFromFile(szName))
		{
			delete pCamera;
			continue;
		}

		this->CameraAdd(pCamera);
	}

	int nLC = 0;
	ReadFile(hFile, &nLC, 4, &dwRWC, NULL);
	for(i = 0; i < nLC; i++) 
	{
		ReadFile(hFile, &nL, 4, &dwRWC, NULL);
		if(nL <= 0) continue;

		ReadFile(hFile, szName, nL, &dwRWC, NULL);
		szName[nL] = NULL;

		CN3Light* pLight = new CN3Light();
		if(false == pLight->LoadFromFile(szName))
		{
			delete pLight;
			continue;
		}
		
		this->LightAdd(pLight);
	}

	int nSC = 0;
	ReadFile(hFile, &nSC, 4, &dwRWC, NULL);
	for(i = 0; i < nSC; i++)
	{
		ReadFile(hFile, &nL, 4, &dwRWC, NULL);
		if(nL <= 0) continue;

		ReadFile(hFile, szName, nL, &dwRWC, NULL);
		szName[nL] = NULL;

		CN3Shape* pShape = new CN3Shape();
		if(false == pShape->LoadFromFile(szName))
		{
			delete pShape;
			continue;
		}

		this->ShapeAdd(pShape);
	}

	int nChrC = 0;
	ReadFile(hFile, &nChrC, 4, &dwRWC, NULL);
	for(i = 0; i < nChrC; i++)
	{
		ReadFile(hFile, &nL, 4, &dwRWC, NULL);
		if(nL <= 0) continue;

		ReadFile(hFile, szName, nL, &dwRWC, NULL);
		szName[nL] = NULL;

		CN3Chr* pChr = new CN3Chr();
		if(false == pChr->LoadFromFile(szName))
		{
			delete pChr;
			continue;
		}

		this->ChrAdd(pChr);
	}

	if(m_nCameraCount <= 0) this->DefaultCameraAdd();
	if(m_nLightCount <= 0) this->DefaultLightAdd();

	return true;
}

bool CN3Scene::Save(HANDLE hFile)
{
	::CreateDirectory("Data", NULL);
	::CreateDirectory("Chr", NULL);
	::CreateDirectory("Object", NULL);
	::CreateDirectory("Item", NULL);

	DWORD dwRWC = 0;
	
	WriteFile(hFile, &m_nCameraActive, 4, &dwRWC, NULL);
	WriteFile(hFile, &m_fFrmCur, 4, &dwRWC, NULL);
	WriteFile(hFile, &m_fFrmStart, 4, &dwRWC, NULL);
	WriteFile(hFile, &m_fFrmEnd, 4, &dwRWC, NULL);

	int i = 0, nL = 0;
	
	WriteFile(hFile, &m_nCameraCount, 4, &dwRWC, NULL);
	for(i = 0; i < m_nCameraCount; i++)
	{
		nL = (int)m_pCameras[i]->FileName().size();
		WriteFile(hFile, &nL, 4, &dwRWC, NULL);
		WriteFile(hFile, m_pCameras[i]->FileName().c_str(), nL, &dwRWC, NULL);
		m_pCameras[i]->SaveToFile();
	}

	WriteFile(hFile, &m_nLightCount, 4, &dwRWC, NULL);
	for(i = 0; i < m_nLightCount; i++) 
	{
		nL = (int)m_pLights[i]->FileName().size();
		WriteFile(hFile, &nL, 4, &dwRWC, NULL);
		WriteFile(hFile, m_pLights[i]->FileName().c_str(), nL, &dwRWC, NULL);
		m_pLights[i]->SaveToFile();
	}

	int iSC = (int)m_Shapes.size();
	WriteFile(hFile, &iSC, 4, &dwRWC, NULL);
	for(i = 0; i < iSC; i++)
	{
		nL = (int)m_Shapes[i]->FileName().size();
		WriteFile(hFile, &nL, 4, &dwRWC, NULL);
		if(nL <= 0) continue;

		WriteFile(hFile, m_Shapes[i]->FileName().c_str(), nL, &dwRWC, NULL);
		m_Shapes[i]->SaveToFile();
	}

	int iCC = (int)m_Chrs.size();
	WriteFile(hFile, &iCC, 4, &dwRWC, NULL);
	for(i = 0; i < iCC; i++)
	{
		nL = (int)m_Chrs[i]->FileName().size();
		WriteFile(hFile, &nL, 4, &dwRWC, NULL);
		if(nL <= 0) continue;

		WriteFile(hFile, m_Chrs[i]->FileName().c_str(), nL, &dwRWC, NULL);
		m_Chrs[i]->SaveToFile();
	}

	CN3Base::SaveResrc();

	return true;
}

void CN3Scene::Render()
{
	int i = 0;

	int iSC = (int)m_Shapes.size();
	for(i = 0; i < iSC; i++)
	{
		m_Shapes[i]->Render();
	}

	int iCC = (int)m_Chrs.size();
	for(i = 0; i < iCC; i++)
	{
		m_Chrs[i]->Render();
	}
}

void CN3Scene::Tick(float fFrm)
{
	if(FRAME_SELFPLAY == fFrm || fFrm <  m_fFrmStart || fFrm > m_fFrmEnd)
	{
		m_fFrmCur += 30.0f / CN3Base::s_fFrmPerSec;
		if(m_fFrmCur > m_fFrmEnd) m_fFrmCur = m_fFrmStart;
	}
	else
	{
		m_fFrmCur = fFrm;
	}

	this->TickCameras(m_fFrmCur);
	this->TickLights(m_fFrmCur);
	this->TickShapes(m_fFrmCur);
	this->TickChrs(m_fFrmCur);
}

void CN3Scene::TickCameras(float fFrm)
{
	for(int i = 0; i < m_nCameraCount; i++)
	{
		m_pCameras[i]->Tick(m_fFrmCur);
		if(m_nCameraActive == i) m_pCameras[i]->Apply();
	}
}

void CN3Scene::TickLights(float fFrm)
{
	for(int i = 0; i < m_nLightCount; i++)
	{
		m_pLights[i]->Tick(m_fFrmCur);
		m_pLights[i]->Apply();
	}

	if(false == m_bDisableDefaultLight)
	{
		__Vector3 vDir = s_CameraData.vAt - s_CameraData.vEye;
		vDir.Normalize();

		CN3Light::__Light lgt;
		lgt.InitDirection(7, vDir, XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f));
		lgt.Apply(7);
	}
}

void CN3Scene::TickShapes(float fFrm)
{
	int iSC = (int)m_Shapes.size();
	for(int i = 0; i < iSC; i++)
	{
		m_Shapes[i]->Tick(m_fFrmCur);
	}
}

void CN3Scene::TickChrs(float fFrm)
{
	int iCC = (int)m_Chrs.size();
	for(int i = 0; i < iCC; i++)
	{
		m_Chrs[i]->Tick(m_fFrmCur);
	}
}

int CN3Scene::CameraAdd(CN3Camera *pCamera)
{
	if(m_nCameraCount >= MAX_SCENE_CAMERA) return -1;
	if(nullptr == pCamera) return -1;

	if(m_pCameras[m_nCameraCount]) delete m_pCameras[m_nCameraCount];
	m_pCameras[m_nCameraCount] = pCamera;

	m_nCameraCount++;
	return m_nCameraCount;
}

void CN3Scene::CameraDelete(int iIndex)
{
	if(iIndex < 0 || iIndex >= m_nCameraCount) return;

	delete m_pCameras[iIndex];
	m_pCameras[iIndex] = nullptr;
	
	m_nCameraCount--;
	for(int i = iIndex; i < m_nCameraCount; i++) m_pCameras[i] = m_pCameras[i+1];
	m_pCameras[m_nCameraCount] = nullptr;
}

void CN3Scene::CameraDelete(CN3Camera *pCamera)
{
	for(int i = 0; i < m_nCameraCount; i++) 
	{
		if(m_pCameras[i] == pCamera) 
		{
			this->CameraDelete(i);
			break;
		}
	}
}

void CN3Scene::CameraSetActive(int iIndex)
{
	if(iIndex < 0 || iIndex >= m_nCameraCount) return;
	
	m_nCameraActive = iIndex;
}

int CN3Scene::LightAdd(CN3Light *pLight)
{
	if(nullptr == pLight) return -1;

	if(m_pLights[m_nLightCount]) delete m_pLights[m_nLightCount];
	m_pLights[m_nLightCount] = pLight;

	m_nLightCount++;
	return m_nLightCount;
}

void CN3Scene::LightDelete(int iIndex)
{
	if(iIndex < 0 || iIndex >= m_nLightCount) return;

	delete m_pLights[iIndex];
	m_pLights[iIndex] = nullptr;
	
	m_nLightCount--;
	for(int i = iIndex; i < m_nLightCount; i++) m_pLights[i] = m_pLights[i+1];
	m_pLights[m_nLightCount] = nullptr;
}

void CN3Scene::LightDelete(CN3Light *pLight)
{
	for(int i = 0; i < m_nLightCount; i++) 
	{
		if(m_pLights[i] == pLight) 
		{
			this->LightDelete(i);
			break;
		}
	}
}

int CN3Scene::ShapeAdd(CN3Shape *pShape)
{
	if(nullptr == pShape) return -1;
	m_Shapes.push_back(pShape);

	return (int)m_Shapes.size();
}

void CN3Scene::ShapeDelete(size_t iIndex)
{
	if (iIndex >= m_Shapes.size())
		return;

	auto it = m_Shapes.begin();
	std::advance(it, iIndex);

	delete *it;
	m_Shapes.erase(it);
}

void CN3Scene::ShapeDelete(CN3Shape* pShape)
{
	it_Shape it = m_Shapes.begin(), itEnd = m_Shapes.end();
	for(; it != itEnd; it++)
	{
		CN3Shape* pShapeSrc = *it;
		if(pShapeSrc == pShape)
		{
			delete pShapeSrc;
			it = m_Shapes.erase(it);
			return;
		}
	}
}

void CN3Scene::ShapeRelease()
{
	for (auto itr = m_Shapes.begin(); itr != m_Shapes.end(); ++itr)
		delete *itr;

	m_Shapes.clear();
}

int CN3Scene::ChrAdd(CN3Chr *pChr)
{
	if(nullptr == pChr) return -1;
	m_Chrs.push_back(pChr);

	return (int)m_Chrs.size();
}

void CN3Scene::ChrDelete(size_t iIndex)
{
	if (iIndex >= m_Chrs.size())
		return;

	auto it = m_Chrs.begin();
	std::advance(it, iIndex);

	delete *it;
	m_Chrs.erase(it);
}

void CN3Scene::ChrDelete(CN3Chr* pChr)
{
	it_Chr it = m_Chrs.begin(), itEnd = m_Chrs.end();
	CN3Chr* pChrSrc;
	for(; it != itEnd; it++)
	{
		pChrSrc = *it;
		if(pChr == pChrSrc) 
		{
			delete pChrSrc;
			m_Chrs.erase(it);
			return;
		}
	}
}

void CN3Scene::ChrRelease()
{
	int iCC = (int)m_Chrs.size();
	for(int i = 0; i < iCC; i++) delete m_Chrs[i];
	m_Chrs.clear();
}

bool CN3Scene::LoadDataAndResourcesFromFile(const std::string& szFN)
{
	if(szFN.empty()) return false;

	char szPath[512] = "", szDrv[_MAX_DRIVE] = "", szDir[_MAX_DIR] = "";
	::_splitpath(szFN.c_str(), szDrv, szDir, NULL, NULL);
	::_makepath(szPath, szDrv, szDir, NULL, NULL);

	this->Release();
	this->PathSet(szPath);
	return LoadFromFile(szFN);
}

bool CN3Scene::SaveDataAndResourcesToFile(const std::string& szFN)
{
	if(szFN.empty()) return false;

	char szPath[512] = "", szDrv[_MAX_DRIVE] = "", szDir[_MAX_DIR] = "";
	::_splitpath(szFN.c_str(), szDrv, szDir, NULL, NULL);
	::_makepath(szPath, szDrv, szDir, NULL, NULL);

	this->PathSet(szPath);
	return SaveToFile(szFN);
}

void CN3Scene::DefaultCameraAdd()
{
	CN3Camera* pCamera = new CN3Camera();
	pCamera->m_szName = "DefaultCamera";
	pCamera->FileNameSet("Data\\DefaultCamera.N3Camera");
	this->CameraAdd(pCamera);
}

void CN3Scene::DefaultLightAdd()
{
	CN3Light* pLight = new CN3Light();
	pLight->m_szName = "DefaultLight";
	pLight->FileNameSet("Data\\DefaultLight.N3Light");
	int nLight = this->LightAdd(pLight) - 1;

	XMFLOAT4 ltColor(0.7f, 0.7f, 0.7f, 1.0f);
	pLight->m_Data.InitDirection(0, __Vector3(-1.0f,-1.0f,0.5f), ltColor);
	pLight->PosSet(1000.0f, 1000.0f, -1000.0f);
	pLight->m_Data.bOn = true;
	pLight->m_Data.nNumber = nLight;
}
