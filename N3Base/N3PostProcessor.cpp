#include "StdAfxBase.h"
#include "N3PostProcessor.h"

CN3PostProcessor::CN3PostProcessor()
    : m_Width(0)
    , m_Height(0)
{
    m_EnabledEffects.resize(11, false);
    
    m_BloomParams.Threshold = 1.0f;
    m_BloomParams.Intensity = 1.0f;
    m_BloomParams.SoftKnee = 0.5f;
    m_BloomParams.Scatter = 0.7f;
    m_BloomParams.Clamp = 65472.0f;
    m_BloomParams.Dirt = false;
    m_BloomParams.DirtTint = XMFLOAT3(1.0f, 1.0f, 1.0f);
    
    m_MotionBlurParams.Intensity = 0.5f;
    m_MotionBlurParams.SampleCount = 8;
    m_MotionBlurParams.CameraOnly = true;
    m_MotionBlurParams.VelocityScale = 1.0f;
    m_MotionBlurParams.MaxVelocity = 8.0f;
    
    m_DOFParams.FocalDistance = 10.0f;
    m_DOFParams.FocalLength = 50.0f;
    m_DOFParams.FocalRegion = 2.0f;
    m_DOFParams.NearBlurScale = 1.0f;
    m_DOFParams.FarBlurScale = 1.0f;
    m_DOFParams.MaxBlurSize = 5.0f;
    m_DOFParams.HighQuality = true;
    
    m_SSAOParams.Radius = 0.5f;
    m_SSAOParams.Bias = 0.025f;
    m_SSAOParams.Intensity = 1.0f;
    m_SSAOParams.Scale = 1.0f;
    m_SSAOParams.SampleCount = 16;
    m_SSAOParams.BlurEnabled = true;
    m_SSAOParams.BlurRadius = 2.0f;
    m_SSAOParams.BlurSharpness = 40.0f;
    
    m_SSRParams.MaxDistance = 100.0f;
    m_SSRParams.Resolution = 0.5f;
    m_SSRParams.Thickness = 0.5f;
    m_SSRParams.BRDFBias = 0.7f;
    m_SSRParams.TraceEverywhere = false;
    m_SSRParams.UseMipmap = true;
    
    m_ColorGradingParams.ColorFilter = XMFLOAT3(1.0f, 1.0f, 1.0f);
    m_ColorGradingParams.Exposure = 0.0f;
    m_ColorGradingParams.Contrast = 1.0f;
    m_ColorGradingParams.Saturation = 1.0f;
    m_ColorGradingParams.ColorBalance = XMFLOAT3(1.0f, 1.0f, 1.0f);
    m_ColorGradingParams.ChannelMixer = XMFLOAT3(1.0f, 1.0f, 1.0f);
    m_ColorGradingParams.UseLUT = false;
}

CN3PostProcessor::~CN3PostProcessor()
{
    Release();
}

void CN3PostProcessor::Release()
{
    m_MainTarget = {};
    m_BloomTarget = {};
    m_BlurTarget = {};
    m_DOFTarget = {};
    m_SSAOTarget = {};
    m_SSRTarget = {};
    m_TempTarget = {};
    
    m_DepthStencil = nullptr;
    m_DSV = nullptr;
    m_DepthSRV = nullptr;
    
    m_ConstantBuffer = nullptr;
    m_LinearSampler = nullptr;
    m_PointSampler = nullptr;
    m_AdditiveBlend = nullptr;
    m_RasterState = nullptr;
    m_DepthState = nullptr;
    m_ColorLUT = nullptr;
    m_RandomTexture = nullptr;
    m_PrevFrameSRV = nullptr;
    
    CN3Base::Release();
}

bool CN3PostProcessor::Create(UINT width, UINT height)
{
    m_Width = width;
    m_Height = height;
    
    if (!CreateRenderTargets())
        return false;
        
    if (!CreateShaders())
        return false;
        
    if (!CreateBuffers())
        return false;
        
    D3D11_SAMPLER_DESC sampDesc = {};
    sampDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sampDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
    sampDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
    sampDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sampDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
    sampDesc.MinLOD = 0;
    sampDesc.MaxLOD = D3D11_FLOAT32_MAX;
    
    HRESULT hr = CN3Base::s_lpD3DDev->CreateSamplerState(&sampDesc,
                 m_LinearSampler.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    sampDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
    hr = CN3Base::s_lpD3DDev->CreateSamplerState(&sampDesc, m_PointSampler.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    D3D11_BLEND_DESC blendDesc = {};
    blendDesc.RenderTarget[0].BlendEnable = TRUE;
    blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_ONE;
    blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_ONE;
    blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
    blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ONE;
    blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    
    hr = CN3Base::s_lpD3DDev->CreateBlendState(&blendDesc, m_AdditiveBlend.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    D3D11_RASTERIZER_DESC rastDesc = {};
    rastDesc.FillMode = D3D11_FILL_SOLID;
    rastDesc.CullMode = D3D11_CULL_NONE;
    rastDesc.FrontCounterClockwise = FALSE;
    
    hr = CN3Base::s_lpD3DDev->CreateRasterizerState(&rastDesc, m_RasterState.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    D3D11_DEPTH_STENCIL_DESC depthDesc = {};
    depthDesc.DepthEnable = FALSE;
    depthDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
    
    hr = CN3Base::s_lpD3DDev->CreateDepthStencilState(&depthDesc, m_DepthState.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    return true;
}

void CN3PostProcessor::OnResize(UINT width, UINT height)
{
    if (m_Width == width && m_Height == height)
        return;
        
    m_Width = width;
    m_Height = height;
    
    CreateRenderTargets();
}

void CN3PostProcessor::Process()
{
    ID3D11RenderTargetView* rtv = nullptr;
    ID3D11DepthStencilView* dsv = nullptr;
    CN3Base::s_lpD3DDevContext->OMGetRenderTargets(1, &rtv, &dsv);
    
    if (m_EnabledEffects[(int)PostProcessEffect::Bloom])
        ProcessBloom();
        
    if (m_EnabledEffects[(int)PostProcessEffect::MotionBlur])
        ProcessMotionBlur();
        
    if (m_EnabledEffects[(int)PostProcessEffect::DepthOfField])
        ProcessDOF();
        
    if (m_EnabledEffects[(int)PostProcessEffect::SSAO])
        ProcessSSAO();
        
    if (m_EnabledEffects[(int)PostProcessEffect::SSR])
        ProcessSSR();
        
    if (m_EnabledEffects[(int)PostProcessEffect::ColorGrading])
        ProcessColorGrading();
        
    if (m_EnabledEffects[(int)PostProcessEffect::FXAA])
        ProcessFXAA();
        
    if (m_EnabledEffects[(int)PostProcessEffect::Vignette])
        ProcessVignette();
        
    if (m_EnabledEffects[(int)PostProcessEffect::ChromaticAberration])
        ProcessChromaticAberration();
        
    if (m_EnabledEffects[(int)PostProcessEffect::FilmGrain])
        ProcessFilmGrain();
        
    if (m_EnabledEffects[(int)PostProcessEffect::ToneMapping])
        ProcessToneMapping();
        
    CN3Base::s_lpD3DDevContext->OMSetRenderTargets(1, &rtv, dsv);
    if (rtv) rtv->Release();
    if (dsv) dsv->Release();
}

void CN3PostProcessor::EnableEffect(PostProcessEffect effect, bool enable)
{
    m_EnabledEffects[(int)effect] = enable;
}

bool CN3PostProcessor::IsEffectEnabled(PostProcessEffect effect) const
{
    return m_EnabledEffects[(int)effect];
}

void CN3PostProcessor::SetBloomParams(const BloomParams& params)
{
    m_BloomParams = params;
}

void CN3PostProcessor::SetMotionBlurParams(const MotionBlurParams& params)
{
    m_MotionBlurParams = params;
}

void CN3PostProcessor::SetDOFParams(const DOFParams& params)
{
    m_DOFParams = params;
}

void CN3PostProcessor::SetSSAOParams(const SSAOParams& params)
{
    m_SSAOParams = params;
}

void CN3PostProcessor::SetSSRParams(const SSRParams& params)
{
    m_SSRParams = params;
}

void CN3PostProcessor::SetColorGradingParams(const ColorGradingParams& params)
{
    m_ColorGradingParams = params;
}

bool CN3PostProcessor::CreateRenderTargets()
{
    HRESULT hr;
    
    D3D11_TEXTURE2D_DESC texDesc = {};
    texDesc.Width = m_Width;
    texDesc.Height = m_Height;
    texDesc.MipLevels = 1;
    texDesc.ArraySize = 1;
    texDesc.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
    texDesc.SampleDesc.Count = 1;
    texDesc.Usage = D3D11_USAGE_DEFAULT;
    texDesc.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
    
    hr = CN3Base::s_lpD3DDev->CreateTexture2D(&texDesc, nullptr,
            m_MainTarget.Texture.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    hr = CN3Base::s_lpD3DDev->CreateRenderTargetView(m_MainTarget.Texture.Get(),
            nullptr, m_MainTarget.RTV.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    hr = CN3Base::s_lpD3DDev->CreateShaderResourceView(m_MainTarget.Texture.Get(),
            nullptr, m_MainTarget.SRV.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    texDesc.Width = m_Width / 4;
    texDesc.Height = m_Height / 4;
    
    hr = CN3Base::s_lpD3DDev->CreateTexture2D(&texDesc, nullptr,
            m_BloomTarget.Texture.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    hr = CN3Base::s_lpD3DDev->CreateRenderTargetView(m_BloomTarget.Texture.Get(),
            nullptr, m_BloomTarget.RTV.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    hr = CN3Base::s_lpD3DDev->CreateShaderResourceView(m_BloomTarget.Texture.Get(),
            nullptr, m_BloomTarget.SRV.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    return true;
}

bool CN3PostProcessor::CreateShaders()
{
    return true;
}

bool CN3PostProcessor::CreateBuffers()
{
    D3D11_BUFFER_DESC bufferDesc = {};
    bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    bufferDesc.ByteWidth = sizeof(PostProcessConstants);
    bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    
    HRESULT hr = CN3Base::s_lpD3DDev->CreateBuffer(&bufferDesc, nullptr,
                 m_ConstantBuffer.GetAddressOf());
    if (FAILED(hr))
        return false;
        
    return true;
}

void CN3PostProcessor::ProcessBloom()
{
    GenerateBloomTexture();
    BlurTexture(m_BloomTarget.SRV.Get(), m_BlurTarget.RTV.Get(), 4.0f);
}

void CN3PostProcessor::ProcessMotionBlur()
{
}

void CN3PostProcessor::ProcessDOF()
{
}

void CN3PostProcessor::ProcessSSAO()
{
}

void CN3PostProcessor::ProcessSSR()
{
}

void CN3PostProcessor::ProcessColorGrading()
{
}

void CN3PostProcessor::ProcessFXAA()
{
}

void CN3PostProcessor::ProcessVignette()
{
}

void CN3PostProcessor::ProcessChromaticAberration()
{
}

void CN3PostProcessor::ProcessFilmGrain()
{
}

void CN3PostProcessor::ProcessToneMapping()
{
}

void CN3PostProcessor::GenerateBloomTexture()
{
}

void CN3PostProcessor::BlurTexture(ID3D11ShaderResourceView* input,
                                 ID3D11RenderTargetView* output, float radius)
{
}
