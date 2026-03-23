#include "StdAfxBase.h"
#include "..\WarFare\N3Terrain.h"
#include "..\WarFare\N3TerrainPatch.h"
#include "N3Texture.h"

CN3TerrainPatch::CN3TerrainPatch()
{
    m_bIsRender = FALSE;
    m_iLevel = 0;
    m_CellSize = 0;
    m_NumCell = 0;
    m_ti_LBPoint.x = m_ti_LBPoint.y = -1;
    m_pRefTerrain = NULL;
    for(int i=0;i<4;i++) m_IsBlunt[i] = true;

    m_pRefColorTex = NULL;
    
    m_VBSize[2] = 10;
    m_VBSize[1] = 56;
    m_VBSize[0] = 256;
    
    m_IBSize[2] = 24;
    m_IBSize[1] = 168;
    m_IBSize[0] = 768;

    m_pTileTexIndx[0] = NULL;
    m_pTileTexIndx[1] = NULL;
    m_pIsTileFull = NULL;

    m_pRefLightMapTex = NULL;
    m_NumLightMapTex = 0;
}

CN3TerrainPatch::~CN3TerrainPatch()
{
    Release();
}

void CN3TerrainPatch::Release()
{
    m_VertexBuffer.Reset();
    m_IndexBuffer.Reset();
    m_InstanceBuffer.Reset();
    m_LightMapVB.Reset();
    
    m_Instances.clear();

    for(int i=0;i<2;i++)
    {
        delete[] m_pTileTexIndx[i];
        m_pTileTexIndx[i] = NULL;
    }
    delete[] m_pIsTileFull;
    m_pIsTileFull = NULL;

    if(m_pRefLightMapTex)
    {
        delete[] m_pRefLightMapTex;    
        m_pRefLightMapTex = NULL;
    }
}

void CN3TerrainPatch::Init()
{
    Release();

    for(int i=0;i<4;i++) m_IsBlunt[i] = true;
    m_bIsRender = FALSE;
    m_iLevel = 0;
    m_CellSize = 0;
    m_NumCell = 0;

    m_NumLightMapTex = 0;
    m_pRefLightMapTex = NULL;

    m_ti_LBPoint.x = m_ti_LBPoint.y = -1;
    m_pRefTerrain = NULL;

    m_pRefColorTex = NULL;

    m_pTileTexIndx[0] = NULL;
    m_pTileTexIndx[1] = NULL;
    m_pIsTileFull = NULL;
    
    m_Instances.clear();
}

void CN3TerrainPatch::Init(CN3Terrain* pTerrain)
{
    Release();

    for(int i=0;i<4;i++) m_IsBlunt[i] = true;
    m_bIsRender = FALSE;
    m_iLevel = 0;
    m_CellSize = 0;
    m_NumCell = 0;

    m_NumLightMapTex = 0;
    m_pRefLightMapTex = NULL;

    m_ti_LBPoint.x = m_ti_LBPoint.y = -1;
    m_pRefTerrain = pTerrain;

    m_pRefColorTex = NULL;

    for(int i=0;i<2;i++) 
    {
        m_pTileTexIndx[i] = new uint32_t [PATCH_TILE_SIZE*PATCH_TILE_SIZE];
        memset(m_pTileTexIndx[i], 0xff, sizeof(uint32_t)*PATCH_TILE_SIZE*PATCH_TILE_SIZE);
    }
    m_pIsTileFull = new bool [PATCH_TILE_SIZE*PATCH_TILE_SIZE];

    m_Instances.clear();
}

void CN3TerrainPatch::SetLevel(int level)
{
    if(level==m_iLevel) return;

    m_iLevel = level;

    m_CellSize = 1 << level;
    m_NumCell = PATCH_TILE_SIZE / m_CellSize;
    m_Instances.clear();

    m_VertexBuffer.Reset();
    m_IndexBuffer.Reset();
    m_LightMapVB.Reset();
    m_NumLightMapTex = 0;
    delete [] m_pRefLightMapTex; m_pRefLightMapTex = NULL;

    if(!CreateBuffers()) return;
}

bool CN3TerrainPatch::CreateBuffers()
{
    if(!CN3Base::s_pd3dDevice) return false;

    D3D11_BUFFER_DESC bd = {};
    bd.Usage = D3D11_USAGE_DYNAMIC;
    bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    HRESULT hr = S_OK;

    if(m_iLevel==1)
    {
        bd.ByteWidth = m_VBSize[m_iLevel-1] * sizeof(VertexPositionNormalTexture);
        bd.ByteWidth = ((bd.ByteWidth + 15) / 16) * 16;
        hr = CN3Base::s_pd3dDevice->CreateBuffer(&bd, NULL, &m_VertexBuffer);
        if(FAILED(hr)) return false;

        bd.ByteWidth = m_VBSize[m_iLevel-1] * sizeof(VertexPositionNormalTexture);
        bd.ByteWidth = ((bd.ByteWidth + 15) / 16) * 16;
        hr = CN3Base::s_pd3dDevice->CreateBuffer(&bd, NULL, &m_LightMapVB);
        if(FAILED(hr)) return false;

        m_NumLightMapTex = 0;
        m_pRefLightMapTex = new CN3Texture* [PATCH_TILE_SIZE*PATCH_TILE_SIZE];
    }
    else
    {
        bd.ByteWidth = m_VBSize[m_iLevel-1] * sizeof(VertexPositionNormalTexture);
        bd.ByteWidth = ((bd.ByteWidth + 15) / 16) * 16;
        hr = CN3Base::s_pd3dDevice->CreateBuffer(&bd, NULL, &m_VertexBuffer);
        if(FAILED(hr)) return false;
    }

    bd.ByteWidth = m_IBSize[m_iLevel-1] * sizeof(uint32_t);
    bd.ByteWidth = ((bd.ByteWidth + 15) / 16) * 16;
    bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
    bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    hr = CN3Base::s_pd3dDevice->CreateBuffer(&bd, NULL, &m_IndexBuffer);
    if(FAILED(hr)) return false;

    return true;
}

void CN3TerrainPatch::UpdateVertexBuffer()
{
    if(!m_VertexBuffer) return;

    D3D11_MAPPED_SUBRESOURCE mapped;
    HRESULT hr = CN3Base::s_pd3dDeviceContext->Map(m_VertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    if(FAILED(hr)) return;

    VertexPositionNormalTexture* pVertices = (VertexPositionNormalTexture*)mapped.pData;
    TickInternal(pVertices, mapped.RowPitch / sizeof(VertexPositionNormalTexture));

    CN3Base::s_pd3dDeviceContext->Unmap(m_VertexBuffer.Get(), 0);
}

void CN3TerrainPatch::UpdateIndexBuffer()
{
    if(!m_IndexBuffer) return;

    D3D11_MAPPED_SUBRESOURCE mapped;
    HRESULT hr = CN3Base::s_pd3dDeviceContext->Map(m_IndexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    if(FAILED(hr)) return;

    uint32_t* pIndices = (uint32_t*)mapped.pData;
    int indexOffset = 0;

    for(const auto& fanInfo : m_Instances)
    {
        for(int i = 1; i < fanInfo.NumVertex - 1; i++)
        {
            pIndices[indexOffset++] = 0;
            pIndices[indexOffset++] = i;
            pIndices[indexOffset++] = i + 1;
        }
    }

    CN3Base::s_pd3dDeviceContext->Unmap(m_IndexBuffer.Get(), 0);
}

void CN3TerrainPatch::TickInternal(VertexPositionNormalTexture* pVertices, int maxVertices)
{
    if(m_ti_LBPoint.x < 0 || m_ti_LBPoint.y < 0 ||
        m_ti_LBPoint.x >= (m_pRefTerrain->m_ti_MapSize-1) || m_ti_LBPoint.y >= (m_pRefTerrain->m_ti_MapSize-1)
    )
    {
        m_bIsRender = FALSE;        
    }
    if(m_bIsRender==FALSE) return;

    int HalfCell = m_CellSize >> 1;
    
    int VertexIdx = 0;
    int FaceCount = 0;
    int VertexCount = 0;
    
    int ix, iz;
    int tx, tz;
    int cx, cz;
        
    FANINFO FaceInfo;
    
    if(m_iLevel==1)
    {
        m_Instances.clear();
        m_NumLightMapTex = 0;
        VertexPositionNormalTexture* pLightMapVertices = nullptr;

        int dir1, dir2;
        int TileCount = 0;
        float u1[4], u2[4], v1[4], v2[4];

        for(ix=0; ix<PATCH_TILE_SIZE;ix++)
        {
            for(iz=0; iz<PATCH_TILE_SIZE;iz++)
            {
                tx = ix + m_ti_LBPoint.x;
                tz = iz + m_ti_LBPoint.y;

                MAPDATA* pMapData = m_pRefTerrain->GetMapData(tx,tz);
                if (!pMapData) continue;

                dir1 = pMapData->Tex1Dir;
                dir2 = pMapData->Tex2Dir;

                m_pTileTexIndx[0][TileCount] = pMapData->Tex1Idx;
                m_pTileTexIndx[1][TileCount] = pMapData->Tex2Idx;
                m_pIsTileFull[TileCount] = pMapData->bIsTileFull;

                if( m_pTileTexIndx[0][TileCount]>m_pRefTerrain->m_NumTileTex || m_pIsTileFull[TileCount]==false)
                {
                    u1[0] = u1[1] = UVConvert((float)(tx%UNITUV) / (float)UNITUV);
                    u1[2] = u1[3] = UVConvert(u1[0] + (1.0f/(float)UNITUV));

                    v1[0] = v1[3] = UVConvert((float)(UNITUV - (tz%UNITUV)) / (float)UNITUV);
                    v1[1] = v1[2] = UVConvert(v1[0] - (1.0f/(float)UNITUV));

                    u2[0] =    u2[1] = 0.0f;
                    u2[2] = u2[3] = 1.0f;

                    v2[0] = v2[3] = 0.0f;
                    v2[1] = v2[2] = 1.0f;
                }
                else
                {
                    u1[0] = m_pRefTerrain->m_fTileDirU[dir1][2];
                    u1[1] = m_pRefTerrain->m_fTileDirU[dir1][0];
                    u1[2] = m_pRefTerrain->m_fTileDirU[dir1][1];
                    u1[3] = m_pRefTerrain->m_fTileDirU[dir1][3];

                    v1[0] = m_pRefTerrain->m_fTileDirV[dir1][2];
                    v1[1] = m_pRefTerrain->m_fTileDirV[dir1][0];
                    v1[2] = m_pRefTerrain->m_fTileDirV[dir1][1];
                    v1[3] = m_pRefTerrain->m_fTileDirV[dir1][3];

                    u2[0] = m_pRefTerrain->m_fTileDirU[dir2][2];
                    u2[1] = m_pRefTerrain->m_fTileDirU[dir2][0];
                    u2[2] = m_pRefTerrain->m_fTileDirU[dir2][1];
                    u2[3] = m_pRefTerrain->m_fTileDirU[dir2][3];

                    v2[0] = m_pRefTerrain->m_fTileDirV[dir2][2];
                    v2[1] = m_pRefTerrain->m_fTileDirV[dir2][0];
                    v2[2] = m_pRefTerrain->m_fTileDirV[dir2][1];
                    v2[3] = m_pRefTerrain->m_fTileDirV[dir2][3];
                }

                if((ix+iz)%2==0)
                {
                    pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                            m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                            (float)(tz * TILE_SIZE));
                    pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                    pVertices[VertexIdx].TexCoord = XMFLOAT2(u1[0], v1[0]);
                    VertexIdx++;
                    
                    pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                            m_pRefTerrain->GetMapDataHeight(tx,tz+1),
                                                            (float)((tz+1) * TILE_SIZE));
                    pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                    pVertices[VertexIdx].TexCoord = XMFLOAT2(u1[1], v1[1]);
                    VertexIdx++;
                    
                    pVertices[VertexIdx].Position = XMFLOAT3((float)((tx+1) * TILE_SIZE),
                                                            m_pRefTerrain->GetMapDataHeight(tx+1,tz+1),
                                                            (float)((tz+1) * TILE_SIZE));
                    pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                    pVertices[VertexIdx].TexCoord = XMFLOAT2(u1[2], v1[2]);
                    VertexIdx++;
                    
                    pVertices[VertexIdx].Position = XMFLOAT3((float)((tx+1) * TILE_SIZE),
                                                            m_pRefTerrain->GetMapDataHeight(tx+1,tz),
                                                            (float)(tz * TILE_SIZE));
                    pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                    pVertices[VertexIdx].TexCoord = XMFLOAT2(u1[3], v1[3]);
                    VertexIdx++;
                    
                    TileCount++;

                    if(m_pRefTerrain->GetLightMap(tx, tz))
                    {
                        m_pRefLightMapTex[m_NumLightMapTex] = m_pRefTerrain->GetLightMap(tx, tz);

                        int VBIndx = m_NumLightMapTex * 4;
                        float suv = 1.0f/(float)LIGHTMAP_TEX_SIZE;
                        float euv = (float)(LIGHTMAP_TEX_SIZE - 1.0f)/(float)LIGHTMAP_TEX_SIZE;

                        if(pLightMapVertices == nullptr && m_LightMapVB)
                        {
                            D3D11_MAPPED_SUBRESOURCE lmMapped;
                            if(SUCCEEDED(CN3Base::s_pd3dDeviceContext->Map(m_LightMapVB.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &lmMapped)))
                            {
                                pLightMapVertices = (VertexPositionNormalTexture*)lmMapped.pData;
                            }
                        }

                        if(pLightMapVertices)
                        {
                            pLightMapVertices[VBIndx].Position = XMFLOAT3((float)(tx * TILE_SIZE), m_pRefTerrain->GetMapDataHeight(tx,tz), (float)(tz * TILE_SIZE));
                            pLightMapVertices[VBIndx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                            pLightMapVertices[VBIndx].TexCoord = XMFLOAT2(suv, euv);
                            
                            pLightMapVertices[VBIndx+1].Position = XMFLOAT3((float)(tx * TILE_SIZE), m_pRefTerrain->GetMapDataHeight(tx,tz+1), (float)((tz+1) * TILE_SIZE));
                            pLightMapVertices[VBIndx+1].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                            pLightMapVertices[VBIndx+1].TexCoord = XMFLOAT2(suv, suv);
                            
                            pLightMapVertices[VBIndx+2].Position = XMFLOAT3((float)((tx+1) * TILE_SIZE), m_pRefTerrain->GetMapDataHeight(tx+1,tz+1), (float)((tz+1) * TILE_SIZE));
                            pLightMapVertices[VBIndx+2].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                            pLightMapVertices[VBIndx+2].TexCoord = XMFLOAT2(euv, suv);
                            
                            pLightMapVertices[VBIndx+3].Position = XMFLOAT3((float)((tx+1) * TILE_SIZE), m_pRefTerrain->GetMapDataHeight(tx+1,tz), (float)(tz * TILE_SIZE));
                            pLightMapVertices[VBIndx+3].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                            pLightMapVertices[VBIndx+3].TexCoord = XMFLOAT2(euv, euv);
                        }
                        
                        m_NumLightMapTex++;            
                    }
                }
                else
                {
                    pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                            m_pRefTerrain->GetMapDataHeight(tx,tz+1),
                                                            (float)((tz+1) * TILE_SIZE));
                    pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                    pVertices[VertexIdx].TexCoord = XMFLOAT2(u1[1], v1[1]);
                    VertexIdx++;
                    
                    pVertices[VertexIdx].Position = XMFLOAT3((float)((tx+1) * TILE_SIZE),
                                                            m_pRefTerrain->GetMapDataHeight(tx+1,tz+1),
                                                            (float)((tz+1) * TILE_SIZE));
                    pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                    pVertices[VertexIdx].TexCoord = XMFLOAT2(u1[2], v1[2]);
                    VertexIdx++;
                    
                    pVertices[VertexIdx].Position = XMFLOAT3((float)((tx+1) * TILE_SIZE),
                                                            m_pRefTerrain->GetMapDataHeight(tx+1,tz),
                                                            (float)(tz * TILE_SIZE));
                    pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                    pVertices[VertexIdx].TexCoord = XMFLOAT2(u1[3], v1[3]);
                    VertexIdx++;
                    
                    pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                            m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                            (float)(tz * TILE_SIZE));
                    pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                    pVertices[VertexIdx].TexCoord = XMFLOAT2(u1[0], v1[0]);
                    VertexIdx++;
                    
                    TileCount++;

                    if(m_pRefTerrain->GetLightMap(tx, tz))
                    {
                        m_pRefLightMapTex[m_NumLightMapTex] = m_pRefTerrain->GetLightMap(tx, tz);

                        int VBIndx = m_NumLightMapTex * 4;
                        float suv = 1.0f/(float)LIGHTMAP_TEX_SIZE;
                        float euv = (float)(LIGHTMAP_TEX_SIZE - 1.0f)/(float)LIGHTMAP_TEX_SIZE;

                        if(pLightMapVertices == nullptr && m_LightMapVB)
                        {
                            D3D11_MAPPED_SUBRESOURCE lmMapped;
                            if(SUCCEEDED(CN3Base::s_pd3dDeviceContext->Map(m_LightMapVB.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &lmMapped)))
                            {
                                pLightMapVertices = (VertexPositionNormalTexture*)lmMapped.pData;
                            }
                        }

                        if(pLightMapVertices)
                        {
                            pLightMapVertices[VBIndx].Position = XMFLOAT3((float)(tx * TILE_SIZE), m_pRefTerrain->GetMapDataHeight(tx,tz+1), (float)((tz+1) * TILE_SIZE));
                            pLightMapVertices[VBIndx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                            pLightMapVertices[VBIndx].TexCoord = XMFLOAT2(suv, suv);
                            
                            pLightMapVertices[VBIndx+1].Position = XMFLOAT3((float)((tx+1) * TILE_SIZE), m_pRefTerrain->GetMapDataHeight(tx+1,tz+1), (float)((tz+1) * TILE_SIZE));
                            pLightMapVertices[VBIndx+1].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                            pLightMapVertices[VBIndx+1].TexCoord = XMFLOAT2(euv, suv);
                            
                            pLightMapVertices[VBIndx+2].Position = XMFLOAT3((float)((tx+1) * TILE_SIZE), m_pRefTerrain->GetMapDataHeight(tx+1,tz), (float)(tz * TILE_SIZE));
                            pLightMapVertices[VBIndx+2].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                            pLightMapVertices[VBIndx+2].TexCoord = XMFLOAT2(euv, euv);
                            
                            pLightMapVertices[VBIndx+3].Position = XMFLOAT3((float)(tx * TILE_SIZE), m_pRefTerrain->GetMapDataHeight(tx,tz), (float)(tz * TILE_SIZE));
                            pLightMapVertices[VBIndx+3].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                            pLightMapVertices[VBIndx+3].TexCoord = XMFLOAT2(suv, euv);
                        }
                        
                        m_NumLightMapTex++;            
                    }
                }
            }
        }

        if(pLightMapVertices && m_LightMapVB)
        {
            CN3Base::s_pd3dDeviceContext->Unmap(m_LightMapVB.Get(), 0);
        }

        return;
    }

    float tu,tv;
    if(m_iLevel==2)
    {
        m_Instances.clear();
        
        float HalfUV = (float)HalfCell/(float)UNITUV;

        for(ix=0; ix<m_NumCell; ix++)
        {
            for(iz=0; iz<m_NumCell; iz++)
            {
                VertexCount = VertexIdx;
                FaceCount = 0;

                cx = ix*m_CellSize + HalfCell + m_ti_LBPoint.x;
                cz = iz*m_CellSize + HalfCell + m_ti_LBPoint.y;

                tx = cx;
                tz = cz;

                tu = (float)(tx%UNITUV) / (float)UNITUV;
                tv = (float)(UNITUV - (tz%UNITUV)) / (float)UNITUV;
                
                pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                        m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                        (float)(tz * TILE_SIZE));
                pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu), UVConvert(tv));
                VertexIdx++;
                
                tx = cx - HalfCell;
                tz = cz - HalfCell;
                pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                        m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                        (float)(tz * TILE_SIZE));
                pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu - HalfUV), UVConvert(tv + HalfUV));
                VertexIdx++;
                
                if( (ix==0) && (m_IsBlunt[0]==false) )
                {
                    for(int i=0;i<3;i++)
                    {
                        tz++;
                        pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                                m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                                (float)(tz * TILE_SIZE));
                        pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                        pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu - HalfUV), UVConvert((float)(UNITUV - (tz%UNITUV)) / (float)UNITUV));
                        VertexIdx++;
                        FaceCount++;
                    }
                }

                tz = cz + HalfCell;
                pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                        m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                        (float)(tz * TILE_SIZE));
                pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu - HalfUV), UVConvert(tv - HalfUV));
                VertexIdx++;
                FaceCount++;
                
                if( ((iz+1)==m_NumCell) && (m_IsBlunt[1]==false) )
                {
                    for(int i=0;i<3;i++)
                    {
                        tx++;
                        pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                                m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                                (float)(tz * TILE_SIZE));
                        pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                        pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert((float)(tx%UNITUV) / (float)UNITUV), UVConvert(tv - HalfUV));
                        VertexIdx++;
                        FaceCount++;
                    }
                }

                tx = cx + HalfCell;
                pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                        m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                        (float)(tz * TILE_SIZE));
                pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu + HalfUV), UVConvert(tv - HalfUV));
                VertexIdx++;
                FaceCount++;

                if( ((ix+1)==m_NumCell) && (m_IsBlunt[2]==false) )
                {
                    for(int i=0;i<3;i++)
                    {
                        tz--;
                        pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                                m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                                (float)(tz * TILE_SIZE));
                        pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                        pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu + HalfUV), UVConvert((float)(UNITUV - (tz%UNITUV)) / (float)UNITUV));
                        VertexIdx++;
                        FaceCount++;
                    }
                }

                tz = cz - HalfCell;
                pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                        m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                        (float)(tz * TILE_SIZE));
                pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu + HalfUV), UVConvert(tv + HalfUV));
                VertexIdx++;
                FaceCount++;

                if( (iz==0) && (m_IsBlunt[3]==false) )
                {
                    for(int i=0;i<3;i++)
                    {
                        tx--;                            
                        pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                                m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                                (float)(tz * TILE_SIZE));
                        pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                        pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert((float)(tx%UNITUV) / (float)UNITUV), UVConvert(tv + HalfUV));
                        VertexIdx++;
                        FaceCount++;
                    }
                }

                tx = cx - HalfCell;
                pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                        m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                        (float)(tz * TILE_SIZE));
                pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu - HalfUV), UVConvert(tv + HalfUV));
                VertexIdx++;
                FaceCount++;
                FaceInfo.NumFace = FaceCount;
                FaceInfo.NumVertex = VertexIdx - VertexCount;
                InstanceData inst;
                inst.World = XMFLOAT4X4(1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1);
                inst.Color = XMFLOAT4(1,1,1,1);
                inst.TextureScale = XMFLOAT2(1,1);
                inst.TextureOffset = XMFLOAT2(0,0);
                m_Instances.push_back(inst);
            }
        }
    
        return;
    }

    if(m_iLevel>2)
    {
        m_Instances.clear();
        
        float HalfUV = (float)HalfCell/(float)UNITUV;

        for(ix=0; ix<m_NumCell; ix++)
        {
            for(iz=0; iz<m_NumCell; iz++)
            {
                VertexCount = VertexIdx;
                FaceCount = 0;

                cx = ix*m_CellSize + HalfCell + m_ti_LBPoint.x;
                cz = iz*m_CellSize + HalfCell + m_ti_LBPoint.y;

                tx = cx;
                tz = cz;

                tu = (float)(tx%UNITUV) / (float)UNITUV;
                tv = (float)(UNITUV - (tz%UNITUV)) / (float)UNITUV;

                pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                        m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                        (float)(tz * TILE_SIZE));
                pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu), UVConvert(tv));
                VertexIdx++;
                
                tx = cx - HalfCell;
                tz = cz - HalfCell;

                pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                        m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                        (float)(tz * TILE_SIZE));
                pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu - HalfUV), UVConvert(tv + HalfUV));
                VertexIdx++;
                
                if( (ix==0) && (m_IsBlunt[0]==false) )
                {
                    tz += HalfCell;
                    pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                            m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                            (float)(tz * TILE_SIZE));
                    pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                    pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu - HalfUV), UVConvert(tv));
                    VertexIdx++;
                    FaceCount++;
                }

                tz = cz + HalfCell;
                pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                        m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                        (float)(tz * TILE_SIZE));
                pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu - HalfUV), UVConvert(tv - HalfUV));
                VertexIdx++;
                FaceCount++;
                
                if( ((iz+1)==m_NumCell) && (m_IsBlunt[1]==false) )
                {
                    tx += HalfCell;
                    pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                            m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                            (float)(tz * TILE_SIZE));
                    pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                    pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu), UVConvert(tv - HalfUV));
                    VertexIdx++;
                    FaceCount++;
                }

                tx = cx + HalfCell;        
                pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                        m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                        (float)(tz * TILE_SIZE));
                pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu + HalfUV), UVConvert(tv - HalfUV));
                VertexIdx++;
                FaceCount++;

                if( ((ix+1)==m_NumCell) && (m_IsBlunt[2]==false) )
                {
                    tz -= HalfCell;
                    MAPDATA* pMD = m_pRefTerrain->GetMapData(tx,tz);
                    float fHeight = pMD ? pMD->fHeight : 0.0f;
                    pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                            fHeight,
                                                            (float)(tz * TILE_SIZE));
                    pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                    pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu + HalfUV), UVConvert(tv));
                    VertexIdx++;
                    FaceCount++;
                }

                tz = cz - HalfCell;
                MAPDATA* pMD2 = m_pRefTerrain->GetMapData(tx,tz);
                float fHeight2 = pMD2 ? pMD2->fHeight : 0.0f;
                pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                        fHeight2,
                                                        (float)(tz * TILE_SIZE));
                pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu + HalfUV), UVConvert(tv + HalfUV));
                VertexIdx++;
                FaceCount++;

                if( (iz==0) && (m_IsBlunt[3]==false) )
                {
                    tx-=HalfCell;
                    pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                            m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                            (float)(tz * TILE_SIZE));
                    pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                    pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu), UVConvert(tv + HalfUV));
                    VertexIdx++;
                    FaceCount++;
                }

                tx = cx - HalfCell;
                pVertices[VertexIdx].Position = XMFLOAT3((float)(tx * TILE_SIZE),
                                                        m_pRefTerrain->GetMapDataHeight(tx,tz),
                                                        (float)(tz * TILE_SIZE));
                pVertices[VertexIdx].Normal = XMFLOAT3(0.0f, 1.0f, 0.0f);
                pVertices[VertexIdx].TexCoord = XMFLOAT2(UVConvert(tu - HalfUV), UVConvert(tv + HalfUV));
                VertexIdx++;
                FaceCount++;
                FaceInfo.NumFace = FaceCount;
                FaceInfo.NumVertex = VertexIdx - VertexCount;
                InstanceData inst;
                inst.World = XMFLOAT4X4(1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1);
                inst.Color = XMFLOAT4(1,1,1,1);
                inst.TextureScale = XMFLOAT2(1,1);
                inst.TextureOffset = XMFLOAT2(0,0);
                m_Instances.push_back(inst);
            }
        }
    }
}

void CN3TerrainPatch::Tick()
{
    if(!m_VertexBuffer)
    {
        if(!CreateBuffers()) return;
    }

    UpdateVertexBuffer();
}

void CN3TerrainPatch::Render()
{
    if(m_bIsRender==FALSE) return;
    if(!m_VertexBuffer) return;

    auto pContext = CN3Base::s_pd3dDeviceContext.Get();
    if(!pContext) return;

    UINT stride = sizeof(VertexPositionNormalTexture);
    UINT offset = 0;
    ID3D11Buffer* pVB = m_VertexBuffer.Get();
    pContext->IASetVertexBuffers(0, 1, &pVB, &stride, &offset);
    pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    if(m_iLevel>1)
    {
        if(m_pRefColorTex && m_pRefColorTex->GetSRV())
        {
            ID3D11ShaderResourceView* pSRV = m_pRefColorTex->GetSRV();
            pContext->PSSetShaderResources(0, 1, &pSRV);
        }

        int TotalTile = PATCH_TILE_SIZE*PATCH_TILE_SIZE;
        for(int i=0; i<TotalTile; i++)
        {
            if( m_pTileTexIndx[0][i] >= m_pRefTerrain->m_NumTileTex || (m_pIsTileFull[i]==false) )
            {
                if(m_pRefColorTex && m_pRefColorTex->GetSRV())
                {
                    ID3D11ShaderResourceView* pSRV = m_pRefColorTex->GetSRV();
                    pContext->PSSetShaderResources(0, 1, &pSRV);
                }
            }
            else if(m_pTileTexIndx[0][i] < m_pRefTerrain->m_NumTileTex)
            {
                if(m_pTileTexIndx[1][i] < m_pRefTerrain->m_NumTileTex)
                {
                    if(m_pRefTerrain->m_pTileTex[m_pTileTexIndx[0][i]].GetSRV())
                    {
                        ID3D11ShaderResourceView* pSRV = m_pRefTerrain->m_pTileTex[m_pTileTexIndx[0][i]].GetSRV();
                        pContext->PSSetShaderResources(0, 1, &pSRV);
                    }
                }
                else
                {
                    if(m_pRefTerrain->m_pTileTex[m_pTileTexIndx[0][i]].GetSRV())
                    {
                        ID3D11ShaderResourceView* pSRV = m_pRefTerrain->m_pTileTex[m_pTileTexIndx[0][i]].GetSRV();
                        pContext->PSSetShaderResources(0, 1, &pSRV);
                    }
                }
            }

            pContext->Draw(4, i*4);
        }
        
#if _DEBUG
        CN3Base::s_RenderInfo.nTerrain_Polygon += TotalTile * 2;
#endif
        return;
    }    
    
    if(m_iLevel==1)
    {
        int TotalTile = PATCH_TILE_SIZE*PATCH_TILE_SIZE;
        for(int i=0; i<TotalTile; i++)
        {
            if( m_pTileTexIndx[0][i] >= m_pRefTerrain->m_NumTileTex || (m_pIsTileFull[i]==false) )
            {
                if(m_pRefColorTex && m_pRefColorTex->GetSRV())
                {
                    pContext->PSSetShaderResources(0, 1, &m_pRefColorTex->GetSRV());
                }
                if(m_pRefTerrain->m_pBaseTex.GetSRV())
                {
                    pContext->PSSetShaderResources(1, 1, &m_pRefTerrain->m_pBaseTex.GetSRV());
                }
            }
            else if(m_pTileTexIndx[0][i] < m_pRefTerrain->m_NumTileTex)
            {
                if(m_pTileTexIndx[1][i] < m_pRefTerrain->m_NumTileTex)
                {
                    if(m_pRefTerrain->m_pTileTex[m_pTileTexIndx[0][i]].GetSRV())
                    {
                        pContext->PSSetShaderResources(0, 1, &m_pRefTerrain->m_pTileTex[m_pTileTexIndx[0][i]].GetSRV());
                    }
                    if(m_pRefTerrain->m_pTileTex[m_pTileTexIndx[1][i]].GetSRV())
                    {
                        pContext->PSSetShaderResources(1, 1, &m_pRefTerrain->m_pTileTex[m_pTileTexIndx[1][i]].GetSRV());
                    }
                }
                else
                {
                    if(m_pRefTerrain->m_pTileTex[m_pTileTexIndx[0][i]].GetSRV())
                    {
                        pContext->PSSetShaderResources(0, 1, &m_pRefTerrain->m_pTileTex[m_pTileTexIndx[0][i]].GetSRV());
                    }
                }
            }

            pContext->Draw(4, i*4);
        }

#if _DEBUG
        CN3Base::s_RenderInfo.nTerrain_Tile_Polygon += TotalTile * 2;
#endif

        if(m_LightMapVB && m_NumLightMapTex > 0)
        {
            ID3D11Buffer* pLightMapVB = m_LightMapVB.Get();
            pContext->IASetVertexBuffers(0, 1, &pLightMapVB, &stride, &offset);

            CN3RenderStateMgr::SetBlendState("AlphaBlend");

            for(int i=0;i<m_NumLightMapTex;i++)
            {
                if(m_pRefLightMapTex[i] && m_pRefLightMapTex[i]->GetSRV())
                {
                    pContext->PSSetShaderResources(0, 1, &m_pRefLightMapTex[i]->GetSRV());
                }
                pContext->Draw(4, i*4);
            }

            CN3RenderStateMgr::SetBlendState("Default");
        }
    }
}

void CN3TerrainPatch::AddInstance(const XMFLOAT4X4& world, const XMFLOAT4& color, 
                                   const XMFLOAT2& texScale, const XMFLOAT2& texOffset)
{
    InstanceData inst;
    inst.World = world;
    inst.Color = color;
    inst.TextureScale = texScale;
    inst.TextureOffset = texOffset;
    m_Instances.push_back(inst);
}

void CN3TerrainPatch::UpdateInstanceBuffer()
{
    if(m_Instances.empty()) return;
    if(!CN3Base::s_pd3dDevice) return;

    if(!m_InstanceBuffer)
    {
        D3D11_BUFFER_DESC bd = {};
        bd.Usage = D3D11_USAGE_DYNAMIC;
        bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        bd.ByteWidth = (UINT)(m_Instances.size() * sizeof(InstanceData));
        bd.ByteWidth = ((bd.ByteWidth + 15) / 16) * 16;

        CN3Base::s_pd3dDevice->CreateBuffer(&bd, NULL, &m_InstanceBuffer);
    }

    if(!m_InstanceBuffer) return;

    D3D11_MAPPED_SUBRESOURCE mapped;
    HRESULT hr = CN3Base::s_pd3dDeviceContext->Map(m_InstanceBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    if(SUCCEEDED(hr))
    {
        memcpy(mapped.pData, m_Instances.data(), m_Instances.size() * sizeof(InstanceData));
        CN3Base::s_pd3dDeviceContext->Unmap(m_InstanceBuffer.Get(), 0);
    }
}

void CN3TerrainPatch::RenderInstanced()
{
    if(m_bIsRender==FALSE) return;
    if(m_Instances.empty()) return;
    if(!m_VertexBuffer || !m_InstanceBuffer) return;

    UpdateInstanceBuffer();

    auto pContext = CN3Base::s_pd3dDeviceContext.Get();
    if(!pContext) return;

    UINT strides[2] = { sizeof(VertexPositionNormalTexture), sizeof(InstanceData) };
    UINT offsets[2] = { 0, 0 };
    ID3D11Buffer* buffers[2] = { m_VertexBuffer.Get(), m_InstanceBuffer.Get() };
    pContext->IASetVertexBuffers(0, 2, buffers, strides, offsets);
    pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

    if(m_pRefColorTex && m_pRefColorTex->GetSRV())
    {
        pContext->PSSetShaderResources(0, 1, &m_pRefColorTex->GetSRV());
    }

    pContext->DrawInstanced(4, (UINT)m_Instances.size(), 0, 0);
}

inline float CN3TerrainPatch::UVConvert(float uv)
{
    return uv;
}
