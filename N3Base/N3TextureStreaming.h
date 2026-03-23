#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <atomic>
#include <unordered_map>

using namespace DirectX;
using Microsoft::WRL::ComPtr;

class CN3Texture;

struct TextureRequest
{
    std::string Filename;
    int Priority;
    bool IsMipmap;
    int TargetMip;
    
    bool operator<(const TextureRequest& other) const
    {
        return Priority < other.Priority;
    }
};

struct TexturePoolEntry
{
    CN3Texture* Texture;
    float LastUsedTime;
    int RefCount;
    bool IsLoading;
};

class CN3TextureStreaming : public CN3Base
{
public:
    CN3TextureStreaming();
    virtual ~CN3TextureStreaming();
    
    void Release();
    bool Create(size_t maxMemoryMB = 512);
    void Update(float deltaTime);
    
    CN3Texture* RequestTexture(const std::string& filename, int priority = 0, bool generateMips = true);
    void ReleaseTexture(CN3Texture* pTexture);
    void PreloadTexture(const std::string& filename, int priority = 0);
    
    void SetMaxMemory(size_t maxMemoryMB);
    void SetTargetMemory(size_t targetMemoryMB);
    void SetMinMipLevel(int level);
    
    size_t GetCurrentMemoryUsage() const { return m_CurrentMemoryUsage; }
    size_t GetPeakMemoryUsage() const { return m_PeakMemoryUsage; }
    int GetLoadedTextureCount() const { return (int)m_TexturePool.size(); }
    int GetPendingRequestCount() const { return (int)m_PendingRequests.size(); }
    
protected:
    void ProcessRequests();
    void UpdateTexturePool(float deltaTime);
    bool LoadTexture(const TextureRequest& request, TexturePoolEntry& entry);
    void UnloadTexture(TexturePoolEntry& entry);
    size_t CalculateTextureMemory(const CN3Texture* pTexture) const;
    void TrimMemory(size_t targetSize);
    
protected:
    size_t m_MaxMemory;
    size_t m_TargetMemory;
    size_t m_CurrentMemoryUsage;
    size_t m_PeakMemoryUsage;
    
    std::unordered_map<std::string, TexturePoolEntry> m_TexturePool;
    std::priority_queue<TextureRequest> m_PendingRequests;
    std::mutex m_PoolMutex;
    std::mutex m_RequestMutex;
    
    std::thread m_WorkerThread;
    std::atomic<bool> m_IsRunning;
    
    int m_MinMipLevel;
    float m_UnloadTime;
    int m_MaxPendingRequests;
    
    int m_LoadedThisFrame;
    int m_UnloadedThisFrame;
    float m_LoadTime;
};
