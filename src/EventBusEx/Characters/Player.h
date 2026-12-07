#pragma once
#include "cpu-engine/cpu-engine.h"
#include "Audio/SoundManager.h"

class Player
{

private:
    cpu_mesh m_mesh;
    cpu_entity* m_entity = nullptr;
    float m_speed = 7;
    float m_maxHp = 100;
    float m_hp = 100;
    float m_contactDamage = 10;
    float m_hitCooldown = 0.5f;
    float m_hitTimer = 0;

    void handleInput(float _dt);
    void onCollision(cpu_entity* _other);

public:
    void init(const XMFLOAT3& _pos);
    void update(float _dt);

    void takeDamage(float _amount);

    cpu_entity* getEntity() const { return m_entity; }
    const XMFLOAT3& getPosition() const { return m_entity->transform.pos; }
    float getHp() const { return m_hp; }
    float getMaxHp() const { return m_maxHp; }
    float getHpRatio() const { return m_hp / m_maxHp; }
};
