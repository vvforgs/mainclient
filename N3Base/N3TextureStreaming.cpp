#include "StdAfxBase.h"
#include "N3TextureStreaming.h"
#include "N3Texture.h"

CN3TextureStreaming::CN3TextureStreaming()
{
    m_MaxMemory = 512 * 1024 * 1024;
    m_TargetMemory = m_MaxMemory * 9 / 10;
    m_CurrentMemoryUsage = 0;
    m_PeakMemoryUsage = 0;
    
    m_MinMipLevel = 0;
    m_UnloadTime = 5.0f;
    m_MaxPendingRequests = 64;
    
    m_LoadedThisFrame = 0;
    m_UnloadedThisFrame = 0;
    m_LoadTime = 0.0f;
    
    m_IsRunning = false;
}

CN3TextureStreaming::~CN3TextureStreaming()
{
    Release();
}

void CN3TextureStreaming::Release()
{
    m_IsRunning = false;
    if (m_WorkerThread.joinable())
        m_WorkerThread.join();
    
    for (auto& pair : m_TexturePool)
    {
        if (pair.second.Texture)
            delete pair.second.Texture;
    }
    
    m_TexturePool.clear();
    
    while (!m_PendingRequests.empty())
        m_PendingRequests.pop();
    
    m_CurrentMemoryUsage = 0;
    m_PeakMemoryUsage = 0;
    
    CN3Base::Release();
}

bool CN3TextureStreaming::Create(size_t maxMemoryMB)
{
    m_MaxMemory = maxMemoryMB * 1024 * 1024;
    m_TargetMemory = m_MaxMemory * 9 / 10;
    
    m_IsRunning = true;
    m_WorkerThread = std::thread(&CN3TextureStreaming::ProcessRequests, this);
    
    return true;
}

void CN3TextureStreaming::Update(float deltaTime)
{
    m_LoadedThisFrame = 0;
    m_UnloadedThisFrame = 0;
    m_LoadTime = 0.0f;
    
    UpdateTexturePool(deltaTime);
    
    if (m_CurrentMemoryUsage > m_TargetMemory)
        TrimMemory(m_TargetMemory);
}

CN3Texture* CN3TextureStreaming::RequestTexture(const std::string& filename, int priority, bool generateMips)
{
    std::lock_guard<std::mutex> lock(m_PoolMutex);
    
    auto it = m_TexturePool.find(filename);
    if (it != m_TexturePool.end())
    {
        it->second.LastUsedTime = CN3Base::TimeGet();
        it->second.RefCount++;
        return it->second.Texture;
    }
    
    TextureRequest request;
    request.Filename = filename;
    request.Priority = priority;
    request.IsMipmap = generateMips;
    request.TargetMip = m_MinMipLevel;
    
    TexturePoolEntry entry;
    entry.Texture = new CN3Texture;
    entry.LastUsedTime = CN3Base::TimeGet();
    entry.RefCount = 1;
    entry.IsLoading = true;
    
    m_TexturePool[filename] = entry;
    
    {
        std::lock_guard<std::mutex> requestLock(m_RequestMutex);
        m_PendingRequests.push(request);
    }
    
    return entry.Texture;
}

void CN3TextureStreaming::ReleaseTexture(CN3Texture* pTexture)
{
    if (!pTexture) return;
    
    std::lock_guard<std::mutex> lock(m_PoolMutex);
    
    for (auto& pair : m_TexturePool)
    {
        if (pair.second.Texture == pTexture)
        {
            pair.second.RefCount--;
            if (pair.second.RefCount <= 0)
                pair.second.LastUsedTime = CN3Base::TimeGet();
            return;
        }
    }
}

void CN3TextureStreaming::PreloadTexture(const std::string& filename, int priority)
{
    TextureRequest request;
    request.Filename = filename;
    request.Priority = priority;
    request.IsMipmap = true;
    request.TargetMip = m_MinMipLevel;
    
    std::lock_guard<std::mutex> lock(m_RequestMutex);
    m_PendingRequests.push(request);
}

void CN3TextureStreaming::ProcessRequests()
{
    while (m_IsRunning)
    {
        TextureRequest request;
        
        {
            std::lock_guard<std::mutex> lock(m_RequestMutex);
            if (m_PendingRequests.empty())
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
                continue;
            }
            
            request = m_PendingRequests.top();
            m_PendingRequests.pop();
        }
        
        {
            std::lock_guard<std::mutex> lock(m_PoolMutex);
            
            auto it = m_TexturePool.find(request.Filename);
            if (it != m_TexturePool.end() && it->second.IsLoading)
            {
                float startTime = CN3Base::TimeGet();
                
                if (LoadTexture(request, it->second))
                {
                    m_LoadedThisFrame++;
                    m_LoadTime += CN3Base::TimeGet() - startTime;
                }
                
                it->second.IsLoading = false;
            }
        }
    }
}

void CN3TextureStreaming::UpdateTexturePool(float deltaTime)
{
    std::lock_guard<std::mutex> lock(m_PoolMutex);
    
    float currentTime = CN3Base::TimeGet();
    
    for (auto it = m_TexturePool.begin(); it != m_TexturePool.end();)
    {
        if (it->second.RefCount <= 0 && 
            (currentTime - it->second.LastUsedTime) > m_UnloadTime)
        {
            UnloadTexture(it->second);
            it = m_TexturePool.erase(it);
            m_UnloadedThisFrame++;
        }
        else
        {
            ++it;
        }
    }
}

bool CN3TextureStreaming::LoadTexture(const TextureRequest& request, TexturePoolEntry& entry)
{
    if (!entry.Texture) return false;
    
    size_t requiredMemory = 0;
    if (entry.Texture->LoadFromFile(request.Filename.c_str()))
    {
        requiredMemory = CalculateTextureMemory(entry.Texture);
        
        if (m_CurrentMemoryUsage + requiredMemory > m_MaxMemory)
        {
            TrimMemory(m_CurrentMemoryUsage + requiredMemory);
            
            if (m_CurrentMemoryUsage + requiredMemory > m_MaxMemory)
            {
                entry.Texture->Release();
                return false;
            }
        }
        
        m_CurrentMemoryUsage += requiredMemory;
        m_PeakMemoryUsage = max(m_PeakMemoryUsage, m_CurrentMemoryUsage);
        
        return true;
    }
    
    return false;
}

void CN3TextureStreaming::UnloadTexture(TexturePoolEntry& entry)
{
    if (!entry.Texture) return;
    
    m_CurrentMemoryUsage -= CalculateTextureMemory(entry.Texture);
    
    delete entry.Texture;
    entry.Texture = NULL;
}

size_t CN3TextureStreaming::CalculateTextureMemory(const CN3Texture* pTexture) const
{
    if (!pTexture) return 0;
    
    D3D11_TEXTURE2D_DESC desc;
    if (pTexture->Get())
    {
        pTexture->Get()->GetDesc(&desc);
        
        size_t bytesPerPixel = 0;
        switch (desc.Format)
        {
            case DXGI_FORMAT_R8G8B8A8_UNORM:
            case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
                bytesPerPixel = 4;
                break;
            case DXGI_FORMAT_B8G8R8A8_UNORM:
            case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
                bytesPerPixel = 4;
                break;
            case DXGI_FORMAT_BC1_UNORM:
            case DXGI_FORMAT_BC1_UNORM_SRGB:
                bytesPerPixel = 1;
                break;
            case DXGI_FORMAT_BC3_UNORM:
            case DXGI_FORMAT_BC3_UNORM_SRGB:
                bytesPerPixel = 2;
                break;
            default:
                bytesPerPixel = 4;
        }
        
        size_t totalSize = 0;
        size_t width = desc.Width;
        size_t height = desc.Height;
        
        for (UINT i = 0; i < desc.MipLevels; i++)
        {
            totalSize += (width * height * bytesPerPixel);
            width = max(1, width / 2);
            height = max(1, height / 2);
        }
        
        return totalSize;
    }
    
    return 0;
}

void CN3TextureStreaming::TrimMemory(size_t targetSize)
{
    std::lock_guard<std::mutex> lock(m_PoolMutex);
    
    std::vector<std::pair<float, std::string>> sortedTextures;
    for (const auto& pair : m_TexturePool)
    {
        if (pair.second.RefCount <= 0)
            sortedTextures.push_back(std::make_pair(pair.second.LastUsedTime, pair.first));
    }
    
    std::sort(sortedTextures.begin(), sortedTextures.end());
    
    for (const auto& pair : sortedTextures)
    {
        if (m_CurrentMemoryUsage <= targetSize)
            break;
            
        auto it = m_TexturePool.find(pair.second);
        if (it != m_TexturePool.end() && it->second.RefCount <= 0)
        {
            UnloadTexture(it->second);
            m_TexturePool.erase(it);
            m_UnloadedThisFrame++;
        }
    }
}

void CN3TextureStreaming::SetMaxMemory(size_t maxMemoryMB)
{
    m_MaxMemory = maxMemoryMB * 1024 * 1024;
    m_TargetMemory = m_MaxMemory * 9 / 10;
}

void CN3TextureStreaming::SetTargetMemory(size_t targetMemoryMB)
{
    m_TargetMemory = min(targetMemoryMB * 1024 * 1024, m_MaxMemory);
}

void CN3TextureStreaming::SetMinMipLevel(int level)
{
    m_MinMipLevel = max(0, level);
}
