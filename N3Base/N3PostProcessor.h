#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <vector>
#include <memory>

using namespace DirectX;
using Microsoft::WRL::ComPtr;

enum class PostProcessEffect
{
    Bloom,
    MotionBlur,
    DepthOfField,
    SSAO,
    SSR,
    ColorGrading,
    FXAA,
    Vignette,
    ChromaticAberration,
    FilmGrain,
    ToneMapping
};

struct BloomParams
{
    float Threshold;
    float Intensity;
    float SoftKnee;
    float Scatter;
    float Clamp;
    bool Dirt;
    XMFLOAT3 DirtTint;
};

struct MotionBlurParams
{
    float Intensity;
    float SampleCount;
    bool CameraOnly;
    float VelocityScale;
    float MaxVelocity;
};

struct DOFParams
{
    float FocalDistance;
    float FocalLength;
    float FocalRegion;
    float NearBlurScale;
    float FarBlurScale;
    float MaxBlurSize;
    bool HighQuality;
};

struct SSAOParams
{
    float Radius;
    float Bias;
    float Intensity;
    float Scale;
    int SampleCount;
    bool BlurEnabled;
    float BlurRadius;
    float BlurSharpness;
};

struct SSRParams
{
    float MaxDistance;
    float Resolution;
    float Thickness;
    float BRDFBias;
    bool TraceEverywhere;
    bool UseMipmap;
};

struct ColorGradingParams
{
    XMFLOAT3 ColorFilter;
    float Exposure;
    float Contrast;
    float Saturation;
    XMFLOAT3 ColorBalance;
    XMFLOAT3 ChannelMixer;
    bool UseLUT;
    std::string LUTTexturePath;
};

class CN3PostProcessor : public CN3Base
{
public:
    CN3PostProcessor();
    virtual ~CN3PostProcessor();
    
    void Release();
    bool Create(UINT width, UINT height);
    void OnResize(UINT width, UINT height);
    void Process();
    
    void EnableEffect(PostProcessEffect effect, bool enable);
    bool IsEffectEnabled(PostProcessEffect effect) const;
    
    void SetBloomParams(const BloomParams& params);
    void SetMotionBlurParams(const MotionBlurParams& params);
    void SetDOFParams(const DOFParams& params);
    void SetSSAOParams(const SSAOParams& params);
    void SetSSRParams(const SSRParams& params);
    void SetColorGradingParams(const ColorGradingParams& params);
    
    const BloomParams& GetBloomParams() const { return m_BloomParams; }
    const MotionBlurParams& GetMotionBlurParams() const { return m_MotionBlurParams; }
    const DOFParams& GetDOFParams() const { return m_DOFParams; }
    const SSAOParams& GetSSAOParams() const { return m_SSAOParams; }
    const SSRParams& GetSSRParams() const { return m_SSRParams; }
    const ColorGradingParams& GetColorGradingParams() const { return m_ColorGradingParams; }
    
protected:
    bool CreateRenderTargets();
    bool CreateShaders();
    bool CreateBuffers();
    
    void ProcessBloom();
    void ProcessMotionBlur();
    void ProcessDOF();
    void ProcessSSAO();
    void ProcessSSR();
    void ProcessColorGrading();
    void ProcessFXAA();
    void ProcessVignette();
    void ProcessChromaticAberration();
    void ProcessFilmGrain();
    void ProcessToneMapping();
    
    void GenerateBloomTexture();
    void BlurTexture(ID3D11ShaderResourceView* input, ID3D11RenderTargetView* output,
                    float radius);
    
protected:
    UINT m_Width;
    UINT m_Height;
    
    std::vector<bool> m_EnabledEffects;
    
    BloomParams m_BloomParams;
    MotionBlurParams m_MotionBlurParams;
    DOFParams m_DOFParams;
    SSAOParams m_SSAOParams;
    SSRParams m_SSRParams;
    ColorGradingParams m_ColorGradingParams;
    
    struct RenderTarget
    {
        ComPtr<ID3D11Texture2D> Texture;
        ComPtr<ID3D11RenderTargetView> RTV;
        ComPtr<ID3D11ShaderResourceView> SRV;
    };
    
    RenderTarget m_MainTarget;
    RenderTarget m_BloomTarget;
    RenderTarget m_BlurTarget;
    RenderTarget m_DOFTarget;
    RenderTarget m_SSAOTarget;
    RenderTarget m_SSRTarget;
    RenderTarget m_TempTarget;
    
    ComPtr<ID3D11Texture2D> m_DepthStencil;
    ComPtr<ID3D11DepthStencilView> m_DSV;
    ComPtr<ID3D11ShaderResourceView> m_DepthSRV;
    
    struct PostProcessConstants
    {
        XMFLOAT4X4 ViewProj;
        XMFLOAT4X4 InvViewProj;
        XMFLOAT4 ScreenParams;
        XMFLOAT4 BloomParams;
        XMFLOAT4 DOFParams;
        XMFLOAT4 MotionParams;
        XMFLOAT4 SSAOParams;
        XMFLOAT4 SSRParams;
        XMFLOAT4 ColorBalance;
        XMFLOAT4 ColorFilter;
        XMFLOAT4 Misc;
    };
    
    ComPtr<ID3D11Buffer> m_ConstantBuffer;
    
    ComPtr<ID3D11SamplerState> m_LinearSampler;
    ComPtr<ID3D11SamplerState> m_PointSampler;
    ComPtr<ID3D11BlendState> m_AdditiveBlend;
    ComPtr<ID3D11RasterizerState> m_RasterState;
    ComPtr<ID3D11DepthStencilState> m_DepthState;
    
    ComPtr<ID3D11ShaderResourceView> m_ColorLUT;
    
    ComPtr<ID3D11ShaderResourceView> m_RandomTexture;
    
    ComPtr<ID3D11ShaderResourceView> m_PrevFrameSRV;
    XMFLOAT4X4 m_PrevViewProj;
};
