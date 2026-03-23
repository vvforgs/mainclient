#pragma once

#include "N3BaseFileAccess.h"

class CN3PMesh : public CN3BaseFileAccess
{
    friend class CN3FXPMeshInstance;
    friend class CN3PMeshInstance;
    friend class CN3PMeshCreate;
    friend class CPMeshEditor;

public:
    struct __LODCtrlValue
    {
        float fDist;
        int iNumVertices;
    };

    struct __EdgeCollapse
    {
        int NumIndicesToLose, NumIndicesToChange, NumVerticesToLose;
        int iIndexChanges;
        int CollapseTo;
        bool bShouldCollapse;
    };

protected:
    int m_iNumCollapses;
    int m_iTotalIndexChanges;
    int *m_pAllIndexChanges;

    __EdgeCollapse* m_pCollapses;

    __VertexT1* m_pVertices;
    __VertexT2* m_pVertices2;
    uint16_t* m_pIndices;

    int m_iMaxNumVertices, m_iMaxNumIndices;
    int m_iMinNumVertices, m_iMinNumIndices;

    __Vector3 m_vMin, m_vMax;
    float m_fRadius;

    int m_iLODCtrlValueCount;
    __LODCtrlValue* m_pLODCtrlValues;

protected:
#ifdef _N3TOOL
    static int SortByDistance(const void *pArg1, const void *pArg2);
#endif

public:
#ifdef _N3TOOL
    void ReGenerateSharpNormal();
    void ReGenerateSmoothNormal();
    int LODCtrlCount() { return m_iLODCtrlValueCount; }
    void LODCtrlSet(__LODCtrlValue* pLODCtrls, int nCount);
    __LODCtrlValue* LODCtrlGet(int index) { if(index < 0 || index >= m_iLODCtrlValueCount) return NULL; return &m_pLODCtrlValues[index]; }
    int CollapsesCount() { return m_iNumCollapses; }
#endif

    __Vector3 Min() { return m_vMin; }
    __Vector3 Max() { return m_vMax; }

    void Release();
    HRESULT Create(int iNumVertices, int iNumIndices);
    HRESULT GenerateSecondUV();
    
    bool Load(HANDLE hFile);
#ifdef _N3TOOL
    bool Save(HANDLE hFile);
#endif
    
    void FindMinMax();

    float Radius() { return m_fRadius; }
    int GetMinNumVertices() const {return m_iMinNumVertices;}
    int GetMaxNumVertices() const {return m_iMaxNumVertices;}
    int GetMaxNumIndices() const {return m_iMaxNumIndices;}
    int GetMinNumIndices() const {return m_iMinNumIndices;}

    __VertexT1* GetVertices() const { return m_pVertices; }
    __VertexT2* GetVertices2() const { return m_pVertices2; }
    uint16_t* GetIndices() const { return m_pIndices;}

#ifdef _N3TOOL
    void CopyMesh(CN3PMesh* pSrcPMesh);
#endif

    CN3PMesh();
    virtual ~CN3PMesh();
};
