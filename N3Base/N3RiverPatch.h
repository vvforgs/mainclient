#pragma once

#include "N3Base.h"
#include "N3Vertex.h"

struct __VertexRiver : public __VertexXyzT2
{
	uint16_t index;
};

struct __River
{
	int16_t iRiverID;
	int iVertexCount;
	__VertexRiver* pVertices;

	__River() { pVertices = nullptr; }
	~__River() { if (pVertices) { delete[] pVertices; pVertices = nullptr; } }
};

struct __RiverEx
{
	int16_t iRiverID;
	int iVertexCount;
	__VertexXyzT2* pVertices;

	int iIndexCount;
	uint16_t* pIndices;

	__RiverEx() { pVertices = nullptr; pIndices = nullptr; }
	~__RiverEx()
	{
		if (pVertices) { delete[] pVertices; pVertices = nullptr; }
		if (pIndices) { delete[] pIndices; pIndices = nullptr; }
	}
};

class CN3RiverPatch : public CN3Base
{
public:
	CN3RiverPatch();
	virtual ~CN3RiverPatch();

	int GetRiverCount() const { return m_iRiverCount; }
	__River* GetRiver(int iIndex)
	{
		if (iIndex >= 0 && iIndex < m_iRiverCount)
			return (m_pRivers + iIndex);
		return nullptr;
	}

protected:
	int m_iRiverCount;
	__River* m_pRivers;

public:
	virtual void Release() override;
	virtual bool Load(HANDLE hFile) override;
	virtual bool Save(HANDLE hFile) override;

	__River* CreateRiver(int iRiverCount);
	__River* GetRiverByID(int iRiverID);
};
