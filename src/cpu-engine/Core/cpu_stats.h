#pragma once

struct cpu_stats
{
public:
	int clipEntityCount;
	int threadCount;
	int tileCount;
	int drawnTriangleCount;
};

enum CPU_PROFILE
{
    CPU_PROFILE_INPUT,
    CPU_PROFILE_PHYSICS,
    CPU_PROFILE_FSM,
    CPU_PROFILE_PARTICLES,
    CPU_PROFILE_AUDIO,
    CPU_PROFILE_GAMEPLAY,
    CPU_PROFILE_RENDER_PREPARE,
    CPU_PROFILE_RENDER_CLEAR,
    CPU_PROFILE_RENDER_ENTITIES,
    CPU_PROFILE_RENDER_PARTICLES,
    CPU_PROFILE_RENDER_UI,
    CPU_PROFILE_RENDER_CURSOR,
    CPU_PROFILE_PRESENT,
    CPU_PROFILE_FRAME,
    CPU_PROFILE_COUNT
};

struct cpu_profiler
{
public:
    cpu_profiler();

    void Begin(CPU_PROFILE section);
    void End(CPU_PROFILE section);
    void EndFrame();

    float GetMs(CPU_PROFILE section) const { return m_average[section]; }
    float GetPercent(CPU_PROFILE section) const;
    float GetTotal() const { return m_average[CPU_PROFILE_FRAME]; }
    static const char* GetName(CPU_PROFILE section);

private:
    static constexpr float s_refreshDelay = 0.5f;

    LARGE_INTEGER m_frequency;
    LARGE_INTEGER m_start[CPU_PROFILE_COUNT];
    double m_accum[CPU_PROFILE_COUNT];
    float m_average[CPU_PROFILE_COUNT];
    int m_frameCount;
    LARGE_INTEGER m_lastRefresh;
};
