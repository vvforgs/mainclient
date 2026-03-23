#include "StdAfxBase.h"
#include "N3Texture.h"
#include "N3BaseFileAccess.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3Texture::CN3Texture()
{
    m_dwType |= OBJ_TEXTURE;
    memset(&m_Header, 0, sizeof(m_Header));
}

CN3Texture::~CN3Texture()
{
    Release();
}

void CN3Texture::Release()
{
    m_pSamplerState.Reset();
    m_pSRV.Reset();
    m_pTexture.Reset();
    memset(&m_Header, 0, sizeof(m_Header));
    CN3BaseFileAccess::Release();
}

bool CN3Texture::Create(uint32_t width, uint32_t height, DXGI_FORMAT format, bool bGenerateMipMap)
{
    if(width <= 0 || height <= 0) return false;
    
    Release();
    
    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = width;
    desc.Height = height;
    desc.MipLevels = bGenerateMipMap ? 0 : 1;
    desc.ArraySize = 1;
    desc.Format = format;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    if(bGenerateMipMap) desc.BindFlags |= D3D11_BIND_RENDER_TARGET;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = bGenerateMipMap ? D3D11_RESOURCE_MISC_GENERATE_MIPS : 0;
    
    HRESULT hr = CN3Base::s_pd3dDevice->CreateTexture2D(&desc, nullptr, &m_pTexture);
    if(FAILED(hr)) return false;
    
    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
    srvDesc.Format = desc.Format;
    srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srvDesc.Texture2D.MostDetailedMip = 0;
    srvDesc.Texture2D.MipLevels = bGenerateMipMap ? -1 : 1;
    
    hr = CN3Base::s_pd3dDevice->CreateShaderResourceView(m_pTexture.Get(), &srvDesc, &m_pSRV);
    if(FAILED(hr))
    {
        m_pTexture.Reset();
        return false;
    }
    
    CreateSamplerState();
    
    m_Header.nWidth = width;
    m_Header.nHeight = height;
    m_Header.Format = format;
    m_Header.bMipMap = bGenerateMipMap;
    
    return true;
}

bool CN3Texture::CreateDynamicTexture(uint32_t width, uint32_t height, DXGI_FORMAT format)
{
    if(width <= 0 || height <= 0) return false;
    
    Release();
    
    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = width;
    desc.Height = height;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = format;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DYNAMIC;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    desc.MiscFlags = 0;
    
    HRESULT hr = CN3Base::s_pd3dDevice->CreateTexture2D(&desc, nullptr, &m_pTexture);
    if(FAILED(hr)) return false;
    
    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
    srvDesc.Format = desc.Format;
    srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srvDesc.Texture2D.MostDetailedMip = 0;
    srvDesc.Texture2D.MipLevels = 1;
    
    hr = CN3Base::s_pd3dDevice->CreateShaderResourceView(m_pTexture.Get(), &srvDesc, &m_pSRV);
    if(FAILED(hr))
    {
        m_pTexture.Reset();
        return false;
    }
    
    CreateSamplerState();
    
    m_Header.nWidth = width;
    m_Header.nHeight = height;
    m_Header.Format = format;
    m_Header.bMipMap = FALSE;
    
    return true;
}

bool CN3Texture::CreateFromFile(const std::string& szFileName)
{
    return LoadFromFile(szFileName);
}

bool CN3Texture::LoadFromFile(const std::string& szFileName)
{
    Release();
    
    if(szFileName.empty()) return false;
    
    std::string szExt = szFileName.substr(szFileName.find_last_of('.'));
    for(size_t i = 0; i < szExt.size(); i++) szExt[i] = tolower(szExt[i]);
    
    HANDLE hFile = CreateFileA(szFileName.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if(INVALID_HANDLE_VALUE == hFile) return false;
    
    bool bResult = Load(hFile);
    CloseHandle(hFile);
    
    return bResult;
}

bool CN3Texture::Load(HANDLE hFile)
{
    Release();
    
    DWORD dwRWC = 0;
    
    uint32_t dwD3DFormat = 0;
    ReadFile(hFile, &m_Header.nWidth, 4, &dwRWC, NULL);
    ReadFile(hFile, &m_Header.nHeight, 4, &dwRWC, NULL);
    ReadFile(hFile, &dwD3DFormat, 4, &dwRWC, NULL);
    ReadFile(hFile, &m_Header.bMipMap, 4, &dwRWC, NULL);
    
    m_Header.Format = ConvertD3D9Format(dwD3DFormat);
    
    if(m_Header.nWidth <= 0 || m_Header.nHeight <= 0) return false;
    
    uint32_t pixelSize = 4;
    if(m_Header.Format == DXGI_FORMAT_B5G6R5_UNORM) pixelSize = 2;
    else if(m_Header.Format == DXGI_FORMAT_R8G8B8A8_UNORM) pixelSize = 4;
    else if(m_Header.Format == DXGI_FORMAT_A8_UNORM) pixelSize = 1;
    else if(m_Header.Format == DXGI_FORMAT_BC1_UNORM) pixelSize = 8;
    else if(m_Header.Format == DXGI_FORMAT_BC2_UNORM || m_Header.Format == DXGI_FORMAT_BC3_UNORM) pixelSize = 16;
    
    uint32_t dataSize = m_Header.nWidth * m_Header.nHeight * pixelSize;
    uint8_t* pData = new uint8_t[dataSize];
    ReadFile(hFile, pData, dataSize, &dwRWC, NULL);
    
    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = m_Header.nWidth;
    desc.Height = m_Header.nHeight;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = m_Header.Format;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;
    
    D3D11_SUBRESOURCE_DATA initData = {};
    initData.pSysMem = pData;
    initData.SysMemPitch = m_Header.nWidth * pixelSize;
    initData.SysMemSlicePitch = dataSize;
    
    HRESULT hr = CN3Base::s_pd3dDevice->CreateTexture2D(&desc, &initData, &m_pTexture);
    delete [] pData;
    
    if(FAILED(hr)) return false;
    
    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
    srvDesc.Format = desc.Format;
    srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
    srvDesc.Texture2D.MostDetailedMip = 0;
    srvDesc.Texture2D.MipLevels = 1;
    
    hr = CN3Base::s_pd3dDevice->CreateShaderResourceView(m_pTexture.Get(), &srvDesc, &m_pSRV);
    if(FAILED(hr))
    {
        m_pTexture.Reset();
        return false;
    }
    
    CreateSamplerState();
    
    return true;
}

bool CN3Texture::SkipFileHandle(HANDLE hFile)
{
    CN3BaseFileAccess::Load(hFile);
    
    DWORD dwRWC = 0;
    uint32_t nWidth, nHeight, dwFormat, bMipMap;
    ReadFile(hFile, &nWidth, 4, &dwRWC, NULL);
    ReadFile(hFile, &nHeight, 4, &dwRWC, NULL);
    ReadFile(hFile, &dwFormat, 4, &dwRWC, NULL);
    ReadFile(hFile, &bMipMap, 4, &dwRWC, NULL);
    
    uint32_t pixelSize = 4;
    DXGI_FORMAT format = ConvertD3D9Format(dwFormat);
    if(format == DXGI_FORMAT_B5G6R5_UNORM) pixelSize = 2;
    else if(format == DXGI_FORMAT_A8_UNORM) pixelSize = 1;
    
    uint32_t dataSize = nWidth * nHeight * pixelSize;
    SetFilePointer(hFile, dataSize, nullptr, FILE_CURRENT);
    
    return true;
}

bool CN3Texture::Save(HANDLE hFile)
{
    CN3BaseFileAccess::Save(hFile);
    
    DWORD dwRWC = 0;
    uint32_t dwD3DFormat = 21;
    if(m_Header.Format == DXGI_FORMAT_B5G6R5_UNORM) dwD3DFormat = 23;
    else if(m_Header.Format == DXGI_FORMAT_A8_UNORM) dwD3DFormat = 28;
    else if(m_Header.Format == DXGI_FORMAT_R8G8B8A8_UNORM) dwD3DFormat = 21;
    
    WriteFile(hFile, &m_Header.nWidth, 4, &dwRWC, NULL);
    WriteFile(hFile, &m_Header.nHeight, 4, &dwRWC, NULL);
    WriteFile(hFile, &dwD3DFormat, 4, &dwRWC, NULL);
    WriteFile(hFile, &m_Header.bMipMap, 4, &dwRWC, NULL);
    
    if(!m_pTexture) return true;
    
    uint32_t pixelSize = 4;
    if(m_Header.Format == DXGI_FORMAT_B5G6R5_UNORM) pixelSize = 2;
    else if(m_Header.Format == DXGI_FORMAT_A8_UNORM) pixelSize = 1;
    
    uint32_t dataSize = m_Header.nWidth * m_Header.nHeight * pixelSize;
    uint8_t* pData = new uint8_t[dataSize];
    
    ID3D11Texture2D* pStaging = nullptr;
    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = m_Header.nWidth;
    desc.Height = m_Header.nHeight;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = m_Header.Format;
    desc.SampleDesc.Count = 1;
    desc.Usage = D3D11_USAGE_STAGING;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    
    CN3Base::s_pd3dDevice->CreateTexture2D(&desc, nullptr, &pStaging);
    if(pStaging)
    {
        CN3Base::s_pd3dDeviceContext->CopyResource(pStaging, m_pTexture.Get());
        
        D3D11_MAPPED_SUBRESOURCE mapped;
        if(SUCCEEDED(CN3Base::s_pd3dDeviceContext->Map(pStaging, 0, D3D11_MAP_READ, 0, &mapped)))
        {
            for(uint32_t y = 0; y < m_Header.nHeight; y++)
            {
                memcpy(pData + y * m_Header.nWidth * pixelSize, 
                       (uint8_t*)mapped.pData + y * mapped.RowPitch, 
                       m_Header.nWidth * pixelSize);
            }
            CN3Base::s_pd3dDeviceContext->Unmap(pStaging, 0);
        }
        pStaging->Release();
    }
    
    WriteFile(hFile, pData, dataSize, &dwRWC, NULL);
    delete [] pData;
    
    return true;
}

void CN3Texture::UpdateTextureData(const void* pData, uint32_t pitch)
{
    if(!m_pTexture || !pData) return;
    
    D3D11_MAPPED_SUBRESOURCE mapped;
    if(SUCCEEDED(CN3Base::s_pd3dDeviceContext->Map(m_pTexture.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
    {
        for(uint32_t y = 0; y < m_Header.nHeight; y++)
        {
            memcpy((uint8_t*)mapped.pData + y * mapped.RowPitch, 
                   (uint8_t*)pData + y * pitch, 
                   pitch);
        }
        CN3Base::s_pd3dDeviceContext->Unmap(m_pTexture.Get(), 0);
    }
}

void CN3Texture::UpdateRenderTargetTexture()
{
    if(!m_pTexture) return;
}

void CN3Texture::GenerateMipMap()
{
    if(!m_pSRV) return;
    CN3Base::s_pd3dDeviceContext->GenerateMips(m_pSRV.Get());
}

void CN3Texture::UpdateRenderInfo()
{
}

bool CN3Texture::CreateSamplerState()
{
    D3D11_SAMPLER_DESC sampDesc = {};
    sampDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sampDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    sampDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    sampDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    sampDesc.MipLODBias = 0.0f;
    sampDesc.MaxAnisotropy = 1;
    sampDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
    sampDesc.BorderColor[0] = sampDesc.BorderColor[1] = sampDesc.BorderColor[2] = sampDesc.BorderColor[3] = 0;
    sampDesc.MinLOD = 0;
    sampDesc.MaxLOD = D3D11_FLOAT32_MAX;
    
    HRESULT hr = CN3Base::s_pd3dDevice->CreateSamplerState(&sampDesc, &m_pSamplerState);
    return SUCCEEDED(hr);
}

DXGI_FORMAT CN3Texture::ConvertD3D9Format(uint32_t dwD3D9Format)
{
    switch(dwD3D9Format)
    {
    case 21: return DXGI_FORMAT_R8G8B8A8_UNORM;
    case 22: return DXGI_FORMAT_R8G8B8A8_UNORM;
    case 23: return DXGI_FORMAT_B5G6R5_UNORM;
    case 28: return DXGI_FORMAT_A8_UNORM;
    default: return DXGI_FORMAT_R8G8B8A8_UNORM;
    }
}
