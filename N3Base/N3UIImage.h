#if !defined(AFX_N3UIIMAGE_H__80AE123C_5A12_4A0E_9CF0_511ED98BB896__INCLUDED_)
#define AFX_N3UIIMAGE_H__80AE123C_5A12_4A0E_9CF0_511ED98BB896__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "N3UIBase.h"
#include <d3d11.h>
#include <wrl/client.h>
#include <DirectXMath.h>

using Microsoft::WRL::ComPtr;
using namespace DirectX;

class CN3Texture;
class CN3UIImage : public CN3UIBase  
{
#ifdef _N3TOOL
friend class CPropertyView;
#endif

public:
    CN3UIImage();
    virtual ~CN3UIImage();

public:
    __FLOAT_RECT* GetUVRect() { return &m_frcUVRect; }
    
protected:
    ComPtr<ID3D11Buffer> m_pVertexBuffer;
    ComPtr<ID3D11ShaderResourceView> m_pTextureRV;
    
    CN3Texture* m_pTexRef;
    std::string m_szTexFN;
    __FLOAT_RECT m_frcUVRect;
    XMFLOAT4 m_Color;

    float m_fAnimFrame;
    int m_iAnimCount;
    float m_fCurAnimFrame;
    CN3UIImage** m_pAnimImagesRef;

    bool CreateVertexBuffer();
    void UpdateVertexBuffer();
    void ReleaseResources();

public:
    XMFLOAT4 GetColor() const { return m_Color; }
    CN3Texture* GetTex() const { return m_pTexRef; }

    void SetTex(const std::string& szFN);
    void SetUVRect(float left, float top, float right, float bottom);
    void SetColor(const XMFLOAT4& color);

    virtual void SetRegion(const RECT& Rect);
    virtual BOOL MoveOffset(int iOffsetX, int iOffsetY);
    virtual void Release();
    virtual void Tick();
    virtual void Render();
    virtual void RenderIconWrapper();
    virtual void Init(CN3UIBase* pParent);
    virtual bool Load(HANDLE hFile);
    virtual void operator = (const CN3UIImage& other);

#ifdef _N3TOOL
public:
    virtual bool Save(HANDLE hFile);
    virtual void ChangeImagePath(const std::string& szPathOld, const std::string& szPathNew);
    void GatherImageFileName(std::set<std::string>& setImgFile);
    std::string GetTexFN() { return m_szTexFN; }

    void ReorderChildImage();
    void SetAnimImage(int iAnimCount);
    CN3UIImage* GetChildImage(int iIndex);
    virtual bool ReplaceAllTextures(const std::string& strFind, const std::string& strReplace);
#endif
};

#endif
