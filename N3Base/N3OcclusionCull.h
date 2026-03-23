#include "StdAfxBase.h"
#include "N3Camera.h"
#include "N3Shape.h"

CN3OcclusionCull:: CN3OcclusionCull()
{
}

CN3OcclusionCull::~CN3OcclusionCull()
{
}

CN3OcclusionCull::CN3OcclusionCull()
{
    m_QueryBudget = 64;
    m_MinTestInterval = 0.1f;
    m_VisibilityThreshold = 0.02f;
}

CN3OcclusionCull::~CN3OcclusionCull()
{
}
CN3OcclusionCull::CN3OcclusionCull()
{
}
CN3OcclusionCull::~CN3OcclusionCull()
{
    s_MngTex.Delete(&m_pTexture);
    m_pTexture = nullptr;
    m_pTexture = nullptr;
}

