#pragma once

#include "N3Base.h"
#include <d3d11.h>
#include <wrl/client.h>
#include <string>
#include <vector>
#include <unordered_map>
#include <chrono>
#include <memory>

using Microsoft::WRL::ComPtr;

enum class QueryType
{
    Timestamp,
    Pipeline,
    Occlusion,
    Statistics
};

struct GPUTimingData
{
    std::string Name;
    float Time;
    float MinTime;
    float MaxTime;
    float AverageTime;
    int SampleCount;
};

struct PipelineStats
{
    UINT64 InputAssemblerVertices;
    UINT64 InputAssemblerPrimitives;
    UINT64 VertexShaderInvocations;
    UINT64 GeometryShaderInvocations;
    UINT64 GeometryShaderPrimitives;
    UINT64 PixelShaderInvocations;
    UINT64 HullShaderInvocations;
    UINT64 DomainShaderInvocations;
    UINT64 ComputeShaderInvocations;
};

struct MemoryStats
{
    size_t TotalPhysicalMemory;
    size_t UsedPhysicalMemory;
    size_t TotalVirtualMemory;
    size_t UsedVirtualMemory;
    size_t TotalVideoMemory;
    size_t UsedVideoMemory;
    size_t TextureMemory;
    size_t VertexBufferMemory;
    size_t IndexBufferMemory;
    size_t ConstantBufferMemory;
};

struct FrameStats
{
    float FrameTime;
    float CPUTime;
    float GPUTime;
    float GameLogicTime;
    float RenderTime;
    float ParticleTime;
    float PhysicsTime;
    float AnimationTime;
    int DrawCalls;
    int TriangleCount;
    int ParticleCount;
    int ShadowCascades;
    int VisibleObjects;
    int CulledObjects;
};

class CN3PerformanceProfiler : public CN3Base
{
public:
    CN3PerformanceProfiler();
    virtual ~CN3PerformanceProfiler();
    
    void Release();
    bool Create();
    void Update();
    
    void BeginGPUTiming(const std::string& name);
    void EndGPUTiming(const std::string& name);
    const std::vector<GPUTimingData>& GetGPUTimings() const { return m_GPUTimings; }
    
    void BeginPipelineStats(const std::string& name);
    void EndPipelineStats(const std::string& name);
    const PipelineStats& GetPipelineStats() const { return m_PipelineStats; }
    
    void UpdateMemoryStats();
    const MemoryStats& GetMemoryStats() const { return m_MemoryStats; }
    void TrackAllocation(size_t size, const std::string& category);
    void TrackDeallocation(size_t size, const std::string& category);
    
    void BeginFrame();
    void EndFrame();
    const FrameStats& GetFrameStats() const { return m_FrameStats; }
    void SetFrameStats(const std::string& category, float time);
    
    void BeginCPUProfile(const std::string& name);
    void EndCPUProfile(const std::string& name);
    float GetCPUTime(const std::string& name) const;
    
    void TrackResource(ID3D11Resource* resource, size_t size, const std::string& category);
    void UntrackResource(ID3D11Resource* resource);
    
    void GenerateReport(const std::string& filename);
    void ExportCSV(const std::string& filename);
    void ResetStats();
    
protected:
    struct GPUQuery
    {
        ComPtr<ID3D11Query> StartQuery;
        ComPtr<ID3D11Query> EndQuery;
        ComPtr<ID3D11Query> DisjointQuery;
        bool Active;
        UINT64 StartTime;
        UINT64 EndTime;
    };
    
    struct CPUProfile
    {
        std::chrono::high_resolution_clock::time_point StartTime;
        float Duration;
        int CallCount;
        bool Active;
    };
    
    struct ResourceTracker
    {
        size_t Size;
        std::string Category;
    };
    
    bool CreateQueries();
    void ProcessGPUTimings();
    void UpdateFrameStats();
    void CalculateAverages();
    
protected:
    std::unordered_map<std::string, GPUQuery> m_TimingQueries;
    std::unordered_map<std::string, ComPtr<ID3D11Query>> m_PipelineQueries;
    std::unordered_map<std::string, ComPtr<ID3D11Query>> m_OcclusionQueries;
    
    std::vector<GPUTimingData> m_GPUTimings;
    PipelineStats m_PipelineStats;
    MemoryStats m_MemoryStats;
    FrameStats m_FrameStats;
    
    std::unordered_map<std::string, CPUProfile> m_CPUProfiles;
    
    std::unordered_map<ID3D11Resource*, ResourceTrackerEntry> m_ResourceTrackerMap;
    std::unordered_map<std::string, size_t> m_CategorySizeMap;
    
    std::chrono::high_resolution_clock::time_point m_FrameStart;
    float m_FrameAccumulator;
    int m_FrameCount;
    
    UINT64 m_QueryFrequency;
    
    static const int MAX_HISTORY = 60;
    std::vector<FrameStats> m_FrameHistory;
};
