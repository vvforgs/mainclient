#include "StdAfxBase.h"
#include "N3ResourcePool.h"

template<typename T>
CN3ResourcePool<T>::CN3ResourcePool(size_t maxSize)
    : m_MaxSize(maxSize)
    , m_CurrentSize(0)
    , m_PeakSize(0)
    , m_DefragThreshold(0.3f)
    , m_UnloadTime(30.0f)
    , m_AllocCount(0)
    , m_FreeCount(0)
    , m_LastDefragTime(0.0f)
{
}

template<typename T>
CN3ResourcePool<T>::~CN3ResourcePool()
{
    for (auto& block : m_Blocks)
    {
        if (block.Data)
            free(block.Data);
    }
    m_Blocks.clear();
    
    m_Resources.clear();
}

template<typename T>
T* CN3ResourcePool<T>::AcquireResource(const void* data, size_t size)
{
    std::lock_guard<std::mutex> lock(m_PoolMutex);
    
    if (m_CurrentSize + size > m_MaxSize)
    {
        Trim(m_CurrentSize + size);
    }
    
    MemoryBlock block;
    if (!AllocateBlock(size, block))
        return nullptr;
        
    ComPtr<T> resource;
    if (!CreateResource(data, size, resource))
    {
        FreeBlock(block);
        return nullptr;
    }
    
    PoolEntry<T> entry;
    entry.Resource = resource;
    entry.LastUsedTime = CN3Base::TimeGet();
    entry.RefCount = 1;
    entry.Size = size;
    entry.IsDefragTarget = false;
    
    m_Resources[resource.Get()] = entry;
    m_AllocCount++;
    
    return resource.Get();
}

template<typename T>
void CN3ResourcePool<T>::ReleaseResource(T* resource)
{
    if (!resource)
        return;
        
    std::lock_guard<std::mutex> lock(m_PoolMutex);
    
    auto it = m_Resources.find(resource);
    if (it != m_Resources.end())
    {
        if (--it->second.RefCount <= 0)
        {
            m_CurrentSize -= it->second.Size;
            m_Resources.erase(it);
            m_FreeCount++;
        }
    }
}

template<typename T>
void CN3ResourcePool<T>::Update(float deltaTime)
{
    std::lock_guard<std::mutex> lock(m_PoolMutex);
    
    float currentTime = CN3Base::TimeGet();
    
    for (auto it = m_Resources.begin(); it != m_Resources.end();)
    {
        if (it->second.RefCount <= 0 && (currentTime - it->second.LastUsedTime) > m_UnloadTime)
        {
            m_CurrentSize -= it->second.Size;
            it = m_Resources.erase(it);
            m_FreeCount++;
        }
        else
        {
            ++it;
        }
    }
    
    if (GetFragmentation() > m_DefragThreshold && (currentTime - m_LastDefragTime) > 5.0f)
    {
        Defragment();
        m_LastDefragTime = currentTime;
    }
}

template<typename T>
void CN3ResourcePool<T>::Defragment()
{
    std::lock_guard<std::mutex> lock(m_PoolMutex);
    
    for (auto& pair : m_Resources)
    {
        if (pair.second.RefCount <= 0)
        {
            pair.second.IsDefragTarget = true;
        }
    }
    
    CompactBlocks();
    
    for (auto& pair : m_Resources)
    {
        pair.second.IsDefragTarget = false;
    }
}

template<typename T>
void CN3ResourcePool<T>::Trim(size_t targetSize)
{
    std::lock_guard<std::mutex> lock(m_PoolMutex);
    
    if (m_CurrentSize <= targetSize)
        return;
        
    std::vector<std::pair<T*, float>> sortedResources;
    for (const auto& pair : m_Resources)
    {
        if (pair.second.RefCount <= 0)
        {
            sortedResources.push_back(std::make_pair(pair.first, pair.second.LastUsedTime));
        }
    }
    
    std::sort(sortedResources.begin(), sortedResources.end(),
              [](const auto& a, const auto& b) { return a.second < b.second; });
              
    for (const auto& pair : sortedResources)
    {
        if (m_CurrentSize <= targetSize)
            break;
            
        auto it = m_Resources.find(pair.first);
        if (it != m_Resources.end())
        {
            m_CurrentSize -= it->second.Size;
            m_Resources.erase(it);
            m_FreeCount++;
        }
    }
}

template<typename T>
float CN3ResourcePool<T>::GetFragmentation() const
{
    if (m_CurrentSize == 0)
        return 0.0f;
        
    size_t fragmentedSize = 0;
    for (const auto& block : m_Blocks)
    {
        if (block.IsFree)
            fragmentedSize += block.Size;
    }
    
    return (float)fragmentedSize / m_CurrentSize;
}

template<typename T>
bool CN3ResourcePool<T>::AllocateBlock(size_t size, MemoryBlock& block)
{
    for (auto& existingBlock : m_Blocks)
    {
        if (existingBlock.IsFree && existingBlock.Size >= size)
        {
            block = existingBlock;
            existingBlock.IsFree = false;
            m_CurrentSize += size;
            m_PeakSize = std::max(m_PeakSize, m_CurrentSize);
            return true;
        }
    }
    
    void* data = malloc(size);
    if (!data)
        return false;
        
    block.Data = data;
    block.Size = size;
    block.Offset = m_CurrentSize;
    block.IsFree = false;
    
    m_Blocks.push_back(block);
    m_CurrentSize += size;
    m_PeakSize = std::max(m_PeakSize, m_CurrentSize);
    
    return true;
}

template<typename T>
void CN3ResourcePool<T>::FreeBlock(const MemoryBlock& block)
{
    for (auto& existingBlock : m_Blocks)
    {
        if (existingBlock.Data == block.Data)
        {
            existingBlock.IsFree = true;
            m_CurrentSize -= block.Size;
            return;
        }
    }
}

template<typename T>
void CN3ResourcePool<T>::CompactBlocks()
{
    std::sort(m_Blocks.begin(), m_Blocks.end(),
              [](const auto& a, const auto& b) { return a.Offset < b.Offset; });
              
    for (size_t i = 0; i < m_Blocks.size() - 1; ++i)
    {
        if (m_Blocks[i].IsFree && m_Blocks[i + 1].IsFree)
        {
            m_Blocks[i].Size += m_Blocks[i + 1].Size;
            m_Blocks.erase(m_Blocks.begin() + i + 1);
            --i;
        }
    }
}

CN3ResourceManager::CN3ResourceManager()
    : m_TotalAllocated(0)
    , m_PeakAllocated(0)
    , m_AllocationCount(0)
    , m_DeallocationCount(0)
{
}

CN3ResourceManager::~CN3ResourceManager()
{
    Release();
}

void CN3ResourceManager::Release()
{
    m_BufferPool = CN3ResourcePool<ID3D11Buffer>();
    m_TexturePool = CN3ResourcePool<ID3D11Texture2D>();
    
    m_Allocations.clear();
    
    m_TotalAllocated = 0;
    m_PeakAllocated = 0;
    m_AllocationCount = 0;
    m_DeallocationCount = 0;
    
    CN3Base::Release();
}

bool CN3ResourceManager::Create()
{
    m_BufferPool = CN3ResourcePool<ID3D11Buffer>(256 * 1024 * 1024);
    m_TexturePool = CN3ResourcePool<ID3D11Texture2D>(512 * 1024 * 1024);
    
    return true;
}

void CN3ResourceManager::Update(float deltaTime)
{
    m_BufferPool.Update(deltaTime);
    m_TexturePool.Update(deltaTime);
}

void CN3ResourceManager::SetMemoryBudget(size_t bufferBudget, size_t textureBudget)
{
    m_BufferPool.SetMaxSize(bufferBudget);
    m_TexturePool.SetMaxSize(textureBudget);
}

void CN3ResourceManager::TrimMemory(size_t targetSize)
{
    size_t currentTotal = m_BufferPool.GetCurrentSize() + m_TexturePool.GetCurrentSize();
    if (currentTotal <= targetSize)
        return;
        
    float ratio = (float)targetSize / currentTotal;
    m_BufferPool.Trim((size_t)(m_BufferPool.GetCurrentSize() * ratio));
    m_TexturePool.Trim((size_t)(m_TexturePool.GetCurrentSize() * ratio));
}

void CN3ResourceManager::DefragmentMemory()
{
    m_BufferPool.Defragment();
    m_TexturePool.Defragment();
}

void CN3ResourceManager::TrackAllocation(size_t size, const char* type)
{
    std::lock_guard<std::mutex> lock(m_TrackingMutex);
    
    AllocationInfo info;
    info.Size = size;
    info.Type = type;
    info.Time = CN3Base::TimeGet();
    
    m_Allocations.push_back(info);
    
    m_TotalAllocated += size;
    m_PeakAllocated = std::max(m_PeakAllocated, m_TotalAllocated);
    m_AllocationCount++;
}

void CN3ResourceManager::TrackDeallocation(size_t size, const char* type)
{
    std::lock_guard<std::mutex> lock(m_TrackingMutex);
    
    m_TotalAllocated -= size;
    m_DeallocationCount++;
}

CN3ResourceManager::MemoryStats CN3ResourceManager::GetMemoryStats() const
{
    MemoryStats stats;
    stats.TotalAllocated = m_TotalAllocated;
    stats.PeakAllocated = m_PeakAllocated;
    stats.BufferMemory = m_BufferPool.GetCurrentSize();
    stats.TextureMemory = m_TexturePool.GetCurrentSize();
    stats.Fragmentation = (m_BufferPool.GetFragmentation() + m_TexturePool.GetFragmentation()) / 2.0f;
    stats.AllocationCount = m_AllocationCount;
    stats.DeallocationCount = m_DeallocationCount;
    
    return stats;
}
