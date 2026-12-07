#include "Enemy.h"

void Enemy::init(const XMFLOAT3& _pos)
{
    m_mesh.CreateCapsule(0.5f, 0.5f, 8, 12, CPU_RED);

    m_entity = cpuEngine.CreateEntity();
    m_entity->pMesh = &m_mesh;
    m_entity->transform.pos = _pos;
    m_entity->collider = ActiveCollider::OBB;
    m_entity->tag = "Enemy";
    m_entity->recalculateCollider();
}

void Enemy::update(float _dt)
{
}
