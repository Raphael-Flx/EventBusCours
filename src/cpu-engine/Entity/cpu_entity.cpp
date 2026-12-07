#include "cpu_entity.h"
#include "DirectXMath.h"
#include "cpu-core.h"
#include "pch.h"

cpu_entity::cpu_entity()
{
	pMesh = nullptr;
	pMaterial = nullptr;
	lifetime = 0.0f;
	tile = 0;
	depth = CPU_DEPTH_READ | CPU_DEPTH_WRITE;
	visible = true;
	clipped = false;

    recalculateCollider();
}
void cpu_entity::AddForceAtPoint(const XMFLOAT3& _force, const XMFLOAT3& _point)
{

    XMStoreFloat3(&forces, XMVectorAdd(XMLoadFloat3(&forces), XMLoadFloat3(&_force)));

    XMStoreFloat3(&torque, XMVectorAdd(XMLoadFloat3(&torque), XMVector3Cross(XMVectorSubtract(XMLoadFloat3(&_point), XMLoadFloat3(&transform.pos)), XMLoadFloat3(&_force))));
}

void cpu_entity::AddImpulseAtPoint(const XMFLOAT3& _impulse, const XMFLOAT3& _point)
{
    XMVECTOR j = XMLoadFloat3(&_impulse);
    XMVECTOR r = XMVectorSubtract(XMLoadFloat3(&_point), XMLoadFloat3(&transform.pos));

    XMStoreFloat3(&velocity, XMVectorAdd(XMLoadFloat3(&velocity), XMVectorScale(j, invMass())));
    XMStoreFloat3(&angularVelocity, XMVectorAdd(XMLoadFloat3(&angularVelocity), InvInertialMul(XMVector3Cross(r, j))));
}
void cpu_entity::recalculateCollider()
{

    // World
    XMMATRIX matWorld = XMLoadFloat4x4(&transform.GetWorld());

    if (pMesh)
    {
        // cpu_obb
        obb = pMesh->aabb;
        obb.Transform(matWorld);

        // cpu_aabb
        aabb = obb;

        // cpu_sphere
		sphere = pMesh->sphere;
		sphere.Transform(matWorld);
    }
}

void cpu_entity::UpdateWorld(cpu_camera* pCamera, int width, int height)
{
    if (dead)
        return;

    if (pMesh)
    {
        XMMATRIX matWorld = XMLoadFloat4x4(&transform.GetWorld());

        // Rectangle (screen)
        XMMATRIX matWVP = matWorld;
        matWVP *= XMLoadFloat4x4(&pCamera->matViewProj);
        pMesh->aabb.ToScreen(box, matWVP, width, height);
    }
    // View
    XMMATRIX matView = XMLoadFloat4x4(&pCamera->matView);
    XMVECTOR pos = XMLoadFloat3(&transform.pos);
    pos = XMVector3TransformCoord(pos, matView);
    XMStoreFloat3(&view, pos);
}

void cpu_entity::Clip(cpu_camera* pCamera, int* pStats)
{
	if ( IsActive()==false || visible==false || pMesh==nullptr )
	{
		clipped = true;
		return;
	}
	if ( pCamera->frustum.Intersect(sphere) )
	{
		clipped = false;
		return;
	}
	clipped = true;
	if ( pStats )
		(*pStats)++;
}

XMVECTOR XM_CALLCONV cpu_entity::InvInertialMul(FXMVECTOR _v) const
{

    if (isStatic)
        return XMVectorZero();

    if (collider == ActiveCollider::SPHERE)
        return XMVectorScale(_v, 2.5f / (mass * sphere.radius * sphere.radius));

    const float half[3] = {obb.half.x, obb.half.y, obb.half.z};
    XMVECTOR out = XMVectorZero();
    for (int i = 0; i < 3; i++)
    {
        const float a = half[(i + 1) % 3], b = half[(i + 2) % 3];
        if (a * a + b * b < CPU_EPSILON)
            return XMVectorZero();
        const float inv = 3.f / (mass * (a * a + b * b));
        const XMVECTOR axis = XMLoadFloat3(&obb.axis[i]);
        out = XMVectorAdd(
            out, XMVectorScale(axis, inv * XMVectorGetX(XMVector3Dot(axis, _v))));
    }
    return out;
}
