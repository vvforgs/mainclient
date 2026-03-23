#pragma once

#include "N3BaseFileAccess.h"
#include <d3d11.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

class CN3Texture : public CN3BaseFileAccess
{
protected:
    struct TextureHeader
    {
        uint32_t nWidth;
        uint32_t nHeight;
        DXGI_FORMAT Format;
        BOOL bMipMap;

        TextureHeader() 
        { 
            memset(this, 0, sizeof(TextureHeader)); 
        }
    };

    TextureHeader m_Header;
    std::string m_szFileName;
    
    ComPtr<ID3D11Texture2D> m_pTexture;
    ComPtr<ID3D11ShaderResourceView> m_pSRV;
    ComPtr<ID3D11SamplerState> m_pSamplerState;

public:
    bool Create(uint32_t width, uint32_t height, DXGI_FORMAT format = DXGI_FORMAT_R8G8B8A8_UNORM, bool bGenerateMipMap = false);
    bool CreateFromFile(const std::string& szFileName);
    bool CreateDynamicTexture(uint32_t width, uint32_t height, DXGI_FORMAT format = DXGI_FORMAT_R8G8B8A8_UNORM);
    bool LoadFromFile(const std::string& szFileName);
    bool Load(HANDLE hFile);
    
    void UpdateTextureData(const void* pData, uint32_t pitch);
    bool Save(HANDLE hFile);
    bool SkipFileHandle(HANDLE hFile);
    
    uint32_t Width() const { return m_Header.nWidth; }
    uint32_t Height() const { return m_Header.nHeight; }
    DXGI_FORMAT Format() const { return m_Header.Format; }
    bool HasMipMap() const { return m_Header.bMipMap; }
    
    ID3D11ShaderResourceView* GetSRV() const { return m_pSRV.Get(); }
    ID3D11ShaderResourceView* GetShaderResourceView() const { return m_pSRV.Get(); }
    ID3D11SamplerState* GetSamplerState() const { return m_pSamplerState.Get(); }
    ID3D11Texture2D* GetTexture() const { return m_pTexture.Get(); }
    ID3D11Texture2D* Get() const { return m_pTexture.Get(); }
    const std::string& FileName() const { return m_szFileName; }
    
    void UpdateRenderTargetTexture();
    void GenerateMipMap();
    void UpdateRenderInfo();
    
    void Release() override;
    
    CN3Texture();
    virtual ~CN3Texture();

protected:
    bool CreateSamplerState();
    DXGI_FORMAT ConvertD3D9Format(uint32_t dwD3D9Format);
};
