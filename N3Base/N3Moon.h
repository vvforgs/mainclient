#pragma once

#include "N3Base.h"
#include <string>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

class CN3Texture;

class CN3Moon : public CN3Base
{
#ifdef _N3TOOL
    friend class CN3SkyMng;
#endif

public:
    CN3Moon();
    virtual ~CN3Moon();

    int GetMoonPhaseIndex() const { return m_iMoonPhaseIndex; }

    void Init(const std::string& szTexFN);
    void SetMoonPhase(int iIndex);
    void SetCurAngle(float fAngle) { m_fCurRadian = XMConvertToRadians(fAngle); }

    void Render(XMFLOAT4X4& matView, XMFLOAT4X4& matProj);
    void Release();

protected:
    __VertexTransformed m_pVertices[4];
    CN3Texture* m_pTexture;
    ComPtr<ID3D11Buffer> m_pVertexBuffer;
    float m_fCurRadian;
    float m_fMoonRatio;
    int m_iMoonPhaseIndex;

    bool CreateVertexBuffer();
};
