#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <wrl/client.h>
#include <vector>
#include <queue>
#include <unordered_map>
#include <mutex>

using Microsoft::WRL::ComPtr;

struct MemoryBlock
{
    void* Data;
    size_t Size;
    size_t Offset;
    bool IsFree;
};

template<typename T>
struct PoolEntry
{
    ComPtr<T> Resource;
    float LastUsedTime;
    int RefCount;
    size_t Size;
    bool IsDefragTarget;
};

template<typename T>
class CN3ResourcePool
{
public:
    CN3ResourcePool(size_t maxSize = 64 * 1024 * 1024);
    virtual ~CN3ResourcePool();
    
    T* AcquireResource(const void* data, size_t size);
    void ReleaseResource(T* resource);
    
    void Update(float deltaTime);
    void Defragment();
    void Trim(size_t targetSize);
    
    void SetMaxSize(size_t size) { m_MaxSize = size; }
    void SetDefragThreshold(float threshold) { m_DefragThreshold = threshold; }
    void SetUnloadTime(float seconds) { m_UnloadTime = seconds; }
    
    size_t GetCurrentSize() const { return m_CurrentSize; }
    size_t GetPeakSize() const { return m_PeakSize; }
    int GetResourceCount() const { return (int)m_Resources.size(); }
    float GetFragmentation() const;
    
protected:
    bool AllocateBlock(size_t size, MemoryBlock& block);
    void FreeBlock(const MemoryBlock& block);
    void CompactBlocks();
    bool CreateResource(const void* data, size_t size, ComPtr<T>& resource);
    
protected:
    std::vector<MemoryBlock> m_Blocks;
    size_t m_MaxSize;
    size_t m_CurrentSize;
    size_t m_PeakSize;
    
    std::unordered_map<T*, PoolEntry<T>> m_Resources;
    std::mutex m_PoolMutex;
    
    float m_DefragThreshold;
    float m_UnloadTime;
    
    int m_AllocCount;
    int m_FreeCount;
    float m_LastDefragTime;
};

class CN3ResourceManager : public CN3Base
{
public:
    CN3ResourceManager();
    virtual ~CN3ResourceManager();
    
    void Release();
    bool Create();
    void Update(float deltaTime);
    
    CN3ResourcePool<ID3D11Buffer>& GetBufferPool() { return m_BufferPool; }
    CN3ResourcePool<ID3D11Texture2D>& GetTexturePool() { return m_TexturePool; }
    
    void SetMemoryBudget(size_t bufferBudget, size_t textureBudget);
    void TrimMemory(size_t targetSize);
    void DefragmentMemory();
    
    void TrackAllocation(size_t size, const char* type);
    void TrackDeallocation(size_t size, const char* type);
    
    struct MemoryStats
    {
        size_t TotalAllocated;
        size_t PeakAllocated;
        size_t BufferMemory;
        size_t TextureMemory;
        float Fragmentation;
        int AllocationCount;
        int DeallocationCount;
    };
    
    MemoryStats GetMemoryStats() const;
    
protected:
    CN3ResourcePool<ID3D11Buffer> m_BufferPool;
    CN3ResourcePool<ID3D11Texture2D> m_TexturePool;
    
    struct AllocationInfo
    {
        size_t Size;
        const char* Type;
        float Time;
    };
    
    std::vector<AllocationInfo> m_Allocations;
    std::mutex m_TrackingMutex;
    
    size_t m_TotalAllocated;
    size_t m_PeakAllocated;
    int m_AllocationCount;
    int m_DeallocationCount;
};
