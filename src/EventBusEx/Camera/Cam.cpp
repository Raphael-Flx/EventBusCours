#include "Cam.h"

void Cam::follow(const cpu_entity& _target)
{
    cpu_camera* cam = cpuEngine.GetCamera();

    const XMFLOAT3& targetPos = _target.transform.pos;
    XMVECTOR pos = XMLoadFloat3(&targetPos);
    pos = XMVectorAdd(pos, XMVectorScale(XMLoadFloat3(&_target.transform.dir), m_distance));
    pos = XMVectorAdd(pos, XMVectorScale(XMLoadFloat3(&CPU_VEC3_UP), m_height));
    XMStoreFloat3(&cam->transform.pos, pos);

    cam->transform.LookAt(targetPos.x, targetPos.y, targetPos.z);
}
