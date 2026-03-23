#include "StdAfxBase.h"
#include "N3TerrainQuadTree.h"
#include "N3Terrain.h"
#include "N3TerrainPatch.h"

CN3TerrainQuadTree::CN3TerrainQuadTree()
    : m_pRootNode(nullptr)
    , m_pTerrain(nullptr)
    , m_iMaxDepth(0)
    , m_fMinNodeSize(0)
    , m_iVisibleNodes(0)
    , m_iTotalNodes(0)
{
    m_fLODDistances[0] = 100.0f;
    m_fLODDistances[1] = 200.0f;
    m_fLODDistances[2] = 400.0f;
    m_fLODDistances[3] = 800.0f;
    m_fLODDistances[4] = 1600.0f;
}

CN3TerrainQuadTree::~CN3TerrainQuadTree()
{
    Release();
}

void CN3TerrainQuadTree::Release()
{
    delete m_pRootNode;
    m_pRootNode = nullptr;
    m_pTerrain = nullptr;
    
    m_iVisibleNodes = 0;
    m_iTotalNodes = 0;
    
    CN3Base::Release();
}

bool CN3TerrainQuadTree::Create(CN3Terrain* pTerrain, int maxDepth)
{
    if (!pTerrain || maxDepth < 1)
        return false;
        
    Release();
    
    m_pTerrain = pTerrain;
    m_iMaxDepth = maxDepth;
    
    m_pRootNode = new QuadNode();
    m_pRootNode->Size = static_cast<float>(m_pTerrain->GetMapSize());
    m_pRootNode->Center = XMFLOAT3(m_pRootNode->Size * 0.5f, 0, m_pRootNode->Size * 0.5f);
    
    m_fMinNodeSize = m_pRootNode->Size / (1 << maxDepth);
    
    BuildTree(m_pRootNode, 0);
    
    return true;
}

void CN3TerrainQuadTree::BuildTree(QuadNode* node, int depth)
{
    if (!node || depth >= m_iMaxDepth)
        return;
        
    float halfSize = node->Size * 0.5f;
    float quarterSize = halfSize * 0.5f;
    
    for (int i = 0; i < 4; ++i)
    {
        node->Children[i] = new QuadNode();
        node->Children[i]->Size = halfSize;
        
        float offsetX = (i & 1) ? quarterSize : -quarterSize;
        float offsetZ = (i & 2) ? quarterSize : -quarterSize;
        
        node->Children[i]->Center.x = node->Center.x + offsetX;
        node->Children[i]->Center.z = node->Center.z + offsetZ;
        
        CalculateNodeHeightBounds(node->Children[i]);
        
        if (depth == m_iMaxDepth - 1)
        {
            CreatePatchForNode(node->Children[i]);
        }
        
        BuildTree(node->Children[i], depth + 1);
    }
    
    ++m_iTotalNodes;
}

void CN3TerrainQuadTree::CalculateNodeHeightBounds(QuadNode* node)
{
    if (!node || !m_pTerrain)
        return;
        
    float minH = FLT_MAX;
    float maxH = -FLT_MAX;
    
    int startX = static_cast<int>(node->Center.x - node->Size * 0.5f);
    int startZ = static_cast<int>(node->Center.z - node->Size * 0.5f);
    int endX = static_cast<int>(node->Center.x + node->Size * 0.5f);
    int endZ = static_cast<int>(node->Center.z + node->Size * 0.5f);
    
    for (int x = startX; x <= endX; ++x)
    {
        for (int z = startZ; z <= endZ; ++z)
        {
            float h = m_pTerrain->GetHeight(static_cast<float>(x), static_cast<float>(z));
            if (h < minH) minH = h;
            if (h > maxH) maxH = h;
        }
    }
    
    node->MinHeight = minH;
    node->MaxHeight = maxH;
    node->Center.y = (minH + maxH) * 0.5f;
}

void CN3TerrainQuadTree::CreatePatchForNode(QuadNode* node)
{
    if (!node || !m_pTerrain)
        return;
        
    node->Patch = new CN3TerrainPatch();
    node->Patch->Init(m_pTerrain);
}

void CN3TerrainQuadTree::UpdateFrustumPlanes()
{
    XMMATRIX viewProj = XMMatrixMultiply(CN3Base::s_CameraData.mtxView, CN3Base::s_CameraData.mtxProjection);
    
    XMFLOAT4X4 vp;
    XMStoreFloat4x4(&vp, viewProj);
    
    m_FrustumPlanes[0].x = vp._14 + vp._11;
    m_FrustumPlanes[0].y = vp._24 + vp._21;
    m_FrustumPlanes[0].z = vp._34 + vp._31;
    m_FrustumPlanes[0].w = vp._44 + vp._41;
    
    m_FrustumPlanes[1].x = vp._14 - vp._11;
    m_FrustumPlanes[1].y = vp._24 - vp._21;
    m_FrustumPlanes[1].z = vp._34 - vp._31;
    m_FrustumPlanes[1].w = vp._44 - vp._41;
    
    m_FrustumPlanes[2].x = vp._14 + vp._12;
    m_FrustumPlanes[2].y = vp._24 + vp._22;
    m_FrustumPlanes[2].z = vp._34 + vp._32;
    m_FrustumPlanes[2].w = vp._44 + vp._42;
    
    m_FrustumPlanes[3].x = vp._14 - vp._12;
    m_FrustumPlanes[3].y = vp._24 - vp._22;
    m_FrustumPlanes[3].z = vp._34 - vp._32;
    m_FrustumPlanes[3].w = vp._44 - vp._42;
    
    m_FrustumPlanes[4].x = vp._13;
    m_FrustumPlanes[4].y = vp._23;
    m_FrustumPlanes[4].z = vp._33;
    m_FrustumPlanes[4].w = vp._43;
    
    m_FrustumPlanes[5].x = vp._14 - vp._13;
    m_FrustumPlanes[5].y = vp._24 - vp._23;
    m_FrustumPlanes[5].z = vp._34 - vp._33;
    m_FrustumPlanes[5].w = vp._44 - vp._43;
    
    for (int i = 0; i < 6; ++i)
    {
        XMVECTOR plane = XMLoadFloat4(&m_FrustumPlanes[i]);
        XMVECTOR length = XMVector4Length(plane);
        plane = XMVectorDivide(plane, length);
        XMStoreFloat4(&m_FrustumPlanes[i], plane);
    }
}

void CN3TerrainQuadTree::Update(const XMFLOAT3& viewPos)
{
    m_vViewPos = viewPos;
    
    UpdateFrustumPlanes();
    
    m_iVisibleNodes = 0;
    
    if (m_pRootNode)
    {
        UpdateNodeVisibility(m_pRootNode, viewPos);
    }
}

void CN3TerrainQuadTree::UpdateNodeVisibility(QuadNode* node, const XMFLOAT3& viewPos)
{
    if (!node)
        return;
        
    if (!IsNodeVisible(node))
        return;
        
    if (node->IsLeaf())
    {
        if (node->Patch)
        {
            int lodLevel = DetermineLODLevel(node, viewPos);
            node->Patch->SetLevel(lodLevel);
            ++m_iVisibleNodes;
        }
        return;
    }
    
    for (int i = 0; i < 4; ++i)
    {
        UpdateNodeVisibility(node->Children[i], viewPos);
    }
}

void CN3TerrainQuadTree::Render()
{
    if (m_pRootNode)
    {
        RenderNode(m_pRootNode);
    }
}

void CN3TerrainQuadTree::RenderNode(QuadNode* node)
{
    if (!node)
        return;
        
    if (!IsNodeVisible(node))
        return;
        
    if (node->IsLeaf())
    {
        if (node->Patch)
        {
            node->Patch->Render();
        }
        return;
    }
    
    for (int i = 0; i < 4; ++i)
    {
        RenderNode(node->Children[i]);
    }
}

bool CN3TerrainQuadTree::IsNodeVisible(const QuadNode* node) const
{
    if (!node)
        return false;
        
    XMFLOAT3 center(node->Center.x, (node->MinHeight + node->MaxHeight) * 0.5f, node->Center.z);
    float radius = sqrtf(node->Size * node->Size * 0.25f + 
                        (node->MaxHeight - node->MinHeight) * (node->MaxHeight - node->MinHeight) * 0.25f);
                        
    for (int i = 0; i < 6; ++i)
    {
        XMVECTOR plane = XMLoadFloat4(&m_FrustumPlanes[i]);
        XMVECTOR point = XMLoadFloat3(&center);
        
        float distance = XMVectorGetX(XMPlaneDotCoord(plane, point));
        
        if (distance < -radius)
            return false;
    }
    
    return true;
}

int CN3TerrainQuadTree::DetermineLODLevel(const QuadNode* node, const XMFLOAT3& viewPos) const
{
    if (!node)
        return 0;
        
    XMVECTOR nodePos = XMLoadFloat3(&node->Center);
    XMVECTOR viewPosVec = XMLoadFloat3(&viewPos);
    float distance = XMVectorGetX(XMVector3Length(XMVectorSubtract(nodePos, viewPosVec)));
    
    for (int i = 0; i < MAX_LOD_LEVELS; ++i)
    {
        if (distance <= m_fLODDistances[i])
            return i;
    }
    
    return MAX_LOD_LEVELS - 1;
}
