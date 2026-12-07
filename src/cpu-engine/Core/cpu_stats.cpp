#include "pch.h"

cpu_profiler::cpu_profiler()
{
    QueryPerformanceFrequency(&m_frequency);
    QueryPerformanceCounter(&m_lastRefresh);
    for (int i = 0; i < CPU_PROFILE_COUNT; i++)
    {
        m_start[i].QuadPart = 0;
        m_accum[i] = 0.0;
        m_average[i] = 0.0f;
    }
    m_frameCount = 0;
}

void cpu_profiler::Begin(CPU_PROFILE section)
{
    QueryPerformanceCounter(&m_start[section]);
}

void cpu_profiler::End(CPU_PROFILE section)
{
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    m_accum[section] += double(now.QuadPart - m_start[section].QuadPart) * 1000.0 / double(m_frequency.QuadPart);
}

void cpu_profiler::EndFrame()
{
    m_frameCount++;

    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    double elapsed = double(now.QuadPart - m_lastRefresh.QuadPart) / double(m_frequency.QuadPart);
    if (elapsed < s_refreshDelay)
        return;

    for (int i = 0; i < CPU_PROFILE_COUNT; i++)
    {
        m_average[i] = float(m_accum[i] / m_frameCount);
        m_accum[i] = 0.0;
    }
    m_frameCount = 0;
    m_lastRefresh = now;
}

float cpu_profiler::GetPercent(CPU_PROFILE section) const
{
    float total = m_average[CPU_PROFILE_FRAME];
    return total > 0.0f ? m_average[section] * 100.0f / total : 0.0f;
}

const char* cpu_profiler::GetName(CPU_PROFILE section)
{
    static const char* s_names[CPU_PROFILE_COUNT] = {
        "Input",
        "Physics",
        "FSM",
        "Particles",
        "Audio",
        "Gameplay",
        "Render prepare",
        "Render clear",
        "Render entities",
        "Render particles",
        "Render UI",
        "Render cursor",
        "Present",
        "Frame",
    };
    return s_names[section];
}
