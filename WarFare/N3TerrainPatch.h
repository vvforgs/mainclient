#pragma once

#include "N3Base.h"
#include "N3Texture.h"
#include "N3TerrainDef.h"
#include <d3d11.h>
#include <DirectXMath.h>

using namespace DirectX;

class CN3Terrain;

struct TERRAIN_VERTEX
{
    XMFLOAT3 Position;
    XMFLOAT3 Normal;
    XMFLOAT2 TexCoord;
    XMFLOAT2 LightMapCoord;
};

struct InstanceData
{
    XMFLOAT4X4 World;
    XMFLOAT4 Color;
    XMFLOAT2 TextureScale;
    XMFLOAT2 TextureOffset;
    int NumVertex;
};

class CN3TerrainPatch
{
public:
    BOOL                m_bIsRender;
    CN3Terrain*         m_pRefTerrain;
    CN3Texture*         m_pRefColorTex;
    
    int                 m_CellSize;
    int                 m_NumCell;
    int                 m_iLevel;
    
    uint32_t*           m_pTileTexIndx[2];
    bool*               m_pIsTileFull;
    
    CN3Texture**        m_pRefLightMapTex;
    int                 m_NumLightMapTex;
    
    POINT               m_ti_LBPoint;
    BOOL                m_IsBlunt[4];
    
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_VertexBuffer;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_IndexBuffer;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_InstanceBuffer;
    Microsoft::WRL::ComPtr<ID3D11Buffer> m_LightMapVB;
    
    std::vector<InstanceData> m_Instances;
    
    static int          m_VBSize[4];
    static int          m_IBSize[4];

public:
    void    Init();
    void    Init(CN3Terrain* pTerrain);
    void    Release();
    
    bool    CreateBuffers();
    void    UpdateVertexBuffer();
    void    UpdateIndexBuffer();
    void    UpdateInstanceBuffer();
    
    void    AddInstance(const XMFLOAT4X4& world, const XMFLOAT4& color,
                        const XMFLOAT2& texScale, const XMFLOAT2& texOffset);
    
    void    Render();
    void    RenderInstanced();
    void    Tick();
    void    TickInternal(struct VertexPositionNormalTexture* pVertices, int maxVertices);
    
    void    SetLevel(int level);
    int     GetLevel() const { return m_iLevel; }
    float   UVConvert(float uv);
    
    CN3TerrainPatch();
    virtual ~CN3TerrainPatch();
};
