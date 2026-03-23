#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <vector>

using namespace DirectX;
using Microsoft::WRL::ComPtr;

class CN3TerrainPatch;
class CN3Terrain;

struct QuadNode
{
    XMFLOAT3 Center;
    float Size;
    float MinHeight;
    float MaxHeight;
    
    QuadNode* Children[4];
    CN3TerrainPatch* Patch;
    
    bool IsLeaf() const { return Children[0] == nullptr; }
    
    QuadNode()
        : Center(0, 0, 0)
        , Size(0)
        , MinHeight(0)
        , MaxHeight(0)
        , Patch(nullptr)
    {
        for (int i = 0; i < 4; ++i)
            Children[i] = nullptr;
    }
    
    ~QuadNode()
    {
        for (int i = 0; i < 4; ++i)
        {
            delete Children[i];
            Children[i] = nullptr;
        }
    }
};

class CN3TerrainQuadTree : public CN3Base
{
public:
    CN3TerrainQuadTree();
    virtual ~CN3TerrainQuadTree();
    
    void Release();
    bool Create(CN3Terrain* pTerrain, int maxDepth);
    void Update(const XMFLOAT3& viewPos);
    void Render();
    
protected:
    void BuildTree(QuadNode* node, int depth);
    void UpdateNodeVisibility(QuadNode* node, const XMFLOAT3& viewPos);
    void RenderNode(QuadNode* node);
    bool IsNodeVisible(const QuadNode* node) const;
    int  DetermineLODLevel(const QuadNode* node, const XMFLOAT3& viewPos) const;
    void CalculateNodeHeightBounds(QuadNode* node);
    void CreatePatchForNode(QuadNode* node);
    void UpdateFrustumPlanes();
    
protected:
    QuadNode* m_pRootNode;
    CN3Terrain* m_pTerrain;
    
    int m_iMaxDepth;
    float m_fMinNodeSize;
    
    static const int MAX_LOD_LEVELS = 5;
    float m_fLODDistances[MAX_LOD_LEVELS];
    
    XMFLOAT4 m_FrustumPlanes[6];
    
    XMFLOAT3 m_vViewPos;
    
    int m_iVisibleNodes;
    int m_iTotalNodes;
};
