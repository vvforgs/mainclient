#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

#define MAX_RIVER_TEX 32

class CN3River : public CN3Base
{
public:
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
        ComPtr<ID3D11ShaderResourceView> TexWaveSRV;

        _RIVER_INFO() 
        {
            pVertices = nullptr; 
            pwIndex = nullptr; 
            pDiff = nullptr;
            TexWaveSRV = nullptr;
        }
        
        ~_RIVER_INFO() 
        {
            if (pVertices) delete[] pVertices, pVertices = nullptr;
            if (pwIndex) delete[] pwIndex, pwIndex = nullptr;
            if (pDiff) delete[] pDiff, pDiff = nullptr;
            TexWaveSRV = nullptr;
        }
    };

protected:
    _RIVER_INFO* m_pRiverInfo;
    int m_iRiverCount;
    ComPtr<ID3D11ShaderResourceView> m_pTexRiverSRV[MAX_RIVER_TEX];
    float m_fTexIndex;
    
    void UpdateWaterPositions();
    bool CreateBuffers(_RIVER_INFO* pInfo);

public:
    CN3River();
    virtual ~CN3River();
    
    void Release() override;
    bool Load(HANDLE hFile);
    void Render();
    void Tick();
};
