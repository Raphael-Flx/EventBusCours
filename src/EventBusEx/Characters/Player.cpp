#include "Player.h"
#include "EventBus.h"

void Player::init(const XMFLOAT3& _pos)
{
    m_mesh.CreateCapsule(0.5f, 0.5f, 8, 12);

    m_entity = cpuEngine.CreateEntity();
    m_entity->pMesh = &m_mesh;
    m_entity->transform.pos = _pos;
    m_entity->collider = ActiveCollider::OBB;
    m_entity->tag = "Player";
    cpuEngine.SetTagContactCallBack(m_entity->tag, [this](InfoContact _info)
                                    { onCollision(_info.b); });
    m_entity->recalculateCollider();
}

void Player::handleInput(float _dt)
{
    XMFLOAT2 vel = {0, 0};
    if (cpuInput.IsUp())
        vel.y += 1;
    if (cpuInput.IsDown())
        vel.y -= 1;
    if (cpuInput.IsLeft())
        vel.x -= 1;
    if (cpuInput.IsRight())
        vel.x += 1;

    XMFLOAT2 normalizedVel;
    XMStoreFloat2(&normalizedVel, XMVector2Normalize(XMLoadFloat2(&vel)));
    m_entity->transform.pos.x -= normalizedVel.x * m_speed * _dt;
    m_entity->transform.pos.z -= normalizedVel.y * m_speed * _dt;
}

void Player::update(float _dt)
{
    if (m_hitTimer > 0)
        m_hitTimer -= _dt;

    handleInput(_dt);
}

void Player::onCollision(cpu_entity* _other)
{
    if (_other->tag != "Enemy" || m_hitTimer > 0)
        return;

    takeDamage(m_contactDamage);
    m_hitTimer = m_hitCooldown;

    HitEvent* hitEvent = new HitEvent;
    hitEvent->hp = getHpRatio();

    EventBus::getInstance().AddEvent<HitEvent>(hitEvent);
}

void Player::takeDamage(float _amount)
{
    m_hp -= _amount;
    if (m_hp < 0)
        m_hp = 0;
}
