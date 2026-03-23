#pragma once

#include <d3d11.h>
#include <DirectXMath.h>

namespace DirectX
{
    class TextureHelper
    {
    public:
        static HRESULT CreateTextureFromFile(
            ID3D11Device* d3dDevice,
            const wchar_t* szFileName,
            ID3D11Resource** texture,
            ID3D11ShaderResourceView** textureView,
            size_t maxsize = 0);

        static HRESULT CreateTextureFromMemory(
            ID3D11Device* d3dDevice,
            const uint8_t* pSource,
            size_t size,
            ID3D11Resource** texture,
            ID3D11ShaderResourceView** textureView,
            size_t maxsize = 0);
    };
}
