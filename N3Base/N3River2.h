#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

#define MAX_RIVER_TEX	32

class CN3River2 : public CN3Base
{
public:
	CN3River2();
	virtual ~CN3River2();

	struct __VertexRiver
	{
		float x, y, z;
		float nx, ny, nz;
		uint32_t color;
		float u, v, u2, v2;
		
		void Set(float sx, float sy, float sz, float snx, float sny, float snz, uint32_t scolor, float su, float sv, float su2, float sv2)
		{
			x = sx; y = sy; z = sz;
			nx = snx; ny = sny; nz = snz;
			color = scolor;
			u = su; v = sv;
			u2 = su2; v2 = sv2;
		}
	};

	struct _RIVER_DIFF
	{
		float fDiff;
		float fWeight;
	};

	struct _RIVER_INFO
	{
		int iVC;
		int iIC;
		__VertexRiver* pVertices;
		uint16_t* pwIndex;
		_RIVER_DIFF* pDiff;

		bool m_bTick2Rand;
		__Vector3 m_vCenterPo;
		float m_fRadius;

		ComPtr<ID3D11Buffer> VertexBuffer;
		ComPtr<ID3D11Buffer> IndexBuffer;

		_RIVER_INFO()
		{
			pVertices = nullptr;
			pwIndex = nullptr;
			pDiff = nullptr;
		}
		
		~_RIVER_INFO()
		{
			if (pVertices) delete[] pVertices, pVertices = nullptr;
			if (pwIndex) delete[] pwIndex, pwIndex = nullptr;
			if (pDiff) delete[] pDiff, pDiff = nullptr;
		}
	};

protected:
	_RIVER_INFO* m_pRiverInfo;
	int m_iRiverCount;

	ID3D11ShaderResourceView* m_pTexRiverSRV[MAX_RIVER_TEX];
	ID3D11ShaderResourceView* m_pTexWaveSRV;

	float m_fTexIndex;
	
	void UpdateWaterPositions();
	void UpdateVertexBuffer(_RIVER_INFO* pInfo);
	bool CreateBuffers(_RIVER_INFO* pInfo);

public:
	virtual bool Load(HANDLE hFile) override;
	void Render() override;
	void Tick() override;
	void Init(const std::string& TexPath);
};
