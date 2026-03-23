#pragma once

#include "N3Base.h"
#include "N3RenderTarget.h"
#include <d3d11.h>
#include <wrl/client.h>
#include <DirectXMath.h>

using namespace DirectX;
using Microsoft::WRL::ComPtr;

struct PostProcessParams
{
    float Brightness;
    float Contrast;
    float Saturation;
    float VignetteStrength;
    XMFLOAT2 BlurDirection;
    XMFLOAT2 ScreenSize;

    PostProcessParams()
        : Brightness(1.0f)
        , Contrast(1.0f)
        , Saturation(1.0f)
        , VignetteStrength(0.0f)
        , BlurDirection(0.0f, 0.0f)
        , ScreenSize(0.0f, 0.0f)
    {
    }
};

class CN3PostProcess : public CN3Base
{
public:
    CN3PostProcess();
    virtual ~CN3PostProcess();

    bool Init(UINT width, UINT height);
    void Release();

    void OnResize(UINT width, UINT height);
    void SetParameters(const PostProcessParams& params);

    void BeginScene();
    void EndScene();

    void RenderBloom();
    void RenderFinalPass();

protected:
    bool CreateShaders();
    bool CreateBuffers();
    void UpdateConstantBuffer();

protected:
    UINT m_Width;
    UINT m_Height;
    PostProcessParams m_Params;

    CN3RenderTarget m_SceneTarget;
    CN3RenderTarget m_BloomTarget;
    CN3RenderTarget m_BlurTarget;

    ComPtr<ID3D11VertexShader> m_VertexShader;
    ComPtr<ID3D11PixelShader> m_PixelShader;

    ComPtr<ID3D11Buffer> m_ConstantBuffer;

    ComPtr<ID3D11SamplerState> m_LinearSampler;
};
