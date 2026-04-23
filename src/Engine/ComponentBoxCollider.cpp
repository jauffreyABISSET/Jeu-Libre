#include "pch.h"
#include "ComponentBoxCollider.h"

ComponentBoxCollider::ComponentBoxCollider(Entity* e) : Component(e)
{

}

ComponentBoxCollider::~ComponentBoxCollider()
{

}

void ComponentBoxCollider::Init()
{
    if (!m_pEntity)
    {
        m_globalBounce = ComputeWorldAABB();
        return;
    }

    m_lastPos = m_pEntity->m_transform.GetWorldPosition();
    m_lastQuat = m_pEntity->m_transform.GetQuat();
    m_scale = m_pEntity->m_transform.GetScale();

    const float eps = 1e-6f;
    auto isDefaultVec = [&](const XMFLOAT3& v, float refv) {
        return (fabsf(v.x - refv) < eps && fabsf(v.y - refv) < eps && fabsf(v.z - refv) < eps);
    };

    bool offsetDefault = isDefaultVec(m_offset, 0.0f);
    bool sizeDefault = isDefaultVec(m_size, 1.0f);

    if ((offsetDefault && sizeDefault) && m_pEntity)
    {
        auto* mr = m_pEntity->GetComponent<ComponentMeshRenderer>();
        if (mr)
        {
            Geometry* geo = mr->GetGeometry();
            if (geo)
            {
                XMFLOAT3 localMn = geo->GetLocalMin();
                XMFLOAT3 localMx = geo->GetLocalMax();

                if (!(std::isinf(localMn.x) || std::isinf(localMn.y) || std::isinf(localMn.z)))
                {
                    XMFLOAT3 centerLocal{ (localMn.x + localMx.x) * 0.5f, (localMn.y + localMx.y) * 0.5f, (localMn.z + localMx.z) * 0.5f };
                    XMFLOAT3 halfLocal{ (localMx.x - localMn.x) * 0.5f, (localMx.y - localMn.y) * 0.5f, (localMx.z - localMn.z) * 0.5f };

                    SetOffset(centerLocal);
                    SetSize(halfLocal);


                }
            }
        }
    }

    m_center = m_offset;

    m_globalBounce = ComputeWorldAABB();
}

bool ComponentBoxCollider::HasMoved() const
{
    if (!m_pEntity)
        return false;

    const float eps = 1e-4f;

    XMFLOAT3 currentPos = m_pEntity->m_transform.GetWorldPosition();
    XMFLOAT3 currentScale = m_pEntity->m_transform.GetScale();

    XMFLOAT4 currentQuat = m_pEntity->m_transform.GetQuat();

    auto fdiff = [&](float a, float b) { return fabsf(a - b) > eps; };

    bool posChanged = fdiff(currentPos.x, m_lastPos.x) || fdiff(currentPos.y, m_lastPos.y) || fdiff(currentPos.z, m_lastPos.z);
    bool scaleChanged = fdiff(currentScale.x, m_scale.x) || fdiff(currentScale.y, m_scale.y) || fdiff(currentScale.z, m_scale.z);

    bool rotChanged =
        fdiff(currentQuat.x, m_lastQuat.x) || fdiff(currentQuat.y, m_lastQuat.y) || fdiff(currentQuat.z, m_lastQuat.z) || fdiff(currentQuat.w, m_lastQuat.w);

    return posChanged || rotChanged || scaleChanged;
}

void ComponentBoxCollider::Update(float dt)
{
    if (!HasMoved())
        return;

    m_scale = m_pEntity->m_transform.GetScale();
    m_lastQuat = m_pEntity->m_transform.GetQuat();
    m_globalBounce = ComputeWorldAABB();

    XMFLOAT3 worldPos = m_pEntity->m_transform.GetPosition();

    XMFLOAT3 min = m_globalBounce.first;
    XMFLOAT3 max = m_globalBounce.second;
    XMFLOAT3 center{ (min.x + max.x) * 0.5f, (min.y + max.y) * 0.5f, (min.z + max.z) * 0.5f };

    m_distanceToCenter = XMFLOAT3{ center.x - worldPos.x, center.y - worldPos.y, center.z - worldPos.z };
    m_lastPos = worldPos;
}

void ComponentBoxCollider::SetSize(const XMFLOAT3 size)
{
    m_size = size;
}

void ComponentBoxCollider::SetSize(const float size)
{
    m_size = XMFLOAT3(size, size, size);
}

XMFLOAT3 ComponentBoxCollider::GetSize() const
{
    return m_size;
}

XMFLOAT3 ComponentBoxCollider::GetWorldSize() const
{
    auto aabb = ComputeWorldAABB();
    const XMFLOAT3& min = aabb.first;
    const XMFLOAT3& max = aabb.second;
    return XMFLOAT3{ max.x - min.x, max.y - min.y, max.z - min.z };
}

void ComponentBoxCollider::SetRotation(const XMFLOAT3 rotation)
{
    m_rotation = rotation;
}

void ComponentBoxCollider::SetOffset(const XMFLOAT3 offset)
{
    m_offset = offset;
}

XMFLOAT3 ComponentBoxCollider::GetOffset() const
{
    return m_offset;
}

std::pair<XMFLOAT3, XMFLOAT3> ComponentBoxCollider::GetGlobalBounce() const
{
    return m_globalBounce;
}

XMFLOAT3 ComponentBoxCollider::GetDistanceToCenter() const
{
    return m_distanceToCenter;
}

std::pair<XMFLOAT3, XMFLOAT3> ComponentBoxCollider::ComputeWorldAABB() const
{
    if (!m_pEntity)
        return { XMFLOAT3{0,0,0}, XMFLOAT3{0,0,0} };

    XMFLOAT3 worldPos = m_pEntity->m_transform.GetWorldPosition();

    XMFLOAT3 localHalf = m_size;
    XMFLOAT3 worldScale = m_pEntity->m_transform.GetWorldScale();
    XMVECTOR halfV = XMLoadFloat3(&localHalf);
    XMVECTOR scaleV = XMLoadFloat3(&worldScale);
    halfV = XMVectorMultiply(halfV, scaleV);
    XMFLOAT3 h; XMStoreFloat3(&h, halfV);

    XMVECTOR offV = XMLoadFloat3(&m_offset);
    XMVECTOR scaledOff = XMVectorMultiply(offV, scaleV);

    if (!m_canRotate)
    {
        XMVECTOR centerV = XMLoadFloat3(&worldPos);
        centerV = XMVectorAdd(centerV, scaledOff);
        XMFLOAT3 worldCenter; XMStoreFloat3(&worldCenter, centerV);

        XMFLOAT3 min{ worldCenter.x - h.x, worldCenter.y - h.y, worldCenter.z - h.z };
        XMFLOAT3 max{ worldCenter.x + h.x, worldCenter.y + h.y, worldCenter.z + h.z };
        return { min, max };
    }

    XMFLOAT4 worldQuat = m_pEntity->m_transform.GetQuat();
    XMVECTOR wq = XMLoadFloat4(&worldQuat);

    XMVECTOR offRot = XMVector3Rotate(scaledOff, wq);
    XMVECTOR centerV = XMLoadFloat3(&worldPos);
    centerV = XMVectorAdd(centerV, offRot);
    XMFLOAT3 worldCenter; XMStoreFloat3(&worldCenter, centerV);

    XMVECTOR axisX = XMVector3Rotate(XMVectorSet(1.f, 0.f, 0.f, 0.f), wq);
    XMVECTOR axisY = XMVector3Rotate(XMVectorSet(0.f, 1.f, 0.f, 0.f), wq);
    XMVECTOR axisZ = XMVector3Rotate(XMVectorSet(0.f, 0.f, 1.f, 0.f), wq);

    XMFLOAT3 aX, aY, aZ;
    XMStoreFloat3(&aX, axisX);
    XMStoreFloat3(&aY, axisY);
    XMStoreFloat3(&aZ, axisZ);

    XMFLOAT3 worldHalf;
    worldHalf.x = fabsf(h.x * aX.x) + fabsf(h.y * aY.x) + fabsf(h.z * aZ.x);
    worldHalf.y = fabsf(h.x * aX.y) + fabsf(h.y * aY.y) + fabsf(h.z * aZ.y);
    worldHalf.z = fabsf(h.x * aX.z) + fabsf(h.y * aY.z) + fabsf(h.z * aZ.z);

    XMFLOAT3 min{ worldCenter.x - worldHalf.x, worldCenter.y - worldHalf.y, worldCenter.z - worldHalf.z };
    XMFLOAT3 max{ worldCenter.x + worldHalf.x, worldCenter.y + worldHalf.y, worldCenter.z + worldHalf.z };

    return { min, max };
}

void ComponentBoxCollider::ComputeWorldOBB(XMFLOAT3& outCenter, XMFLOAT3 outAxes[3], XMFLOAT3& outHalfExtents) const
{
    if (!m_pEntity)
    {
        outCenter = XMFLOAT3{0.f, 0.f, 0.f};
        outAxes[0] = XMFLOAT3{1.f, 0.f, 0.f};
        outAxes[1] = XMFLOAT3{0.f, 1.f, 0.f};
        outAxes[2] = XMFLOAT3{0.f, 0.f, 1.f};
        outHalfExtents = m_size;
        return;
    }

    // position monde de l'entité
    XMFLOAT3 entityWorldPos = m_pEntity->m_transform.GetWorldPosition();
    XMFLOAT4 entityQuat = m_pEntity->m_transform.GetQuat();
    XMFLOAT3 entityWorldScale = m_pEntity->m_transform.GetWorldScale();

    XMVECTOR off = XMLoadFloat3(&m_offset);                       // offset local du collider
    XMVECTOR scaleEntityV = XMLoadFloat3(&entityWorldScale);     // scale monde de l'entité
    XMVECTOR scaledOff = XMVectorMultiply(off, scaleEntityV);     // scale appliquée au offset

    XMVECTOR qv = XMLoadFloat4(&entityQuat);
    XMVECTOR rotatedOff = XMVector3Rotate(scaledOff, qv);

    XMVECTOR centerV = XMLoadFloat3(&entityWorldPos) + rotatedOff;
    XMStoreFloat3(&outCenter, centerV);

    XMVECTOR ax = XMVector3Rotate(XMVectorSet(1.f, 0.f, 0.f, 0.f), qv);
    XMVECTOR ay = XMVector3Rotate(XMVectorSet(0.f, 1.f, 0.f, 0.f), qv);
    XMVECTOR az = XMVector3Rotate(XMVectorSet(0.f, 0.f, 1.f, 0.f), qv);
    XMStoreFloat3(&outAxes[0], ax);
    XMStoreFloat3(&outAxes[1], ay);
    XMStoreFloat3(&outAxes[2], az);

    XMVECTOR halfLocal = XMLoadFloat3(&m_size);
    XMVECTOR halfWorldV = XMVectorMultiply(halfLocal, scaleEntityV);
    XMFLOAT3 halfWorld; XMStoreFloat3(&halfWorld, halfWorldV);
    outHalfExtents = halfWorld;
}

std::unique_ptr<Component> ComponentBoxCollider::Clone() const
{
    auto clone = std::make_unique<ComponentBoxCollider>(nullptr);

    clone->m_lastPos = m_lastPos;
    clone->m_center = m_center;
    clone->m_scale = m_scale;
    clone->m_rotation = m_rotation;
    clone->m_size = m_size;
    clone->m_offset = m_offset;
    clone->m_distanceToCenter = m_distanceToCenter;
    clone->m_canRotate = m_canRotate;
    clone->m_globalBounce = m_globalBounce;

    return clone;
}

void ComponentBoxCollider::Serialize(nlohmann::json& j) const
{
    j["type"] = "BoxCollider";
    j["size"] = { m_size.x, m_size.y, m_size.z };
    j["offset"] = { m_offset.x, m_offset.y, m_offset.z };
    j["rotation"] = { m_rotation.x, m_rotation.y, m_rotation.z };
}

void ComponentBoxCollider::Deserialize(const nlohmann::json& j)
{
    if (j.contains("size") && j["size"].is_array() && j["size"].size() == 3) {
        m_size.x = j["size"][0].get<float>();
        m_size.y = j["size"][1].get<float>();
        m_size.z = j["size"][2].get<float>();
    }
    if (j.contains("offset") && j["offset"].is_array() && j["offset"].size() == 3) {
        m_offset.x = j["offset"][0].get<float>();
        m_offset.y = j["offset"][1].get<float>();
        m_offset.z = j["offset"][2].get<float>();
    }
    if (j.contains("rotation") && j["rotation"].is_array() && j["rotation"].size() == 3) {
        m_rotation.x = j["rotation"][0].get<float>();
        m_rotation.y = j["rotation"][1].get<float>();
        m_rotation.z = j["rotation"][2].get<float>();
    }
}

ComponentType* ComponentBoxCollider::GetTag()
{
    m_type = ComponentType::BoxCollider;
    return &m_type;
}