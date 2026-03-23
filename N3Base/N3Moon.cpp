#include "StdAfxBase.h"
#include "N3Moon.h"
#include "My_3DStruct.h"
#include "N3Texture.h"

CN3Moon::CN3Moon()
{
    m_pTexture = nullptr;
    m_fCurRadian = XM_PI;
    m_iMoonPhaseIndex = 0;
}

CN3Moon::~CN3Moon()
{
    m_pTexture = nullptr;
}

void CN3Moon::Release()
{
    CN3Base::Release();
    m_pTexture = nullptr;
    m_pVertexBuffer.Reset();
    m_fCurRadian = XM_PI;
    m_iMoonPhaseIndex = 0;
}

void CN3Moon::Init(const std::string& szTexFN)
{
    Release();
    m_pTexture = s_MngTex.Get(szTexFN);
    __ASSERT(m_pTexture, "Texture load failed.");

    m_fMoonRatio = 0.2f;
    const float fZ = 0.9f;
    const float fRHW = 1.0f;
    uint32_t color = 0xffffffff;
    m_pVertices[0].Set(0, 0, fZ, fRHW, color, 0.0f, 0.0f);
    m_pVertices[1].Set(0, 0, fZ, fRHW, color, 1.0f, 0.0f);
    m_pVertices[2].Set(0, 0, fZ, fRHW, color, 1.0f, 1.0f);
    m_pVertices[3].Set(0, 0, fZ, fRHW, color, 0.0f, 1.0f);

    SetMoonPhase(10);
    CreateVertexBuffer();
}

void CN3Moon::Render(XMFLOAT4X4& matView, XMFLOAT4X4& matProj)
{
    XMMATRIX matWorld = XMMatrixRotationZ(m_fCurRadian);
    XMMATRIX matFinal = matWorld * XMLoadFloat4x4(&matView) * XMLoadFloat4x4(&matProj);

    XMVECTOR vMoon = XMVectorSet(5.0f, 0.0f, 0.0f, 1.0f);
    XMVECTOR vOut = XMVector3Transform(vMoon, matFinal);

    int Width = (int)s_CameraData.vp.Width;
    int Height = (int)s_CameraData.vp.Height;
    int X = (int)s_CameraData.vp.TopLeftX;
    int Y = (int)s_CameraData.vp.TopLeftY;
    
    XMFLOAT4 vOutF;
    XMStoreFloat4(&vOutF, vOut);
    
    float fRHW = 1.0f / vOutF.w;
    float fZ = vOutF.z * fRHW;
    if (fZ < 0.0f || fZ > 1.0f) return;

    float fScreenX = (float)X + ((vOutF.x * fRHW + 1.0f) * Width * 0.5f);
    float fScreenY = (float)Y + ((-vOutF.y * fRHW + 1.0f) * Height * 0.5f);

    RECT rcMoon;
    int iMoonSize = (int)(Width * m_fMoonRatio) / 2;
    SetRect(&rcMoon, (int)(fScreenX - iMoonSize), (int)(fScreenY - iMoonSize), (int)(fScreenX + iMoonSize), (int)(fScreenY + iMoonSize));

    if (rcMoon.right < X || rcMoon.bottom < Y || rcMoon.left > X + Width || rcMoon.top > Y + Height) return;

    m_pVertices[0].x = (float)rcMoon.left;
    m_pVertices[0].y = (float)rcMoon.top;
    m_pVertices[1].x = (float)rcMoon.right;
    m_pVertices[1].y = (float)rcMoon.top;
    m_pVertices[2].x = (float)rcMoon.right;
    m_pVertices[2].y = (float)rcMoon.bottom;
    m_pVertices[3].x = (float)rcMoon.left;
    m_pVertices[3].y = (float)rcMoon.bottom;

    if (m_pTexture)
    {
        ID3D11ShaderResourceView* pSRV = m_pTexture->GetShaderResourceView();
        s_lpD3DDevContext->PSSetShaderResources(0, 1, &pSRV);
    }
    else
    {
        ID3D11ShaderResourceView* pNullSRV = nullptr;
        s_lpD3DDevContext->PSSetShaderResources(0, 1, &pNullSRV);
    }

    D3D11_MAPPED_SUBRESOURCE mappedResource;
    HRESULT hr = s_lpD3DDevContext->Map(m_pVertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (SUCCEEDED(hr))
    {
        memcpy(mappedResource.pData, m_pVertices, sizeof(m_pVertices));
        s_lpD3DDevContext->Unmap(m_pVertexBuffer.Get(), 0);
    }

    UINT stride = sizeof(__VertexTransformed);
    UINT offset = 0;
    ID3D11Buffer* pVB = m_pVertexBuffer.Get();
    s_lpD3DDevContext->IASetVertexBuffers(0, 1, &pVB, &stride, &offset);
    s_lpD3DDevContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLEFAN);
    s_lpD3DDevContext->Draw(4, 0);
}

void CN3Moon::SetMoonPhase(int iIndex)
{
    iIndex %= 24;
    m_iMoonPhaseIndex = iIndex;

    int row = iIndex / 6;
    int col = iIndex % 6;
    static const float fOffsetX = 1.0f / 6.0f;
    static const float fOffsetY = 1.0f / 4.0f;
    m_pVertices[0].tu = fOffsetX * col;
    m_pVertices[0].tv = fOffsetY * (row);
    m_pVertices[1].tu = fOffsetX * (col + 1);
    m_pVertices[1].tv = fOffsetY * (row);
    m_pVertices[2].tu = fOffsetX * (col + 1);
    m_pVertices[2].tv = fOffsetY * (row + 1);
    m_pVertices[3].tu = fOffsetX * col;
    m_pVertices[3].tv = fOffsetY * (row + 1);
}

bool CN3Moon::CreateVertexBuffer()
{
    D3D11_BUFFER_DESC bd = {};
    bd.Usage = D3D11_USAGE_DYNAMIC;
    bd.ByteWidth = sizeof(m_pVertices);
    bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    HRESULT hr = s_lpD3DDev->CreateBuffer(&bd, nullptr, &m_pVertexBuffer);
    return SUCCEEDED(hr);
}
