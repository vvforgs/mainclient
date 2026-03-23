#include "StdAfxBase.h"
#include "DirectXTex.h"
#include <wincodec.h>
#include <memory>

namespace DirectX
{
    HRESULT TextureHelper::CreateTextureFromFile(
        ID3D11Device* d3dDevice,
        const wchar_t* szFileName,
        ID3D11Resource** texture,
        ID3D11ShaderResourceView** textureView,
        size_t maxsize)
    {
        if (!d3dDevice || !szFileName || !texture || !textureView)
            return E_INVALIDARG;

        *texture = nullptr;
        *textureView = nullptr;

        IWICImagingFactory* pWIC = nullptr;
        HRESULT hr = CoCreateInstance(
            CLSID_WICImagingFactory,
            nullptr,
            CLSCTX_INPROC_SERVER,
            IID_PPV_ARGS(&pWIC));

        if (FAILED(hr))
            return hr;

        IWICBitmapDecoder* pDecoder = nullptr;
        hr = pWIC->CreateDecoderFromFilename(
            szFileName,
            nullptr,
            GENERIC_READ,
            WICDecodeMetadataCacheOnLoad,
            &pDecoder);

        if (SUCCEEDED(hr))
        {
            IWICBitmapFrameDecode* pFrame = nullptr;
            hr = pDecoder->GetFrame(0, &pFrame);

            if (SUCCEEDED(hr))
            {
                UINT width, height;
                hr = pFrame->GetSize(&width, &height);

                if (SUCCEEDED(hr))
                {
                    D3D11_TEXTURE2D_DESC desc = {};
                    desc.Width = width;
                    desc.Height = height;
                    desc.MipLevels = 1;
                    desc.ArraySize = 1;
                    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
                    desc.SampleDesc.Count = 1;
                    desc.Usage = D3D11_USAGE_DEFAULT;
                    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

                    std::unique_ptr<uint8_t[]> pixels(new uint8_t[width * height * 4]);
                    hr = pFrame->CopyPixels(
                        nullptr,
                        width * 4,
                        width * height * 4,
                        pixels.get());

                    if (SUCCEEDED(hr))
                    {
                        D3D11_SUBRESOURCE_DATA initData = {};
                        initData.pSysMem = pixels.get();
                        initData.SysMemPitch = width * 4;

                        ID3D11Texture2D* tex2D = nullptr;
                        hr = d3dDevice->CreateTexture2D(&desc, &initData, &tex2D);

                        if (SUCCEEDED(hr))
                        {
                            D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
                            srvDesc.Format = desc.Format;
                            srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
                            srvDesc.Texture2D.MipLevels = 1;

                            hr = d3dDevice->CreateShaderResourceView(tex2D, &srvDesc, textureView);
                            if (SUCCEEDED(hr))
                            {
                                *texture = tex2D;
                            }
                            else
                            {
                                tex2D->Release();
                            }
                        }
                    }
                }
                pFrame->Release();
            }
            pDecoder->Release();
        }
        pWIC->Release();

        return hr;
    }

    HRESULT TextureHelper::CreateTextureFromMemory(
        ID3D11Device* d3dDevice,
        const uint8_t* pSource,
        size_t size,
        ID3D11Resource** texture,
        ID3D11ShaderResourceView** textureView,
        size_t maxsize)
    {
        if (!d3dDevice || !pSource || !size || !texture || !textureView)
            return E_INVALIDARG;

        *texture = nullptr;
        *textureView = nullptr;

        IWICImagingFactory* pWIC = nullptr;
        HRESULT hr = CoCreateInstance(
            CLSID_WICImagingFactory,
            nullptr,
            CLSCTX_INPROC_SERVER,
            IID_PPV_ARGS(&pWIC));

        if (FAILED(hr))
            return hr;

        IWICStream* pStream = nullptr;
        hr = pWIC->CreateStream(&pStream);

        if (SUCCEEDED(hr))
        {
            hr = pStream->InitializeFromMemory(
                const_cast<BYTE*>(pSource),
                static_cast<DWORD>(size));

            if (SUCCEEDED(hr))
            {
                IWICBitmapDecoder* pDecoder = nullptr;
                hr = pWIC->CreateDecoderFromStream(
                    pStream,
                    nullptr,
                    WICDecodeMetadataCacheOnLoad,
                    &pDecoder);

                if (SUCCEEDED(hr))
                {
                    IWICBitmapFrameDecode* pFrame = nullptr;
                    hr = pDecoder->GetFrame(0, &pFrame);

                    if (SUCCEEDED(hr))
                    {
                        UINT width, height;
                        hr = pFrame->GetSize(&width, &height);

                        if (SUCCEEDED(hr))
                        {
                            D3D11_TEXTURE2D_DESC desc = {};
                            desc.Width = width;
                            desc.Height = height;
                            desc.MipLevels = 1;
                            desc.ArraySize = 1;
                            desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
                            desc.SampleDesc.Count = 1;
                            desc.Usage = D3D11_USAGE_DEFAULT;
                            desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;

                            std::unique_ptr<uint8_t[]> pixels(new uint8_t[width * height * 4]);
                            hr = pFrame->CopyPixels(
                                nullptr,
                                width * 4,
                                width * height * 4,
                                pixels.get());

                            if (SUCCEEDED(hr))
                            {
                                D3D11_SUBRESOURCE_DATA initData = {};
                                initData.pSysMem = pixels.get();
                                initData.SysMemPitch = width * 4;

                                ID3D11Texture2D* tex2D = nullptr;
                                hr = d3dDevice->CreateTexture2D(&desc, &initData, &tex2D);

                                if (SUCCEEDED(hr))
                                {
                                    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
                                    srvDesc.Format = desc.Format;
                                    srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
                                    srvDesc.Texture2D.MipLevels = 1;

                                    hr = d3dDevice->CreateShaderResourceView(tex2D, &srvDesc, textureView);
                                    if (SUCCEEDED(hr))
                                    {
                                        *texture = tex2D;
                                    }
                                    else
                                    {
                                        tex2D->Release();
                                    }
                                }
                            }
                        }
                        pFrame->Release();
                    }
                    pDecoder->Release();
                }
            }
            pStream->Release();
        }
        pWIC->Release();

        return hr;
    }
}
