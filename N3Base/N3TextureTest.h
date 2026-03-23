#pragma once

#include "N3Base.h"
#include "N3Texture.h"
#include "N3Material.h"
#include "N3ShaderSystem.h"

class CN3TextureTest : public CN3Base
{
protected:
    struct Vertex
    {
        XMFLOAT3 Position;
        XMFLOAT3 Normal;
        XMFLOAT2 TexCoord;
    };

    ComPtr<ID3D11Buffer> m_pVertexBuffer;
    ComPtr<ID3D11Buffer> m_pIndexBuffer;
    
    std::unique_ptr<CN3Texture> m_pTexture;
    std::unique_ptr<CN3Material> m_pMaterial;
    
    bool CreateGeometry();
    bool LoadTexture(const std::string& fileName);
    bool CreateMaterial();

public:
    bool Init();
    virtual void Release();
    
    void Render();
    
    CN3TextureTest();
    virtual ~CN3TextureTest();
};
