#pragma once
#include "DirectXMath.h"
enum class ActiveCollider
{
    SPHERE,
    AABB,
    OBB,
    NONE
};

struct PhysicMaterial
{
    float restitution = 0.2f;
    float friction = 0.5f;
};

struct cpu_entity : public cpu_object
{
public:
    XMFLOAT3 velocity{0.f, 0.f, 0.f};
    XMFLOAT3 forces{0.f, 0.f, 0.f};
    XMFLOAT3 torque{0.f, 0.f, 0.f};
    XMFLOAT3 angularVelocity{0.f, 0.f, 0.f};
    cpu_mesh* pMesh;
    cpu_transform transform;
    XMFLOAT3 view;
    cpu_material* pMaterial;
    float lifetime;
    ui64 tile;
    cpu_sphere sphere;
    cpu_aabb aabb;
    cpu_obb obb;
    cpu_rectangle box;
    bool clipped;
    byte depth;
    bool visible;
    bool isStatic = false;
    bool canOnlyRotate = false;
    PhysicMaterial physicMaterial;
    ActiveCollider collider = ActiveCollider::SPHERE;
    float mass = 1.f;
    std::string tag = "";
    bool hasGravity = true;

public:
    float invMass() const { return (isStatic || canOnlyRotate) ? 0.f : 1.f / mass; }

    XMVECTOR XM_CALLCONV InvInertialMul(FXMVECTOR _v) const;
    cpu_entity();

    void AddForce(FXMVECTOR _force)
    {
        XMStoreFloat3(&forces, XMVectorAdd(XMLoadFloat3(&forces), _force));
    }
    void AddForceAtPoint(const XMFLOAT3& _force, const XMFLOAT3& _point);
    void AddImpulseAtPoint(const XMFLOAT3& _impulse, const XMFLOAT3& _point);
    void recalculateCollider();
    void UpdateWorld(cpu_camera* pCamera, int width, int height);
    void Clip(cpu_camera* pCamera, int* pStats = nullptr);
    void FixedUpdate();
};
