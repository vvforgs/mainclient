#include "StdAfxBase.h"
#include "N3OcclusionCull.h"
#include "N3Camera.h"
#include "N3Shape.h"

CN3OcclusionCull::CN3OcclusionCull()
{
    m_QueryBudget = 64;
    m_MinTestInterval = 0.1f;
    m_VisibilityThreshold = 0.02f;
    
    m_pCamera = NULL;
    m_CurrentFrame = 0;
    m_CurrentTime = 0.0f;
    
    m_VisibleCount = 0;
    m_CulledCount = 0;
    m_QueryCount = 0;
}

CN3OcclusionCull::~CN3OcclusionCull()
{
    Release();
}

void CN3OcclusionCull::Release()
{
    m_Queries.clear();
    while (!m_FreeQueries.empty())
        m_FreeQueries.pop();
    m_PendingShapes.clear();
    
    m_VisibleCount = 0;
    m_CulledCount = 0;
    m_QueryCount = 0;
    
    CN3Base::Release();
}

bool CN3OcclusionCull::Create()
{
    return CreateQueries(m_QueryBudget);
}

bool CN3OcclusionCull::CreateQueries(int count)
{
    ID3D11Device* pDevice = CN3Base::s_lpD3DDev;
    if (!pDevice) return false;
    
    D3D11_QUERY_DESC desc;
    ZeroMemory(&desc, sizeof(desc));
    desc.Query = D3D11_QUERY_OCCLUSION;
    
    m_Queries.resize(count);
    
    for (int i = 0; i < count; i++)
    {
        HRESULT hr = pDevice->CreateQuery(&desc, m_Queries[i].Query.GetAddressOf());
        if (FAILED(hr)) return false;
        
        m_Queries[i].Shape = NULL;
        m_Queries[i].IsVisible = true;
        m_Queries[i].LastVisibleFrame = 0;
        m_Queries[i].LastTestTime = 0.0f;
        
        m_FreeQueries.push(&m_Queries[i]);
    }
    
    return true;
}

void CN3OcclusionCull::BeginOcclusionTest(CN3Camera* pCamera)
{
    m_pCamera = pCamera;
    m_CurrentFrame++;
    m_CurrentTime = CN3Base::TimeGet();
    
    ProcessQueries();
    UpdateVisibility();
    
    m_VisibleCount = 0;
    m_CulledCount = 0;
    m_QueryCount = 0;
}

void CN3OcclusionCull::EndOcclusionTest()
{
    m_pCamera = NULL;
}

void CN3OcclusionCull::AddShape(CN3Shape* pShape)
{
    if (!pShape) return;
    
    if (std::find(m_PendingShapes.begin(), m_PendingShapes.end(), pShape) == m_PendingShapes.end())
        m_PendingShapes.push_back(pShape);
}

void CN3OcclusionCull::RemoveShape(CN3Shape* pShape)
{
    if (!pShape) return;
    
    auto it = std::find(m_PendingShapes.begin(), m_PendingShapes.end(), pShape);
    if (it != m_PendingShapes.end())
        m_PendingShapes.erase(it);
        
    for (auto& query : m_Queries)
    {
        if (query.Shape == pShape)
        {
            query.Shape = NULL;
            query.IsVisible = true;
            m_FreeQueries.push(&query);
        }
    }
}

bool CN3OcclusionCull::IsVisible(CN3Shape* pShape) const
{
    if (!pShape) return true;
    
    for (const auto& query : m_Queries)
    {
        if (query.Shape == pShape)
            return query.IsVisible;
    }
    
    return true;
}

float CN3OcclusionCull::GetVisibility(CN3Shape* pShape) const
{
    if (!pShape) return 1.0f;
    
    for (const auto& query : m_Queries)
    {
        if (query.Shape == pShape)
            return query.IsVisible ? 1.0f : 0.0f;
    }
    
    return 1.0f;
}

void CN3OcclusionCull::ProcessQueries()
{
    ID3D11DeviceContext* pContext = CN3Base::s_lpD3DDevContext;
    if (!pContext) return;
    
    for (auto& query : m_Queries)
    {
        if (!query.Shape || !query.Query)
            continue;
            
        UINT64 pixels = 0;
        if (SUCCEEDED(pContext->GetData(query.Query.Get(), &pixels, sizeof(UINT64), 0)))
        {
            bool wasVisible = query.IsVisible;
            query.IsVisible = (pixels > 0);
            
            if (query.IsVisible)
                query.LastVisibleFrame = m_CurrentFrame;
                
            if (!query.IsVisible && wasVisible)
            {
                m_FreeQueries.push(&query);
                query.Shape = NULL;
            }
        }
    }
}

void CN3OcclusionCull::UpdateVisibility()
{
    if (!m_pCamera) return;
    
    XMMATRIX viewProj = XMLoadFloat4x4(&m_pCamera->m_ViewProj);
    
    for (auto it = m_PendingShapes.begin(); it != m_PendingShapes.end();)
    {
        CN3Shape* pShape = *it;
        
        bool found = false;
        for (const auto& query : m_Queries)
        {
            if (query.Shape == pShape)
            {
                found = true;
                if (m_CurrentTime - query.LastTestTime < m_MinTestInterval)
                    break;
            }
        }
        
        if (!found && !m_FreeQueries.empty())
        {
            OcclusionQuery* pQuery = m_FreeQueries.front();
            m_FreeQueries.pop();
            
            if (TestVisibility(pShape, viewProj))
            {
                pQuery->Shape = pShape;
                pQuery->LastTestTime = m_CurrentTime;
                m_QueryCount++;
            }
            else
            {
                m_FreeQueries.push(pQuery);
            }
            
            it = m_PendingShapes.erase(it);
        }
        else
        {
            ++it;
        }
    }
}

bool CN3OcclusionCull::TestVisibility(CN3Shape* pShape, const XMMATRIX& viewProj)
{
    if (!pShape) return false;
    
    ID3D11DeviceContext* pContext = CN3Base::s_lpD3DDevContext;
    if (!pContext) return false;
    
    const __Vector3& center = pShape->GetBoundData().vCenter;
    const __Vector3& extent = pShape->GetBoundData().vExtent;
    
    XMVECTOR vCenter = XMLoadFloat3(&center);
    XMVECTOR vExtent = XMLoadFloat3(&extent);
    
    XMVECTOR vMin = vCenter - vExtent;
    XMVECTOR vMax = vCenter + vExtent;
    
    return true;
}
