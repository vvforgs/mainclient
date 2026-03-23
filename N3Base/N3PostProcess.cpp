#include "StdAfxBase.h"
#include "N3PostProcess.h"

CN3PostProcess::CN3PostProcess()
    : m_Width(0)
    , m_Height(0)
{
}

CN3PostProcess::~CN3PostProcess()
{
    Release();
}

void CN3PostProcess::Release()
{
    m_SceneTarget.Release();
    m_BloomTarget.Release();
    m_BlurTarget.Release();

    m_VertexShader.Reset();
    m_PixelShader.Reset();
    m_ConstantBuffer.Reset();
    m_LinearSampler.Reset();

    CN3Base::Release();
}

bool CN3PostProcess::Init(UINT width, UINT height)
{
    Release();

    m_Width = width;
    m_Height = height;

    if (!m_SceneTarget.Create(width, height, DXGI_FORMAT_R8G8B8A8_UNORM, true))
        return false;

    if (!m_BloomTarget.Create(width / 2, height / 2, DXGI_FORMAT_R16G16B16A16_FLOAT, false))
        return false;

    if (!m_BlurTarget.Create(width / 2, height / 2, DXGI_FORMAT_R16G16B16A16_FLOAT, false))
        return false;

    if (!CreateShaders())
        return false;

    if (!CreateBuffers())
        return false;

    m_Params.ScreenSize.x = static_cast<float>(width);
    m_Params.ScreenSize.y = static_cast<float>(height);
    UpdateConstantBuffer();

    return true;
}

bool CN3PostProcess::CreateShaders()
{
    ComPtr<ID3DBlob> vsBlob;
    ComPtr<ID3DBlob> psBlob;
    ComPtr<ID3DBlob> errorBlob;

    UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef _DEBUG
    flags |= D3DCOMPILE_DEBUG;
#endif

    HRESULT hr = D3DCompileFromFile(L"Shaders/PostProcessVS.hlsl", nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE,
                                   "main", "vs_5_0", flags, 0, &vsBlob, &errorBlob);
    if (FAILED(hr))
    {
        if (errorBlob)
            OutputDebugStringA(static_cast<char*>(errorBlob->GetBufferPointer()));
        return false;
    }

    hr = s_lpD3DDev->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(),
                                       nullptr, m_VertexShader.GetAddressOf());
    if (FAILED(hr))
        return false;

    hr = D3DCompileFromFile(L"Shaders/PostProcessPS.hlsl", nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE,
                           "main", "ps_5_0", flags, 0, &psBlob, &errorBlob);
    if (FAILED(hr))
    {
        if (errorBlob)
            OutputDebugStringA(static_cast<char*>(errorBlob->GetBufferPointer()));
        return false;
    }

    hr = s_lpD3DDev->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(),
                                      nullptr, m_PixelShader.GetAddressOf());
    if (FAILED(hr))
        return false;

    return true;
}

bool CN3PostProcess::CreateBuffers()
{
    D3D11_BUFFER_DESC bufferDesc;
    ZeroMemory(&bufferDesc, sizeof(bufferDesc));
    bufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    bufferDesc.ByteWidth = sizeof(PostProcessParams);
    bufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    HRESULT hr = s_lpD3DDev->CreateBuffer(&bufferDesc, nullptr, m_ConstantBuffer.GetAddressOf());
    if (FAILED(hr))
        return false;

    D3D11_SAMPLER_DESC samplerDesc;
    ZeroMemory(&samplerDesc, sizeof(samplerDesc));
    samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
    samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
    samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
    samplerDesc.MinLOD = 0;
    samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;

    hr = s_lpD3DDev->CreateSamplerState(&samplerDesc, m_LinearSampler.GetAddressOf());
    if (FAILED(hr))
        return false;

    return true;
}

void CN3PostProcess::UpdateConstantBuffer()
{
    ID3D11DeviceContext* pContext = nullptr;
    s_lpD3DDev->GetImmediateContext(&pContext);
    if (!pContext)
        return;

    D3D11_MAPPED_SUBRESOURCE mappedResource;
    if (SUCCEEDED(pContext->Map(m_ConstantBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource)))
    {
        memcpy(mappedResource.pData, &m_Params, sizeof(PostProcessParams));
        pContext->Unmap(m_ConstantBuffer.Get(), 0);
    }
}

void CN3PostProcess::OnResize(UINT width, UINT height)
{
    if (m_Width == width && m_Height == height)
        return;

    m_Width = width;
    m_Height = height;

    m_SceneTarget.Create(width, height, DXGI_FORMAT_R8G8B8A8_UNORM, true);
    m_BloomTarget.Create(width / 2, height / 2, DXGI_FORMAT_R16G16B16A16_FLOAT, false);
    m_BlurTarget.Create(width / 2, height / 2, DXGI_FORMAT_R16G16B16A16_FLOAT, false);

    m_Params.ScreenSize.x = static_cast<float>(width);
    m_Params.ScreenSize.y = static_cast<float>(height);
    UpdateConstantBuffer();
}

void CN3PostProcess::SetParameters(const PostProcessParams& params)
{
    m_Params = params;
    UpdateConstantBuffer();
}

void CN3PostProcess::BeginScene()
{
    m_SceneTarget.SetRenderTarget();
    float clearColor[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    m_SceneTarget.Clear(clearColor);
    m_SceneTarget.ClearDepth();
}

void CN3PostProcess::EndScene()
{
    m_SceneTarget.RestoreRenderTarget();
}

void CN3PostProcess::RenderBloom()
{
    ID3D11DeviceContext* pContext = nullptr;
    s_lpD3DDev->GetImmediateContext(&pContext);
    if (!pContext)
        return;

    m_BloomTarget.SetRenderTarget();
    
    pContext->VSSetShader(m_VertexShader.Get(), nullptr, 0);
    pContext->PSSetShader(m_PixelShader.Get(), nullptr, 0);
    pContext->PSSetConstantBuffers(0, 1, m_ConstantBuffer.GetAddressOf());
    pContext->PSSetSamplers(0, 1, m_LinearSampler.GetAddressOf());
    pContext->PSSetShaderResources(0, 1, &m_SceneTarget.GetShaderResourceView());

    pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    pContext->Draw(3, 0);

    m_BloomTarget.RestoreRenderTarget();

    m_Params.BlurDirection = XMFLOAT2(1.0f, 0.0f);
    UpdateConstantBuffer();

    m_BlurTarget.SetRenderTarget();
    pContext->PSSetShaderResources(0, 1, &m_BloomTarget.GetShaderResourceView());
    pContext->Draw(3, 0);
    m_BlurTarget.RestoreRenderTarget();

    m_Params.BlurDirection = XMFLOAT2(0.0f, 1.0f);
    UpdateConstantBuffer();

    m_BloomTarget.SetRenderTarget();
    pContext->PSSetShaderResources(0, 1, &m_BlurTarget.GetShaderResourceView());
    pContext->Draw(3, 0);
    m_BloomTarget.RestoreRenderTarget();
}

void CN3PostProcess::RenderFinalPass()
{
    ID3D11DeviceContext* pContext = nullptr;
    s_lpD3DDev->GetImmediateContext(&pContext);
    if (!pContext)
        return;

    m_Params.BlurDirection = XMFLOAT2(0.0f, 0.0f);
    UpdateConstantBuffer();

    pContext->VSSetShader(m_VertexShader.Get(), nullptr, 0);
    pContext->PSSetShader(m_PixelShader.Get(), nullptr, 0);
    pContext->PSSetConstantBuffers(0, 1, m_ConstantBuffer.GetAddressOf());
    pContext->PSSetSamplers(0, 1, m_LinearSampler.GetAddressOf());
    
    ID3D11ShaderResourceView* resources[] = {
        m_SceneTarget.GetShaderResourceView(),
        m_BloomTarget.GetShaderResourceView()
    };
    pContext->PSSetShaderResources(0, 2, resources);

    pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    pContext->Draw(3, 0);

    ID3D11ShaderResourceView* nullResources[] = { nullptr, nullptr };
    pContext->PSSetShaderResources(0, 2, nullResources);
}
