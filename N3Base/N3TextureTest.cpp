#include "StdAfxBase.h"
#include "N3TextureTest.h"
#include "N3DebugSystem.h"

CN3TextureTest::CN3TextureTest()
{
}

CN3TextureTest::~CN3TextureTest()
{
    Release();
}

void CN3TextureTest::Release()
{
    m_pVertexBuffer.Reset();
    m_pIndexBuffer.Reset();
    m_pTexture.reset();
    m_pMaterial.reset();
    
    CN3Base::Release();
}

bool CN3TextureTest::Init()
{
    Release();
    
    if(!CreateGeometry())
        return false;
        
    if(!LoadTexture("test.dds"))
        return false;
        
    if(!CreateMaterial())
        return false;
        
    return true;
}

bool CN3TextureTest::CreateGeometry()
{
    Vertex vertices[] = {
        { XMFLOAT3(-1.0f, -1.0f, 0.0f), XMFLOAT3(0.0f, 0.0f, -1.0f), XMFLOAT2(0.0f, 1.0f) },
        { XMFLOAT3(-1.0f,  1.0f, 0.0f), XMFLOAT3(0.0f, 0.0f, -1.0f), XMFLOAT2(0.0f, 0.0f) },
        { XMFLOAT3( 1.0f,  1.0f, 0.0f), XMFLOAT3(0.0f, 0.0f, -1.0f), XMFLOAT2(1.0f, 0.0f) },
        { XMFLOAT3( 1.0f, -1.0f, 0.0f), XMFLOAT3(0.0f, 0.0f, -1.0f), XMFLOAT2(1.0f, 1.0f) }
    };
    
    D3D11_BUFFER_DESC vbDesc = {};
    vbDesc.Usage = D3D11_USAGE_DEFAULT;
    vbDesc.ByteWidth = sizeof(vertices);
    vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    
    D3D11_SUBRESOURCE_DATA vbData = {};
    vbData.pSysMem = vertices;
    
    HRESULT hr = s_pd3dDevice->CreateBuffer(&vbDesc, &vbData, &m_pVertexBuffer);
    if(FAILED(hr))
    {
        CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error, "Failed to create vertex buffer");
        return false;
    }
    
    uint16_t indices[] = {
        0, 1, 2,
        0, 2, 3
    };
    
    D3D11_BUFFER_DESC ibDesc = {};
    ibDesc.Usage = D3D11_USAGE_DEFAULT;
    ibDesc.ByteWidth = sizeof(indices);
    ibDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    
    D3D11_SUBRESOURCE_DATA ibData = {};
    ibData.pSysMem = indices;
    
    hr = s_pd3dDevice->CreateBuffer(&ibDesc, &ibData, &m_pIndexBuffer);
    if(FAILED(hr))
    {
        CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error, "Failed to create index buffer");
        return false;
    }
    
    return true;
}

bool CN3TextureTest::LoadTexture(const std::string& fileName)
{
    m_pTexture = std::make_unique<CN3Texture>();
    if(!m_pTexture->LoadFromFile(fileName))
    {
        CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error, "Failed to load texture");
        return false;
    }
    
    return true;
}

bool CN3TextureTest::CreateMaterial()
{
    m_pMaterial = std::make_unique<CN3Material>();
    if(!m_pMaterial->Init())
    {
        CN3DebugSystem::GetInstance()->LogAlert(CN3DebugSystem::Alert::Level::Error, "Failed to create material");
        return false;
    }
    
    m_pMaterial->SetDiffuse(XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f));
    m_pMaterial->SetSpecular(XMFLOAT4(0.5f, 0.5f, 0.5f, 1.0f));
    m_pMaterial->SetSpecularPower(32.0f);
    
    return true;
}

void CN3TextureTest::Render()
{
    if(!m_pVertexBuffer || !m_pIndexBuffer || !m_pTexture || !m_pMaterial)
        return;
        
    UINT stride = sizeof(Vertex);
    UINT offset = 0;
    s_pd3dDeviceContext->IASetVertexBuffers(0, 1, m_pVertexBuffer.GetAddressOf(), &stride, &offset);
    
    s_pd3dDeviceContext->IASetIndexBuffer(m_pIndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);
    
    s_pd3dDeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    
    m_pTexture->Bind(0);
    
    s_pd3dDeviceContext->DrawIndexed(6, 0, 0);
}
