#pragma once
#include "pch.h"
#include "DirectXMath.h"
#include <functional>
#include <vector>
#define USE_CCD true

struct PointInfo
{
    XMFLOAT3 rA;
    XMFLOAT3 rB;

    float MassEff;
    float MassEffT1;
    float MassEffT2;

    float vRebond;

    float totalNormal;
    float totalT1;
    float totalT2;
};

struct InfoContact
{
    cpu_entity* a;
    cpu_entity* b;

    XMFLOAT3 normal;
    float penetration;
};
struct SolveurContact
{
    cpu_entity* a;
    cpu_entity* b;

    XMFLOAT3 normal;
    XMFLOAT3 tangente1;
    XMFLOAT3 tangente2;

    float friction;

    float penetration;

    int count;
    PointInfo pointsInfo[8];
};

class cpu_engine
{
public:
    friend cpu_job_entity;
    friend cpu_job_particle_space;
    friend cpu_job_particle_render;

public:
    cpu_engine();
    virtual ~cpu_engine();
    void Free();

    static cpu_engine& GetInstance() { return *s_pEngine; }

    cpu_callback* GetCallback() { return &m_callback; }
    bool Create(int width, int height, bool fullscreen, bool amigaStyle);
    void Run();
    void Quit();

    cpu_window* GetWindow() { return &m_window; }
    cpu_device* GetDevice() { return &m_device; }
    cpu_particle_data* GetParticleData() { return &m_particleData; }
    cpu_particle_physics* GetParticlePhysics() { return &m_particlePhysics; }
    int NextTile() { return m_nextTile.Add(1); }
    void GetParticleRange(int& min, int& max, int iTile);
    cpu_stats* GetStats() { return &m_stats; }
    cpu_profiler* GetProfiler() { return &m_profiler; }
    int GetEntityCount() { return m_entityManager.count; }
    void EnableRender(bool enabled = true) { m_renderEnabled = enabled; }
    void EnableBoxRender(bool enabled = true) { m_renderBoxEnabled = enabled; }

    void ClearManagers();
    template<typename T>
    cpu_fsm<T>* CreateFSM(T* pInstance);
    cpu_entity* CreateEntity();
    cpu_sprite* CreateSprite();
    cpu_particle_emitter* CreateParticleEmitter();
    cpu_rt* CreateRT(bool depth = true);
    cpu_player* CreatePlayer();
    template<typename T>
    cpu_fsm<T>* Release(cpu_fsm<T>* pFSM);
    cpu_entity* Release(cpu_entity* pEntity);
    cpu_sprite* Release(cpu_sprite* pSprite);
    cpu_particle_emitter* Release(cpu_particle_emitter* pEmitter);
    cpu_rt* Release(cpu_rt* pRT);
    cpu_player* Release(cpu_player* pPlayer);

    void SetCursor(cpu_texture* pTexture);
    void SetCursor(XMFLOAT2& pt);
    void GetCursor(XMFLOAT2& pt);
    void GetCameraRay(cpu_ray& out, XMFLOAT2& pt);
    void GetCursorRay(cpu_ray& out);
    cpu_camera* GetCamera();

    const std::vector<cpu_entity*>& GetEntitys()
    {
        return m_entityManager.list;
    }

    XMFLOAT3 GetGravity()
    {
        XMFLOAT3 f;
        XMStoreFloat3(&f, m_gravity);
        return f;
    }
    void SetGravity(const XMFLOAT3& _f) { m_gravity = XMLoadFloat3(&_f); }
    void SetBounds(XMFLOAT3 _minBounds, XMFLOAT3 _maxBounds) { m_maxBounds = _maxBounds; m_minBounds = _minBounds; }

    cpu_entity* HitEntity(cpu_hit& hit, cpu_ray& ray);

    int GetTotalTriangleCount();

    void SetTagContactCallBack(std::string _tag, std::function<void(InfoContact)> _cb) { m_contactCallBackOnTag[_tag] = _cb; }

private:
    void Collide(cpu_entity* _a, cpu_entity* _b);
    void ApplyGravity(cpu_entity* _e);
    void ApplyForces(cpu_entity* _e);
    void CalculSolverContact(cpu_entity* _a, cpu_entity* _b, cpu::Contact& _c);

    void Update();
    void Update_Reset();
    void Update_Physics();
    void Update_FSM();
    void Update_Particles();
    void Update_Audio();
    void Update_Purge();

    void Render();
    void Render_SortZ();
    void Render_RecalculateMatrices();
    void Render_ApplyClipping();
    void Render_AssignEntityTile();
    void Render_TileEntities(int iTile);
    void Render_AssignParticleTile(int iTileForAssign);
    void Render_TileParticles(int iTile);
    void Render_Entities();
    void Render_Particles();
    void Render_UI();
    void Render_Cursor();

    void OnStart() {}
    void OnUpdate() {}
    void OnExit() {}
    void OnRender(int pass) {}

    bool IsEntityInBounds(cpu_entity* _entity);


public:
    // Style
    bool m_amigaStyle;
    int m_clear;
    XMFLOAT3 m_clearColor;
    XMFLOAT3 m_groundColor;
    XMFLOAT3 m_skyColor;

private:
    inline static cpu_engine* s_pEngine;

    // Options
    bool m_renderEnabled;
    bool m_renderBoxEnabled;
    XMVECTOR m_gravity{ 0.f, 0.f, 0.f, 0.f };

    // Window
    cpu_window m_window;

    // Device
    cpu_device m_device;

    // Camera
    cpu_camera m_camera;

    // Tile
    int m_tileWidth;
    int m_tileHeight;
    int m_tileRowCount;
    int m_tileColCount;
    int m_tileCount;
    std::vector<cpu_tile> m_tiles;
    cpu_atomic<int> m_nextTile;

    // Mesh
    cpu_mesh m_meshBox;
    cpu_mesh m_meshSphere;

    // Jobs
    int m_threadCount;
    std::vector<cpu_thread_job> m_threads;
    std::vector<cpu_job_entity> m_entityJobs;
    std::vector<cpu_job_particle_physics> m_particlePhysicsJobs;
    std::vector<cpu_job_particle_space> m_particleSpaceJobs;
    std::vector<cpu_job_particle_render> m_particleRenderJobs;

    // Particle
    cpu_particle_data m_particleData;
    cpu_particle_physics m_particlePhysics;

    // Cursor
    cpu_texture* m_pCursor;

    // Managers
    cpu_manager<cpu_fsm_base> m_fsmManager;
    cpu_manager<cpu_entity> m_entityManager;
    cpu_manager<cpu_particle_emitter> m_particleManager;
    cpu_manager<cpu_sprite> m_spriteManager;
    cpu_manager<cpu_rt> m_rtManager;
    cpu_manager<cpu_player> m_playerManager;

    // Callback
    cpu_callback m_callback;
    std::map<std::string, std::function<void(InfoContact)>> m_contactCallBackOnTag;

    // Stats: render
    cpu_stats m_stats;
    cpu_profiler m_profiler;

    struct CollideData
    {
        cpu_entity* a;
        cpu_entity* b;
        cpu::Contact c;
    };

    // Collide
    std::vector<SolveurContact> m_collideData;
    std::vector<XMFLOAT4> m_boundingSpheres;

    //Bounds
    XMFLOAT3 m_maxBounds = { 30,30,30 };
    XMFLOAT3 m_minBounds = { -30,-30,-30 };
};

template<typename T>
cpu_fsm<T>* cpu_engine::CreateFSM(T* pInstance)
{
    cpu_fsm<T>* pFSM = new cpu_fsm<T>(pInstance);
    m_fsmManager.Add((cpu_fsm_base*)pFSM);
    return pFSM;
}

template<typename T>
cpu_fsm<T>* cpu_engine::Release(cpu_fsm<T>* pFSM)
{
    m_fsmManager.Release(pFSM);
    return nullptr;
}
