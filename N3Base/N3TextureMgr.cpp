#include "StdAfxBase.h"
#include "N3TextureMgr.h"
#include <DirectXTex.h>

using namespace DirectX;

std::unordered_map<std::string, CN3TextureMgr::TextureData> CN3TextureMgr::s_Textures;

CN3TextureMgr::CN3TextureMgr()
{
}

CN3TextureMgr::~CN3TextureMgr()
{
    ReleaseAllTextures();
}

HRESULT CN3TextureMgr::LoadTextureFromFile(
    const std::string& textureName,
    const std::wstring& fileName,
    bool generateMips,
    bool sRGB)
{
    if (!s_pd3dDevice)
        return E_FAIL;

    ReleaseTexture(textureName);

    TextureData textureData;
    HRESULT hr;

    TexMetadata metadata;
    ScratchImage scratchImage;
    
    hr = LoadFromWICFile(fileName.c_str(), WIC_FLAGS_NONE, &metadata, scratchImage);
    if (FAILED(hr))
        return hr;

    if (generateMips)
    {
        ScratchImage mipChain;
        hr = GenerateMipMaps(scratchImage.GetImages(), scratchImage.GetImageCount(), scratchImage.GetMetadata(),
            TEX_FILTER_DEFAULT, 0, mipChain);
        if (SUCCEEDED(hr))
        {
            scratchImage = std::move(mipChain);
            metadata = scratchImage.GetMetadata();
        }
    }

    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = static_cast<UINT>(metadata.width);
    desc.Height = static_cast<UINT>(metadata.height);
    desc.MipLevels = static_cast<UINT>(metadata.mipLevels);
    desc.ArraySize = static_cast<UINT>(metadata.arraySize);
    desc.Format = sRGB ? MakeSRGB(metadata.format) : metadata.format;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = generateMips ? D3D11_RESOURCE_MISC_GENERATE_MIPS : 0;

    D3D11_SUBRESOURCE_DATA initData;
    initData.pSysMem = scratchImage.GetPixels();
    initData.SysMemPitch = static_cast<UINT>(scratchImage.GetImages()->rowPitch);
    initData.SysMemSlicePitch = static_cast<UINT>(scratchImage.GetImages()->slicePitch);

    hr = s_pd3dDevice->CreateTexture2D(&desc, &initData, textureData.Texture.GetAddressOf());
    if (FAILED(hr))
        return hr;

    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
    srvDesc.Format = desc.Format;
    srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srvDesc.Texture2D.MostDetailedMip = 0;
    srvDesc.Texture2D.MipLevels = desc.MipLevels;

    hr = s_pd3dDevice->CreateShaderResourceView(textureData.Texture.Get(), &srvDesc,
        textureData.ShaderResourceView.GetAddressOf());
    if (FAILED(hr))
        return hr;

    hr = CreateSamplerState(textureName);
    if (FAILED(hr))
        return hr;

    textureData.Desc = desc;
    s_Textures[textureName] = textureData;

    return S_OK;
}

HRESULT CN3TextureMgr::CreateTexture(
    const std::string& textureName,
    UINT width,
    UINT height,
    DXGI_FORMAT format,
    const void* initData,
    bool generateMips)
{
    if (!s_pd3dDevice)
        return E_FAIL;

    ReleaseTexture(textureName);

    TextureData textureData;

    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = width;
    desc.Height = height;
    desc.MipLevels = generateMips ? 0 : 1;
    desc.ArraySize = 1;
    desc.Format = format;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE | (generateMips ? D3D11_BIND_RENDER_TARGET : 0);
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = generateMips ? D3D11_RESOURCE_MISC_GENERATE_MIPS : 0;

    D3D11_SUBRESOURCE_DATA* pInitData = nullptr;
    D3D11_SUBRESOURCE_DATA initDataDesc;

    if (initData)
    {
        initDataDesc.pSysMem = initData;
        initDataDesc.SysMemPitch = width * 4;
        initDataDesc.SysMemSlicePitch = 0;
        pInitData = &initDataDesc;
    }

    HRESULT hr = s_pd3dDevice->CreateTexture2D(&desc, pInitData, textureData.Texture.GetAddressOf());
    if (FAILED(hr))
        return hr;

    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
    srvDesc.Format = format;
    srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srvDesc.Texture2D.MostDetailedMip = 0;
    srvDesc.Texture2D.MipLevels = generateMips ? -1 : 1;

    hr = s_pd3dDevice->CreateShaderResourceView(textureData.Texture.Get(), &srvDesc,
        textureData.ShaderResourceView.GetAddressOf());
    if (FAILED(hr))
        return hr;

    hr = CreateSamplerState(textureName);
    if (FAILED(hr))
        return hr;

    if (generateMips && initData)
        s_pd3dDeviceContext->GenerateMips(textureData.ShaderResourceView.Get());

    textureData.Desc = desc;
    s_Textures[textureName] = textureData;

    return S_OK;
}

HRESULT CN3TextureMgr::CreateSamplerState(
    const std::string& textureName,
    D3D11_FILTER filter,
    D3D11_TEXTURE_ADDRESS_MODE addressMode)
{
    auto* texture = GetTexture(textureName);
    if (!texture)
        return E_FAIL;

    D3D11_SAMPLER_DESC sampDesc = {};
    sampDesc.Filter = filter;
    sampDesc.AddressU = addressMode;
    sampDesc.AddressV = addressMode;
    sampDesc.AddressW = addressMode;
    sampDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
    sampDesc.MinLOD = 0;
    sampDesc.MaxLOD = D3D11_FLOAT32_MAX;

    return s_pd3dDevice->CreateSamplerState(&sampDesc, texture->SamplerState.GetAddressOf());
}

void CN3TextureMgr::ReleaseTexture(const std::string& textureName)
{
    auto it = s_Textures.find(textureName);
    if (it != s_Textures.end())
        s_Textures.erase(it);
}

void CN3TextureMgr::ReleaseAllTextures()
{
    s_Textures.clear();
}

CN3TextureMgr::TextureData* CN3TextureMgr::GetTexture(const std::string& textureName)
{
    auto it = s_Textures.find(textureName);
    if (it != s_Textures.end())
        return &(it->second);
    return nullptr;
}

void CN3TextureMgr::SetTexture(const std::string& textureName, UINT slot)
{
    if (!s_pd3dDeviceContext)
        return;

    auto* texture = GetTexture(textureName);
    if (!texture || !texture->ShaderResourceView)
        return;

    s_pd3dDeviceContext->PSSetShaderResources(slot, 1, texture->ShaderResourceView.GetAddressOf());
}

void CN3TextureMgr::SetSampler(const std::string& textureName, UINT slot)
{
    if (!s_pd3dDeviceContext)
        return;

    auto* texture = GetTexture(textureName);
    if (!texture || !texture->SamplerState)
        return;

    s_pd3dDeviceContext->PSSetSamplers(slot, 1, texture->SamplerState.GetAddressOf());
}
