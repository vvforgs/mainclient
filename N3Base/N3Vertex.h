#pragma once

#include <DirectXMath.h>
#include <d3d11.h>

using namespace DirectX;

namespace N3Vertex
{
    struct Position
    {
        XMFLOAT3 Position;
        
        static D3D11_INPUT_ELEMENT_DESC Layout[];
        static const UINT ElementCount = 1;
    };

    struct PositionColor
    {
        XMFLOAT3 Position;
        XMFLOAT4 Color;
        
        static D3D11_INPUT_ELEMENT_DESC Layout[];
        static const UINT ElementCount = 2;
    };

    struct PositionTexture
    {
        XMFLOAT3 Position;
        XMFLOAT2 TexCoord;
        
        static D3D11_INPUT_ELEMENT_DESC Layout[];
        static const UINT ElementCount = 2;
    };

    struct PositionNormalTexture
    {
        XMFLOAT3 Position;
        XMFLOAT3 Normal;
        XMFLOAT2 TexCoord;
        
        static D3D11_INPUT_ELEMENT_DESC Layout[];
        static const UINT ElementCount = 3;
    };

    struct PositionNormalTextureBlend
    {
        XMFLOAT3 Position;
        XMFLOAT3 Normal;
        XMFLOAT2 TexCoord;
        XMFLOAT4 BlendWeights;
        uint32_t BlendIndices;
        
        static D3D11_INPUT_ELEMENT_DESC Layout[];
        static const UINT ElementCount = 5;
    };

    struct PositionNormalTangentTexture
    {
        XMFLOAT3 Position;
        XMFLOAT3 Normal;
        XMFLOAT3 Tangent;
        XMFLOAT2 TexCoord;
        
        static D3D11_INPUT_ELEMENT_DESC Layout[];
        static const UINT ElementCount = 4;
    };

    struct Particle
    {
        XMFLOAT3 Position;
        XMFLOAT2 Size;
        XMFLOAT4 Color;
        
        static D3D11_INPUT_ELEMENT_DESC Layout[];
        static const UINT ElementCount = 3;
    };
};
