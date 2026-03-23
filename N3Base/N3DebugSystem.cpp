#include "N3DebugSystem.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <Windows.h>

CN3DebugSystem* CN3DebugSystem::s_pInstance = nullptr;

CN3DebugSystem* CN3DebugSystem::GetInstance()
{
    if (nullptr == s_pInstance)
    {
        s_pInstance = new CN3DebugSystem();
    }
    return s_pInstance;
}

CN3DebugSystem::CN3DebugSystem()
    : m_VisualDebuggingEnabled(false)
{
    InitializeDebugSystem();
}

CN3DebugSystem::~CN3DebugSystem()
{
    DetectMemoryLeaks();
}

void CN3DebugSystem::Release()
{
    if (s_pInstance)
    {
        delete s_pInstance;
        s_pInstance = nullptr;
    }
}

void CN3DebugSystem::InitializeDebugSystem()
{
    m_MemoryStats = { 0 };
    m_PerfMetrics.lastUpdate = std::chrono::steady_clock::now();
    
    WriteToLog("Debug System Initialized");
}

void CN3DebugSystem::TrackAllocation(size_t size, const char* type)
{
    m_MemoryStats.totalAllocated += size;
    m_MemoryStats.currentUsage += size;
    m_MemoryStats.allocationsByType[type] += size;

    if (m_MemoryStats.currentUsage > m_MemoryStats.peakUsage)
    {
        m_MemoryStats.peakUsage = m_MemoryStats.currentUsage;
    }

    if (m_MemoryStats.currentUsage > 1024 * 1024 * 1024)
    {
        LogAlert(Alert::Level::Warning, "High memory usage detected");
    }
}

void CN3DebugSystem::TrackDeallocation(size_t size, const char* type)
{
    m_MemoryStats.totalFreed += size;
    m_MemoryStats.currentUsage -= size;
    m_MemoryStats.allocationsByType[type] -= size;
}

void CN3DebugSystem::DetectMemoryLeaks()
{
    if (m_MemoryStats.totalAllocated > m_MemoryStats.totalFreed)
    {
        std::stringstream ss;
        ss << "Memory leak detected: " 
           << (m_MemoryStats.totalAllocated - m_MemoryStats.totalFreed) 
           << " bytes unfreed";
        
        LogAlert(Alert::Level::Error, ss.str());
    }

    for (const auto& [type, size] : m_MemoryStats.allocationsByType)
    {
        if (size > 0)
        {
            std::stringstream ss;
            ss << "Unfreed memory in " << type << ": " << size << " bytes";
            WriteToLog(ss.str());
        }
    }
}

void CN3DebugSystem::BeginFrame()
{
    auto now = std::chrono::steady_clock::now();
    m_PerfMetrics.lastUpdate = now;
}

void CN3DebugSystem::EndFrame()
{
    auto now = std::chrono::steady_clock::now();
    auto frameDuration = std::chrono::duration_cast<std::chrono::microseconds>(
        now - m_PerfMetrics.lastUpdate).count() / 1000000.0f;
    
    m_PerfMetrics.frameTime = frameDuration;
    m_PerfMetrics.fps = 1.0f / frameDuration;

    if (frameDuration > 0.033f)
    {
        LogAlert(Alert::Level::Warning, "Low FPS detected");
    }
}

void CN3DebugSystem::UpdatePerformanceMetrics(float gpuTime, float cpuTime)
{
    m_PerfMetrics.gpuTime = gpuTime;
    m_PerfMetrics.cpuTime = cpuTime;

    if (gpuTime > 0.016f)
    {
        LogAlert(Alert::Level::Warning, "High GPU time detected");
    }
    if (cpuTime > 0.016f)
    {
        LogAlert(Alert::Level::Warning, "High CPU time detected");
    }
}

void CN3DebugSystem::LogAlert(Alert::Level level, const std::string& message)
{
    Alert alert;
    alert.level = level;
    alert.message = message;
    alert.timestamp = std::chrono::steady_clock::now();
    
    m_Alerts.push_back(alert);
    WriteToLog(message);

    if (m_Alerts.size() > 100)
    {
        m_Alerts.erase(m_Alerts.begin());
    }
}

void CN3DebugSystem::GenerateCrashReport(const std::string& errorMessage)
{
    std::stringstream ss;
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);

    ss << "=== Crash Report ===" << std::endl
       << "Time: " << std::ctime(&time)
       << "Error: " << errorMessage << std::endl
       << std::endl
       << "Memory Stats:" << std::endl
       << "Total Allocated: " << m_MemoryStats.totalAllocated << std::endl
       << "Total Freed: " << m_MemoryStats.totalFreed << std::endl
       << "Current Usage: " << m_MemoryStats.currentUsage << std::endl
       << "Peak Usage: " << m_MemoryStats.peakUsage << std::endl
       << std::endl
       << "Performance Metrics:" << std::endl
       << "FPS: " << m_PerfMetrics.fps << std::endl
       << "Frame Time: " << m_PerfMetrics.frameTime << "ms" << std::endl
       << "GPU Time: " << m_PerfMetrics.gpuTime << "ms" << std::endl
       << "CPU Time: " << m_PerfMetrics.cpuTime << "ms" << std::endl;

    WriteToLog(ss.str());
}

void CN3DebugSystem::WriteToLog(const std::string& message)
{
    std::ofstream logFile("debug.log", std::ios::app);
    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);
    
    logFile << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S") 
            << " - " << message << std::endl;
}

void CN3DebugSystem::RenderDebugOverlay()
{
    if (!m_VisualDebuggingEnabled)
        return;
}
