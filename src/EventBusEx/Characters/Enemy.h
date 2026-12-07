#pragma once
#include "cpu-engine/cpu-engine.h"

class Enemy
{

private:
    cpu_mesh m_mesh;
    cpu_entity* m_entity = nullptr;

public:
    void init(const XMFLOAT3& _pos);
    void update(float _dt);

    cpu_entity* getEntity() const { return m_entity; }
    const XMFLOAT3& getPosition() const { return m_entity->transform.pos; }
};
