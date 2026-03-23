#include "StdAfxBase.h"
#include "N3UIImage.h"
#include "N3Texture.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif

CN3UIImage::CN3UIImage()
{
    m_eType = UI_TYPE_IMAGE;
    m_pTexRef = NULL;
    m_szTexFN = "";
    m_pAnimImagesRef = NULL;

    ZeroMemory(&m_frcUVRect, sizeof(m_frcUVRect));
    m_Color = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
    m_fAnimFrame = 30.0f;
    m_iAnimCount = 0;
    m_fCurAnimFrame = 0.0f;
}

CN3UIImage::~CN3UIImage()
{
    ReleaseResources();
    m_pTexRef = nullptr;
    if (m_pAnimImagesRef) {
        delete[] m_pAnimImagesRef;
        m_pAnimImagesRef = NULL;
    }
}

void CN3UIImage::Release()
{
    CN3UIBase::Release();
    ReleaseResources();
    m_pTexRef = nullptr;
    m_szTexFN = "";

    ZeroMemory(&m_frcUVRect, sizeof(m_frcUVRect));
    m_Color = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
    m_fAnimFrame = 30.0f;
    m_iAnimCount = 0;
    m_fCurAnimFrame = 0.0f;
    if (m_pAnimImagesRef) {
        delete[] m_pAnimImagesRef;
        m_pAnimImagesRef = NULL;
    }
}

void CN3UIImage::Init(CN3UIBase* pParent)
{
    CN3UIBase::Init(pParent);
    CreateVertexBuffer();
}

bool CN3UIImage::CreateVertexBuffer()
{
    if (!s_pd3dDevice)
        return false;

    UIVertex vertices[4];
    float left = (float)m_rcRegion.left - 0.5f;
    float top = (float)m_rcRegion.top - 0.5f;
    float right = (float)m_rcRegion.right - 0.5f;
    float bottom = (float)m_rcRegion.bottom - 0.5f;

    vertices[0].Position = XMFLOAT3(left, top, UI_DEFAULT_Z);
    vertices[1].Position = XMFLOAT3(right, top, UI_DEFAULT_Z);
    vertices[2].Position = XMFLOAT3(right, bottom, UI_DEFAULT_Z);
    vertices[3].Position = XMFLOAT3(left, bottom, UI_DEFAULT_Z);

    vertices[0].TexCoord = XMFLOAT2(m_frcUVRect.left, m_frcUVRect.top);
    vertices[1].TexCoord = XMFLOAT2(m_frcUVRect.right, m_frcUVRect.top);
    vertices[2].TexCoord = XMFLOAT2(m_frcUVRect.right, m_frcUVRect.bottom);
    vertices[3].TexCoord = XMFLOAT2(m_frcUVRect.left, m_frcUVRect.bottom);

    for (int i = 0; i < 4; ++i)
        vertices[i].Color = m_Color;

    D3D11_BUFFER_DESC bd = {};
    bd.Usage = D3D11_USAGE_DYNAMIC;
    bd.ByteWidth = sizeof(UIVertex) * 4;
    bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    D3D11_SUBRESOURCE_DATA initData = {};
    initData.pSysMem = vertices;

    HRESULT hr = s_pd3dDevice->CreateBuffer(&bd, &initData, m_pVertexBuffer.GetAddressOf());
    return SUCCEEDED(hr);
}

void CN3UIImage::UpdateVertexBuffer()
{
    if (!s_pd3dDeviceContext || !m_pVertexBuffer)
        return;

    D3D11_MAPPED_SUBRESOURCE mappedResource;
    HRESULT hr = s_pd3dDeviceContext->Map(m_pVertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (SUCCEEDED(hr))
    {
        UIVertex* vertices = (UIVertex*)mappedResource.pData;

        float left = (float)m_rcRegion.left - 0.5f;
        float top = (float)m_rcRegion.top - 0.5f;
        float right = (float)m_rcRegion.right - 0.5f;
        float bottom = (float)m_rcRegion.bottom - 0.5f;

        vertices[0].Position = XMFLOAT3(left, top, UI_DEFAULT_Z);
        vertices[1].Position = XMFLOAT3(right, top, UI_DEFAULT_Z);
        vertices[2].Position = XMFLOAT3(right, bottom, UI_DEFAULT_Z);
        vertices[3].Position = XMFLOAT3(left, bottom, UI_DEFAULT_Z);

        vertices[0].TexCoord = XMFLOAT2(m_frcUVRect.left, m_frcUVRect.top);
        vertices[1].TexCoord = XMFLOAT2(m_frcUVRect.right, m_frcUVRect.top);
        vertices[2].TexCoord = XMFLOAT2(m_frcUVRect.right, m_frcUVRect.bottom);
        vertices[3].TexCoord = XMFLOAT2(m_frcUVRect.left, m_frcUVRect.bottom);

        for (int i = 0; i < 4; ++i)
            vertices[i].Color = m_Color;

        s_pd3dDeviceContext->Unmap(m_pVertexBuffer.Get(), 0);
    }
}

void CN3UIImage::ReleaseResources()
{
    m_pVertexBuffer.Reset();
    m_pTextureRV.Reset();
}

void CN3UIImage::SetTex(const std::string& szFN)
{
    m_szTexFN = szFN;
    if (m_pTexRef) { m_pTexRef = nullptr; }
    if (szFN.empty()) return;
    
    m_pTexRef = s_MngTex.Get(szFN);
    if (!m_pTexRef) m_pTexRef = s_MngTex.Add(szFN);
    if (m_pTexRef && m_pTexRef->Get())
    {
        D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
        srvDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
        srvDesc.Texture2D.MipLevels = 1;

        s_pd3dDevice->CreateShaderResourceView(m_pTexRef->Get(), &srvDesc, m_pTextureRV.GetAddressOf());
    }
}

void CN3UIImage::SetRegion(const RECT& Rect)
{
    CN3UIBase::SetRegion(Rect);
    UpdateVertexBuffer();
}

void CN3UIImage::SetUVRect(float left, float top, float right, float bottom)
{
    m_frcUVRect.left = left;
    m_frcUVRect.top = top;
    m_frcUVRect.right = right;
    m_frcUVRect.bottom = bottom;
    UpdateVertexBuffer();
}

void CN3UIImage::SetColor(const XMFLOAT4& color)
{
    m_Color = color;
    UpdateVertexBuffer();
}

void CN3UIImage::Tick()
{
    CN3UIBase::Tick();
    
    if (UISTYLE_IMAGE_ANIMATE & m_dwStyle)
    {
        m_fCurAnimFrame += (s_fSecPerFrm * m_fAnimFrame);
        if (m_fCurAnimFrame >= (float)m_iAnimCount) m_fCurAnimFrame = 0.0f;
    }
}

void CN3UIImage::Render()
{
    if (!m_bVisible) return;

    if (UISTYLE_IMAGE_ANIMATE & m_dwStyle)
    {
        int iAnimIndex = (int)m_fCurAnimFrame;
        if (iAnimIndex >= m_iAnimCount) return;
        if (m_pAnimImagesRef && m_pAnimImagesRef[iAnimIndex])
            m_pAnimImagesRef[iAnimIndex]->Render();
        return;
    }

    if (!m_pVertexBuffer)
        return;

    UINT stride = sizeof(UIVertex);
    UINT offset = 0;
    s_pd3dDeviceContext->IASetVertexBuffers(0, 1, m_pVertexBuffer.GetAddressOf(), &stride, &offset);
    s_pd3dDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);

    if (m_pTextureRV)
    {
        s_pd3dDeviceContext->PSSetShaderResources(0, 1, m_pTextureRV.GetAddressOf());
    }

    s_pd3dDeviceContext->Draw(4, 0);

    CN3UIBase::Render();
}

void CN3UIImage::RenderIconWrapper()
{
    Render();
}

bool CN3UIImage::Load(HANDLE hFile)
{
    if (false == CN3UIBase::Load(hFile)) return false;
    DWORD dwNum;
    __ASSERT(NULL == m_pTexRef, "load before not initialized");
    int	iStrLen = 0;
    ReadFile(hFile, &iStrLen, sizeof(iStrLen), &dwNum, NULL);
    char szFName[MAX_PATH] = "";
    if (iStrLen>0)
    {
        ReadFile(hFile, szFName, iStrLen, &dwNum, NULL);
        szFName[iStrLen]='\0';
        this->SetTex(szFName);
    } 

    ReadFile(hFile, &m_frcUVRect, sizeof(m_frcUVRect), &dwNum, NULL);
    ReadFile(hFile, &m_fAnimFrame, sizeof(m_fAnimFrame), &dwNum, NULL);

    m_iAnimCount = 0;
    for(UIListItor itor = m_Children.begin(); m_Children.end() != itor; ++itor)
    {
        if(UI_TYPE_IMAGE == (*itor)->UIType()) m_iAnimCount++;
    }

    if ((UISTYLE_IMAGE_ANIMATE & m_dwStyle) && m_iAnimCount > 0)
    {
        m_pAnimImagesRef = new CN3UIImage*[m_iAnimCount];
        ZeroMemory(m_pAnimImagesRef, sizeof(CN3UIImage*)*m_iAnimCount);
        int i=0;
        for(UIListItor itor = m_Children.begin(); m_Children.end() != itor; ++itor)
        {
            if(UI_TYPE_IMAGE == (*itor)->UIType()) m_pAnimImagesRef[i] = (CN3UIImage*)(*itor);
            __ASSERT(m_pAnimImagesRef[i]->GetReserved() == (uint32_t)i, "animate Image load fail");
            ++i;
        }
    }

    UpdateVertexBuffer();
    return true;
}

void CN3UIImage::operator = (const CN3UIImage& other)
{
    CN3UIBase::operator = (other);

    m_Color = other.m_Color;
    m_fAnimFrame = other.m_fAnimFrame;
    m_fCurAnimFrame = other.m_fCurAnimFrame;
    m_frcUVRect = other.m_frcUVRect;
    m_iAnimCount = other.m_iAnimCount;

    if (other.m_pTexRef) m_pTexRef = s_MngTex.Get(other.m_pTexRef->FileName());
    m_szTexFN = other.m_szTexFN;

    m_iAnimCount = m_Children.size();
    if ((UISTYLE_IMAGE_ANIMATE & m_dwStyle) && m_iAnimCount>0)
    {
        m_pAnimImagesRef = new CN3UIImage*[m_iAnimCount];
        ZeroMemory(m_pAnimImagesRef, sizeof(CN3UIImage*)*m_iAnimCount);
        int i=0;
        for(UIListItor itor = m_Children.begin(); m_Children.end() != itor; ++itor)
        {
            __ASSERT(UI_TYPE_IMAGE == (*itor)->UIType(), "animate image child UI type not image");
            m_pAnimImagesRef[i] = (CN3UIImage*)(*itor);
            __ASSERT(m_pAnimImagesRef[i]->GetReserved() == (uint32_t)i, "animate Image load fail");
            ++i;
        }
    }

    UpdateVertexBuffer();
}

BOOL CN3UIImage::MoveOffset(int iOffsetX, int iOffsetY)
{
    BOOL bRet = CN3UIBase::MoveOffset(iOffsetX, iOffsetY);
    if (bRet) UpdateVertexBuffer();
    return bRet;
}

#ifdef _N3TOOL
bool CN3UIImage::Save(HANDLE hFile)
{
    ReorderChildImage();
    if (false == CN3UIBase::Save(hFile)) return false;
    DWORD dwNum;
    if (m_pTexRef) m_szTexFN = m_pTexRef->FileName();
    int iStrLen = m_szTexFN.size();
    WriteFile(hFile, &iStrLen, sizeof(iStrLen), &dwNum, NULL);
    if (iStrLen>0)	WriteFile(hFile, m_szTexFN.c_str(), iStrLen, &dwNum, NULL);

    WriteFile(hFile, &m_frcUVRect, sizeof(m_frcUVRect), &dwNum, NULL);
    WriteFile(hFile, &m_fAnimFrame, sizeof(m_fAnimFrame), &dwNum, NULL);

    return true;
}

void CN3UIImage::ChangeImagePath(const std::string& szPathOld, const std::string& szPathNew)
{
    CN3UIBase::ChangeImagePath(szPathOld, szPathNew);

    std::string szOld = szPathOld, szNew = szPathNew;

    if(!szOld.empty()) ::CharLower(&(szOld[0]));
    if(!szNew.empty()) ::CharLower(&(szNew[0]));
    if(!m_szTexFN.empty()) ::CharLower(&(m_szTexFN[0]));

    if(m_pTexRef) m_szTexFN = m_pTexRef->FileName();
    int i = m_szTexFN.find(szOld);
    if(i >= 0) 
    {
        std::string szF = m_szTexFN.substr(0, i);
        std::string szL = m_szTexFN.substr(i + szOld.size());
        m_szTexFN = szF + szNew + szL;
        s_MngTex.Delete(&m_pTexRef);
        m_pTexRef = s_MngTex.Get(m_szTexFN);
    }
}

void CN3UIImage::GatherImageFileName(std::set<std::string>& setImgFile)
{
    CN3UIBase::GatherImageFileName(setImgFile);
	
    std::string szImgFN = m_szTexFN;
    if(!szImgFN.empty())
    {
        ::CharLower(&(szImgFN[0]));
        setImgFile.insert(szImgFN);
    }
}

void CN3UIImage::ReorderChildImage()
{
    if (m_iAnimCount<=0) return;
    CN3UIBase** pNewList = new CN3UIBase*[m_iAnimCount];
    ZeroMemory(pNewList, sizeof(CN3UIBase*)*m_iAnimCount);

    int i;
    for (i=0; i<m_iAnimCount; ++i)
    {
        CN3UIBase* pSelChild = NULL;
        for(UIListItor itor = m_Children.begin(); m_Children.end() != itor; ++itor)
        {
            CN3UIBase* pChild = (*itor);
            __ASSERT(UI_TYPE_IMAGE == pChild->UIType(), "not image child");
            if (NULL == pSelChild) pSelChild = pChild;
            else if (pSelChild->GetReserved() > pChild->GetReserved()) pSelChild = pChild;
        }
        __ASSERT(pSelChild,"smallest reserved child not found");
        pNewList[i] = pSelChild;
        RemoveChild(pSelChild);
    }
	
    for (i=0; i<m_iAnimCount; ++i) m_Children.push_back(pNewList[i]);

    delete [] pNewList;
}

CN3UIImage* CN3UIImage::GetChildImage(int iIndex)
{
    if (iIndex>=0 && iIndex < m_iAnimCount)	return m_pAnimImagesRef[iIndex];
    return NULL;
}

void CN3UIImage::SetAnimImage(int iAnimCount)
{
    int i;
    if (m_pAnimImagesRef)
    {
        for (i=0; i<m_iAnimCount; ++i)
        {
            if (m_pAnimImagesRef[i]) {delete m_pAnimImagesRef[i]; m_pAnimImagesRef[i] = NULL;}
        }
        delete [] m_pAnimImagesRef; m_pAnimImagesRef = NULL;
    }
    m_iAnimCount = iAnimCount;

    if (0 == m_iAnimCount)
    {
        SetStyle(m_dwStyle & (~UISTYLE_IMAGE_ANIMATE));
        CreateVertexBuffer();
        UpdateVertexBuffer();
    }
    else
    {
        SetStyle(m_dwStyle | UISTYLE_IMAGE_ANIMATE);
        s_MngTex.Delete(&m_pTexRef);
        UpdateVertexBuffer();

        m_pAnimImagesRef = new CN3UIImage*[m_iAnimCount];
        ZeroMemory(m_pAnimImagesRef, sizeof(CN3UIImage*)*m_iAnimCount);
        for (i=0; i<m_iAnimCount; ++i)
        {
            m_pAnimImagesRef[i] = new CN3UIImage();
            m_pAnimImagesRef[i]->Init(this);
            m_pAnimImagesRef[i]->SetReserved(i);
            m_pAnimImagesRef[i]->SetRegion(m_rcRegion);
        }
    }
}

bool CN3UIImage::ReplaceAllTextures(const std::string& strFind, const std::string& strReplace)
{
    if (strFind.size() <= 0 || strReplace.size() <= 0) return false;
    while (m_pTexRef)
    {
        char szFindDir[_MAX_DIR], szFindFName[_MAX_FNAME], szFindExt[_MAX_EXT];
        char szReplaceDir[_MAX_DIR], szReplaceFName[_MAX_FNAME], szReplaceExt[_MAX_EXT];
        char szTexDir[_MAX_DIR], szTexFName[_MAX_FNAME], szTexExt[_MAX_EXT];
        _splitpath(strFind.c_str(), NULL, szFindDir, szFindFName, szFindExt);
        _splitpath(strReplace.c_str(), NULL, szReplaceDir, szReplaceFName, szReplaceExt);
        _splitpath(m_pTexRef->FileName().c_str(), NULL, szTexDir, szTexFName, szTexExt);

        if (lstrlen(szFindFName) == 0 || lstrlen(szFindExt) == 0 ||
            lstrlen(szReplaceFName) == 0 || lstrlen(szReplaceExt) == 0) return false;

        std::string strNew(szTexDir);
        if (lstrcmpi(szFindFName, "*") == 0)
        {
            if (lstrcmpi(szFindExt, ".*") == 0)
            {
                if (lstrcmpi(szReplaceFName, "*") == 0)	strNew += szTexFName;
                else strNew += szReplaceFName;
                if (lstrcmpi(szReplaceExt, ".*") == 0) strNew += szTexExt;
                else strNew += szReplaceExt;
            }
            else
            {
                if (lstrcmpi(szFindExt, szTexExt) != 0 ) break;

                if (lstrcmpi(szReplaceFName, "*") == 0)	strNew += szTexFName;
                else strNew += szReplaceFName;
                if (lstrcmpi(szReplaceExt, ".*") == 0) strNew += szTexExt;
                else strNew += szReplaceExt;
            }
        }
        else
        {
            if (lstrcmpi(szFindFName, szTexFName) != 0 ) break;

            if (lstrcmpi(szFindExt, ".*") == 0)
            {
                if (lstrcmpi(szReplaceFName, "*") == 0)	strNew += szFindFName;
                else strNew += szReplaceFName;
                if (lstrcmpi(szReplaceExt, ".*") == 0) strNew += szTexExt;
                else strNew += szReplaceExt;
            }
            else
            {
                if (lstrcmpi(szFindExt, szTexExt) != 0 ) break;

                if (lstrcmpi(szReplaceFName, "*") == 0)	strNew += szFindFName;
                else strNew += szReplaceFName;
                if (lstrcmpi(szReplaceExt, ".*") == 0) strNew += szTexExt;
                else strNew += szReplaceExt;
            }
        }
        SetTex(strNew);
        break;
    }
    return CN3UIBase::ReplaceAllTextures(strFind, strReplace);
}
#endif
