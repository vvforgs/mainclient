#include "StdAfxBase.h"
#include "N3PerformanceProfiler.h"
#include <fstream>
#include <algorithm>
#include <psapi.h>

CN3PerformanceProfiler::CN3PerformanceProfiler()
    : m_FrameAccumulator(0.0f)
    , m_FrameCount(0)
    , m_QueryFrequency(0)
{
    m_FrameHistory.reserve(MAX_HISTORY);
}

CN3PerformanceProfiler::~CN3PerformanceProfiler()
{
    Release();
}

void CN3PerformanceProfiler::Release()
{
    m_TimingQueries.clear();
    m_PipelineQueries.clear();
    m_OcclusionQueries.clear();
    m_GPUTimings.clear();
    m_CPUProfiles.clear();
    m_ResourceTracker.clear();
    m_CategorySizes.clear();
    m_FrameHistory.clear();
    
    CN3Base::Release();
}

bool CN3PerformanceProfiler::Create()
{
    if (!CreateQueries())
        return false;
        
    ComPtr<ID3D11Query> freqQuery;
    D3D11_QUERY_DESC queryDesc = {};
    queryDesc.Query = D3D11_QUERY_TIMESTAMP_DISJOINT;
    
    HRESULT hr = CN3Base::s_lpD3DDev->CreateQuery(&queryDesc, freqQuery.GetAddressOf());
    if (SUCCEEDED(hr))
    {
        CN3Base::s_lpD3DDevContext->Begin(freqQuery.Get());
        CN3Base::s_lpD3DDevContext->End(freqQuery.Get());
        
        D3D11_QUERY_DATA_TIMESTAMP_DISJOINT freqData;
        while (CN3Base::s_lpD3DDevContext->GetData(freqQuery.Get(), &freqData,
                sizeof(freqData), 0) == S_FALSE)
        {
            Sleep(1);
        }
        
        m_QueryFrequency = freqData.Frequency;
    }
    
    return true;
}

void CN3PerformanceProfiler::Update()
{
    ProcessGPUTimings();
    UpdateFrameStats();
    UpdateMemoryStats();
    CalculateAverages();
}

void CN3PerformanceProfiler::BeginGPUTiming(const std::string& name)
{
    auto& query = m_TimingQueries[name];
    
    if (!query.StartQuery)
    {
        D3D11_QUERY_DESC queryDesc = {};
        queryDesc.Query = D3D11_QUERY_TIMESTAMP;
        CN3Base::s_lpD3DDev->CreateQuery(&queryDesc, query.StartQuery.GetAddressOf());
        CN3Base::s_lpD3DDev->CreateQuery(&queryDesc, query.EndQuery.GetAddressOf());
        
        queryDesc.Query = D3D11_QUERY_TIMESTAMP_DISJOINT;
        CN3Base::s_lpD3DDev->CreateQuery(&queryDesc, query.DisjointQuery.GetAddressOf());
    }
    
    CN3Base::s_lpD3DDevContext->Begin(query.DisjointQuery.Get());
    CN3Base::s_lpD3DDevContext->End(query.StartQuery.Get());
    query.Active = true;
}

void CN3PerformanceProfiler::EndGPUTiming(const std::string& name)
{
    auto it = m_TimingQueries.find(name);
    if (it != m_TimingQueries.end() && it->second.Active)
    {
        CN3Base::s_lpD3DDevContext->End(it->second.EndQuery.Get());
        CN3Base::s_lpD3DDevContext->End(it->second.DisjointQuery.Get());
        it->second.Active = false;
    }
}

void CN3PerformanceProfiler::BeginPipelineStats(const std::string& name)
{
    auto& query = m_PipelineQueries[name];
    
    if (!query)
    {
        D3D11_QUERY_DESC queryDesc = {};
        queryDesc.Query = D3D11_QUERY_PIPELINE_STATISTICS;
        CN3Base::s_lpD3DDev->CreateQuery(&queryDesc, query.GetAddressOf());
    }
    
    CN3Base::s_lpD3DDevContext->Begin(query.Get());
}

void CN3PerformanceProfiler::EndPipelineStats(const std::string& name)
{
    auto it = m_PipelineQueries.find(name);
    if (it != m_PipelineQueries.end())
    {
        CN3Base::s_lpD3DDevContext->End(it->second.Get());
        
        D3D11_QUERY_DATA_PIPELINE_STATISTICS stats;
        while (CN3Base::s_lpD3DDevContext->GetData(it->second.Get(), &stats,
                sizeof(stats), 0) == S_FALSE)
        {
            Sleep(1);
        }
        
        m_PipelineStats.InputAssemblerVertices = stats.IAVertices;
        m_PipelineStats.InputAssemblerPrimitives = stats.IAPrimitives;
        m_PipelineStats.VertexShaderInvocations = stats.VSInvocations;
        m_PipelineStats.GeometryShaderInvocations = stats.GSInvocations;
        m_PipelineStats.GeometryShaderPrimitives = stats.GSPrimitives;
        m_PipelineStats.PixelShaderInvocations = stats.PSInvocations;
        m_PipelineStats.HullShaderInvocations = stats.HSInvocations;
        m_PipelineStats.DomainShaderInvocations = stats.DSInvocations;
        m_PipelineStats.ComputeShaderInvocations = stats.CSInvocations;
    }
}

void CN3PerformanceProfiler::UpdateMemoryStats()
{
    PROCESS_MEMORY_COUNTERS_EX pmc;
    if (GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS*)&pmc,
                            sizeof(pmc)))
    {
        m_MemoryStats.UsedPhysicalMemory = pmc.WorkingSetSize;
        m_MemoryStats.UsedVirtualMemory = pmc.PrivateUsage;
    }
    
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(MEMORYSTATUSEX);
    if (GlobalMemoryStatusEx(&memInfo))
    {
        m_MemoryStats.TotalPhysicalMemory = memInfo.ullTotalPhys;
        m_MemoryStats.TotalVirtualMemory = memInfo.ullTotalVirtual;
    }
    
    m_MemoryStats.TextureMemory = m_CategorySizeMap["Texture"];
    m_MemoryStats.VertexBufferMemory = m_CategorySizeMap["VertexBuffer"];
    m_MemoryStats.IndexBufferMemory = m_CategorySizeMap["IndexBuffer"];
    m_MemoryStats.ConstantBufferMemory = m_CategorySizeMap["ConstantBuffer"];
    m_MemoryStats.UsedVideoMemory = m_MemoryStats.TextureMemory +
                                   m_MemoryStats.VertexBufferMemory +
                                   m_MemoryStats.IndexBufferMemory +
                                   m_MemoryStats.ConstantBufferMemory;
}

void CN3PerformanceProfiler::TrackAllocation(size_t size, const std::string& category)
{
    m_CategorySizeMap[category] += size;
}

void CN3PerformanceProfiler::TrackDeallocation(size_t size, const std::string& category)
{
    m_CategorySizeMap[category] -= size;
}

void CN3PerformanceProfiler::BeginFrame()
{
    m_FrameStart = std::chrono::high_resolution_clock::now();
    m_FrameStats = {};
}

void CN3PerformanceProfiler::EndFrame()
{
    auto frameEnd = std::chrono::high_resolution_clock::now();
    std::chrono::duration<float> frameDuration = frameEnd - m_FrameStart;
    m_FrameStats.FrameTime = frameDuration.count();
    
    m_FrameHistory.push_back(m_FrameStats);
    if (m_FrameHistory.size() > MAX_HISTORY)
    {
        m_FrameHistory.erase(m_FrameHistory.begin());
    }
    
    m_FrameAccumulator += m_FrameStats.FrameTime;
    m_FrameCount++;
    
    if (m_FrameCount >= MAX_HISTORY)
    {
        float averageFrameTime = m_FrameAccumulator / m_FrameCount;
        m_FrameAccumulator = 0.0f;
        m_FrameCount = 0;
    }
}

void CN3PerformanceProfiler::SetFrameStats(const std::string& category, float time)
{
    if (category == "GameLogic")
        m_FrameStats.GameLogicTime = time;
    else if (category == "Render")
        m_FrameStats.RenderTime = time;
    else if (category == "Particle")
        m_FrameStats.ParticleTime = time;
    else if (category == "Physics")
        m_FrameStats.PhysicsTime = time;
    else if (category == "Animation")
        m_FrameStats.AnimationTime = time;
}

void CN3PerformanceProfiler::BeginCPUProfile(const std::string& name)
{
    auto& profile = m_CPUProfiles[name];
    profile.StartTime = std::chrono::high_resolution_clock::now();
    profile.Active = true;
}

void CN3PerformanceProfiler::EndCPUProfile(const std::string& name)
{
    auto it = m_CPUProfiles.find(name);
    if (it != m_CPUProfiles.end() && it->second.Active)
    {
        auto endTime = std::chrono::high_resolution_clock::now();
        std::chrono::duration<float> duration = endTime - it->second.StartTime;
        it->second.Duration += duration.count();
        it->second.CallCount++;
        it->second.Active = false;
    }
}

float CN3PerformanceProfiler::GetCPUTime(const std::string& name) const
{
    auto it = m_CPUProfiles.find(name);
    if (it != m_CPUProfiles.end())
    {
        return it->second.Duration / it->second.CallCount;
    }
    return 0.0f;
}

void CN3PerformanceProfiler::TrackResource(ID3D11Resource* resource, size_t size, const std::string& category)
{
    if (resource)
    {
        m_ResourceTrackerMap[resource] = { size, category };
        TrackAllocation(size, category);
    }
}

void CN3PerformanceProfiler::UntrackResource(ID3D11Resource* resource)
{
    auto it = m_ResourceTrackerMap.find(resource);
    if (it != m_ResourceTrackerMap.end())
    {
        TrackDeallocation(it->second.Size, it->second.Category);
        m_ResourceTrackerMap.erase(it);
    }
}

void CN3PerformanceProfiler::GenerateReport(const std::string& filename)
{
    std::ofstream file(filename);
    if (!file.is_open())
        return;
        
    file << "Performance Report\n";
    file << "=================\n\n";
    
    file << "Frame Statistics:\n";
    file << "  Average Frame Time: " << m_FrameAccumulator / m_FrameCount * 1000.0f << "ms\n";
    file << "  FPS: " << 1.0f / (m_FrameAccumulator / m_FrameCount) << "\n";
    file << "  Draw Calls: " << m_FrameStats.DrawCalls << "\n";
    file << "  Triangle Count: " << m_FrameStats.TriangleCount << "\n";
    file << "  Visible Objects: " << m_FrameStats.VisibleObjects << "\n";
    file << "  Culled Objects: " << m_FrameStats.CulledObjects << "\n\n";
    
    file << "Memory Statistics:\n";
    file << "  Physical Memory: " << m_MemoryStats.UsedPhysicalMemory / 1024 / 1024 << "MB / "
         << m_MemoryStats.TotalPhysicalMemory / 1024 / 1024 << "MB\n";
    file << "  Virtual Memory: " << m_MemoryStats.UsedVirtualMemory / 1024 / 1024 << "MB / "
         << m_MemoryStats.TotalVirtualMemory / 1024 / 1024 << "MB\n";
    file << "  Video Memory: " << m_MemoryStats.UsedVideoMemory / 1024 / 1024 << "MB\n";
    file << "    Textures: " << m_MemoryStats.TextureMemory / 1024 / 1024 << "MB\n";
    file << "    Vertex Buffers: " << m_MemoryStats.VertexBufferMemory / 1024 / 1024 << "MB\n";
    file << "    Index Buffers: " << m_MemoryStats.IndexBufferMemory / 1024 / 1024 << "MB\n";
    file << "    Constant Buffers: " << m_MemoryStats.ConstantBufferMemory / 1024 / 1024 << "MB\n\n";
    
    file << "Pipeline Statistics:\n";
    file << "  VS Invocations: " << m_PipelineStats.VertexShaderInvocations << "\n";
    file << "  PS Invocations: " << m_PipelineStats.PixelShaderInvocations << "\n";
    file << "  GS Invocations: " << m_PipelineStats.GeometryShaderInvocations << "\n";
    file << "  HS Invocations: " << m_PipelineStats.HullShaderInvocations << "\n";
    file << "  DS Invocations: " << m_PipelineStats.DomainShaderInvocations << "\n";
    file << "  CS Invocations: " << m_PipelineStats.ComputeShaderInvocations << "\n\n";
    
    file << "CPU Profiles:\n";
    for (const auto& profile : m_CPUProfiles)
    {
        file << "  " << profile.first << ": "
             << profile.second.Duration / profile.second.CallCount * 1000.0f << "ms (avg) ["
             << profile.second.CallCount << " calls]\n";
    }
    
    file.close();
}

void CN3PerformanceProfiler::ExportCSV(const std::string& filename)
{
    std::ofstream file(filename);
    if (!file.is_open())
        return;
        
    file << "Frame,Time,FPS,DrawCalls,Triangles,VisibleObjects,CulledObjects,"
         << "PhysicalMemory,VirtualMemory,VideoMemory\n";
         
    for (size_t i = 0; i < m_FrameHistory.size(); i++)
    {
        const auto& frame = m_FrameHistory[i];
        file << i << ","
             << frame.FrameTime * 1000.0f << ","
             << 1.0f / frame.FrameTime << ","
             << frame.DrawCalls << ","
             << frame.TriangleCount << ","
             << frame.VisibleObjects << ","
             << frame.CulledObjects << ","
             << m_MemoryStats.UsedPhysicalMemory / 1024 / 1024 << ","
             << m_MemoryStats.UsedVirtualMemory / 1024 / 1024 << ","
             << m_MemoryStats.UsedVideoMemory / 1024 / 1024 << "\n";
    }
    
    file.close();
}

void CN3PerformanceProfiler::ResetStats()
{
    m_FrameStats = {};
    m_PipelineStats = {};
    m_GPUTimings.clear();
    m_CPUProfiles.clear();
    m_FrameHistory.clear();
    m_FrameAccumulator = 0.0f;
    m_FrameCount = 0;
}

bool CN3PerformanceProfiler::CreateQueries()
{
    const char* commonQueries[] = {
        "Frame", "Render", "Shadow", "Particle",
        "PostProcess", "UI", "Physics", "Animation"
    };
    
    for (const char* name : commonQueries)
    {
        auto& query = m_TimingQueries[name];
        
        D3D11_QUERY_DESC queryDesc = {};
        queryDesc.Query = D3D11_QUERY_TIMESTAMP;
        
        HRESULT hr = CN3Base::s_lpD3DDev->CreateQuery(&queryDesc,
                     query.StartQuery.GetAddressOf());
        if (FAILED(hr))
            return false;
            
        hr = CN3Base::s_lpD3DDev->CreateQuery(&queryDesc, query.EndQuery.GetAddressOf());
        if (FAILED(hr))
            return false;
            
        queryDesc.Query = D3D11_QUERY_TIMESTAMP_DISJOINT;
        hr = CN3Base::s_lpD3DDev->CreateQuery(&queryDesc, query.DisjointQuery.GetAddressOf());
        if (FAILED(hr))
            return false;
    }
    
    return true;
}

void CN3PerformanceProfiler::ProcessGPUTimings()
{
    for (auto& pair : m_TimingQueries)
    {
        if (!pair.second.Active)
        {
            D3D11_QUERY_DATA_TIMESTAMP_DISJOINT disjointData;
            if (CN3Base::s_lpD3DDevContext->GetData(pair.second.DisjointQuery.Get(),
                    &disjointData, sizeof(disjointData), 0) == S_OK)
            {
                if (!disjointData.Disjoint)
                {
                    UINT64 startTime, endTime;
                    if (CN3Base::s_lpD3DDevContext->GetData(pair.second.StartQuery.Get(),
                            &startTime, sizeof(UINT64), 0) == S_OK &&
                            CN3Base::s_lpD3DDevContext->GetData(pair.second.EndQuery.Get(),
                                    &endTime, sizeof(UINT64), 0) == S_OK)
                    {
                        float time = float(endTime - startTime) / float(disjointData.Frequency);
                        
                        bool found = false;
                        for (auto& timing : m_GPUTimings)
                        {
                            if (timing.Name == pair.first)
                            {
                                timing.Time = time;
                                timing.MinTime = std::min(timing.MinTime, time);
                                timing.MaxTime = std::max(timing.MaxTime, time);
                                timing.AverageTime = (timing.AverageTime * timing.SampleCount + time) /
                                                   (timing.SampleCount + 1);
                                timing.SampleCount++;
                                found = true;
                                break;
                            }
                        }
                        
                        if (!found)
                        {
                            GPUTimingData timing;
                            timing.Name = pair.first;
                            timing.Time = time;
                            timing.MinTime = time;
                            timing.MaxTime = time;
                            timing.AverageTime = time;
                            timing.SampleCount = 1;
                            m_GPUTimings.push_back(timing);
                        }
                    }
                }
            }
        }
    }
}

void CN3PerformanceProfiler::UpdateFrameStats()
{
    m_FrameStats.DrawCalls = (int)m_PipelineStats.PixelShaderInvocations;
    m_FrameStats.TriangleCount = (int)m_PipelineStats.InputAssemblerPrimitives;
    
    for (const auto& timing : m_GPUTimings)
    {
        if (timing.Name == "Frame")
        {
            m_FrameStats.GPUTime = timing.Time;
            break;
        }
    }
}

void CN3PerformanceProfiler::CalculateAverages()
{
    if (m_FrameHistory.empty())
        return;
        
    float totalFrameTime = 0.0f;
    float totalCPUTime = 0.0f;
    float totalGPUTime = 0.0f;
    int totalDrawCalls = 0;
    int totalTriangles = 0;
    
    for (const auto& frame : m_FrameHistory)
    {
        totalFrameTime += frame.FrameTime;
        totalCPUTime += frame.CPUTime;
        totalGPUTime += frame.GPUTime;
        totalDrawCalls += frame.DrawCalls;
        totalTriangles += frame.TriangleCount;
    }
    
    float count = (float)m_FrameHistory.size();
    m_FrameStats.FrameTime = totalFrameTime / count;
    m_FrameStats.CPUTime = totalCPUTime / count;
    m_FrameStats.GPUTime = totalGPUTime / count;
    m_FrameStats.DrawCalls = (int)(totalDrawCalls / count);
    m_FrameStats.TriangleCount = (int)(totalTriangles / count);
}
