#pragma once

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <chrono>

class CN3DebugSystem
{
public:
    struct MemoryStats {
        size_t totalAllocated;
        size_t totalFreed;
        size_t currentUsage;
        size_t peakUsage;
        std::unordered_map<std::string, size_t> allocationsByType;
    };

    struct PerformanceMetrics {
        float frameTime;
        float fps;
        float gpuTime;
        float cpuTime;
        std::chrono::steady_clock::time_point lastUpdate;
    };

    struct Alert {
        enum class Level { Info, Warning, Error, Critical };
        Level level;
        std::string message;
        std::chrono::steady_clock::time_point timestamp;
    };

public:
    static CN3DebugSystem* GetInstance();
    void Release();

    void TrackAllocation(size_t size, const char* type);
    void TrackDeallocation(size_t size, const char* type);
    const MemoryStats& GetMemoryStats() const { return m_MemoryStats; }
    void DetectMemoryLeaks();

    void BeginFrame();
    void EndFrame();
    void UpdatePerformanceMetrics(float gpuTime, float cpuTime);
    const PerformanceMetrics& GetPerformanceMetrics() const { return m_PerfMetrics; }

    void LogAlert(Alert::Level level, const std::string& message);
    void GenerateCrashReport(const std::string& errorMessage);
    const std::vector<Alert>& GetAlerts() const { return m_Alerts; }

    void EnableVisualDebugging(bool enable) { m_VisualDebuggingEnabled = enable; }
    bool IsVisualDebuggingEnabled() const { return m_VisualDebuggingEnabled; }
    void RenderDebugOverlay();

private:
    CN3DebugSystem();
    ~CN3DebugSystem();

    static CN3DebugSystem* s_pInstance;

    MemoryStats m_MemoryStats;
    PerformanceMetrics m_PerfMetrics;
    std::vector<Alert> m_Alerts;
    bool m_VisualDebuggingEnabled;

    void InitializeDebugSystem();
    void WriteToLog(const std::string& message);
};
