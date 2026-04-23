#include "pch.h"
#include "Transform.h"

Transform::Transform()
{
    m_pos = XMFLOAT3(0.f, 0.f, 0.f);
    m_lastPos = m_pos;
    m_offset = XMFLOAT3(0.f, 0.f, 0.f);
    m_rot = XMFLOAT3(0.f, 0.f, 0.f);
    m_scale = XMFLOAT3(1.f, 1.f, 1.f);
    m_localScale = XMFLOAT3(1.f, 1.f, 1.f);
    m_localQuat = XMFLOAT4(0.f, 0.f, 0.f, 1.f);
    m_parentQuat = XMFLOAT4(0.f, 0.f, 0.f, 1.f);
    XMFLOAT4 worldQuat = GetQuat();
    XMVECTOR qv = XMLoadFloat4(&worldQuat);
    XMStoreFloat3(&mRight, XMVector3Rotate(XMVectorSet(1, 0, 0, 0), qv));
    XMStoreFloat3(&mUp, XMVector3Rotate(XMVectorSet(0, 1, 0, 0), qv));
    XMStoreFloat3(&mLook, XMVector3Rotate(XMVectorSet(0, 0, 1, 0), qv));
    m_dirty = true;
}

void Transform::UpdateAxesFromWorldQuat()
{
    XMFLOAT4 worldQuat = GetQuat();
    XMVECTOR worldQ = XMLoadFloat4(&worldQuat);
    XMVECTOR rightV = XMVector3Rotate(XMVectorSet(1.f, 0.f, 0.f, 0.f), worldQ);
    XMVECTOR upV = XMVector3Rotate(XMVectorSet(0.f, 1.f, 0.f, 0.f), worldQ);
    XMVECTOR lookV = XMVector3Rotate(XMVectorSet(0.f, 0.f, 1.f, 0.f), worldQ);
    XMStoreFloat3(&mRight, rightV);
    XMStoreFloat3(&mUp, upV);
    XMStoreFloat3(&mLook, lookV);
}

XMVECTOR Transform::GetRight()
{
    return XMLoadFloat3(&mRight);
}

void Transform::SetRight(XMVECTOR right)
{
    XMStoreFloat3(&mRight, right);
    m_dirty = true;
}

XMVECTOR Transform::GetUp()
{
    return XMLoadFloat3(&mUp);
}

void Transform::SetUp(XMVECTOR up)
{
    XMStoreFloat3(&mUp, up);
    m_dirty = true;
}

XMVECTOR Transform::GetLook()
{
    return XMLoadFloat3(&mLook);
}

void Transform::SetLook(XMVECTOR look)
{
    XMStoreFloat3(&mLook, look);
}

void Transform::Pitch(float angle)
{
    XMVECTOR R = XMLoadFloat3(&mRight);
    XMMATRIX Rm = XMMatrixRotationAxis(R, angle);

    XMVECTOR upV = XMLoadFloat3(&mUp);
    XMVECTOR lookV = XMLoadFloat3(&mLook);

    XMStoreFloat3(&mUp, XMVector3TransformNormal(upV, Rm));
    XMStoreFloat3(&mLook, XMVector3TransformNormal(lookV, Rm));

    // recompute quats from world orientation
    XMVECTOR Rv = XMLoadFloat3(&mRight);
    XMVECTOR Uv = XMLoadFloat3(&mUp);
    XMVECTOR Lv = XMLoadFloat3(&mLook);
    XMMATRIX rotMat = XMMATRIX(Rv, Uv, Lv, XMVectorSet(0.f, 0.f, 0.f, 1.f));
    XMVECTOR rotQ = XMQuaternionNormalize(XMQuaternionRotationMatrix(rotMat));

    // Since SetQuat expects world orientation, set local = world and parent = identity
    XMFLOAT4 out;
    XMStoreFloat4(&out, rotQ);
    SetQuat(out);

    m_dirty = true;
}

void Transform::RotateY(float angle)
{
    XMMATRIX R = XMMatrixRotationY(angle);

    XMVECTOR rightV = XMLoadFloat3(&mRight);
    XMVECTOR upV = XMLoadFloat3(&mUp);
    XMVECTOR lookV = XMLoadFloat3(&mLook);

    XMStoreFloat3(&mRight, XMVector3TransformNormal(rightV, R));
    XMStoreFloat3(&mUp, XMVector3TransformNormal(upV, R));
    XMStoreFloat3(&mLook, XMVector3TransformNormal(lookV, R));

    XMVECTOR Rv = XMLoadFloat3(&mRight);
    XMVECTOR Uv = XMLoadFloat3(&mUp);
    XMVECTOR Lv = XMLoadFloat3(&mLook);
    XMMATRIX rotMat = XMMATRIX(Rv, Uv, Lv, XMVectorSet(0.f, 0.f, 0.f, 1.f));
    XMVECTOR rotQ = XMQuaternionNormalize(XMQuaternionRotationMatrix(rotMat));
    XMFLOAT4 out; XMStoreFloat4(&out, rotQ);
    SetQuat(out);

    m_dirty = true;
}

XMFLOAT4 Transform::EulerDegreesToQuaternion(float pitchDeg, float yawDeg, float rollDeg)
{
    XMVECTOR q = XMQuaternionRotationRollPitchYaw(
        XMConvertToRadians(pitchDeg), // pitch = rotation autour de X
        XMConvertToRadians(yawDeg),   // yaw   = rotation autour de Y
        XMConvertToRadians(rollDeg)   // roll  = rotation autour de Z
    );
    XMFLOAT4 out;
    XMStoreFloat4(&out, q);
    return out;
}

XMFLOAT3 Transform::GetLocalPosition() const
{
    return XMFLOAT3{ m_pos.x - m_offset.x, m_pos.y - m_offset.y, m_pos.z - m_offset.z };
}

XMFLOAT3 Transform::GetWorldPosition() const
{
    XMVECTOR basePosV;
    XMVECTOR parentQv;
    XMVECTOR parentScaleV = XMVectorSet(1.f, 1.f, 1.f, 0.f);

    if (m_parentTransform)
    {
        XMFLOAT3 parentPos = m_parentTransform->GetWorldPosition();
        basePosV = XMLoadFloat3(&parentPos);
        XMFLOAT4 pq = m_parentTransform->GetQuat();
        parentQv = XMLoadFloat4(&pq);

        XMFLOAT3 parentScaleF = m_parentTransform->GetWorldScale();
        parentScaleV = XMLoadFloat3(&parentScaleF);
    }
    else
    {
        basePosV = XMLoadFloat3(&m_pos);
        parentQv = XMLoadFloat4(&m_parentQuat);
    }

    XMVECTOR offV = XMLoadFloat3(&m_offset);
    XMVECTOR scaledOff = offV * parentScaleV;
    XMVECTOR offRot = XMVector3Rotate(scaledOff, parentQv);
    XMVECTOR world = XMVectorAdd(basePosV, offRot);
    XMFLOAT3 out; XMStoreFloat3(&out, world);
    return out;
}

XMMATRIX Transform::GetWorldMatrix() const
{
    XMFLOAT3 parentPosF;
    XMFLOAT4 parentQuatF;

    if (m_parentTransform)
    {
        parentPosF = m_parentTransform->GetWorldPosition();
        parentQuatF = m_parentTransform->GetQuat();
    }
    else
    {
        parentPosF = m_pos;
        parentQuatF = m_parentQuat;
    }

    XMVECTOR parentPos = XMLoadFloat3(&parentPosF);
    XMVECTOR parentQv = XMLoadFloat4(&parentQuatF);

    XMVECTOR offV = XMLoadFloat3(&m_offset);
    XMFLOAT3 parentScaleF = m_parentTransform ? m_parentTransform->GetWorldScale() : XMFLOAT3{ 1.f,1.f,1.f };
    XMVECTOR parentScaleV = XMLoadFloat3(&parentScaleF);
    XMVECTOR offRot = XMVector3Rotate(offV * parentScaleV, parentQv);
    XMVECTOR worldPos = XMVectorAdd(parentPos, offRot);
    XMFLOAT3 wp; XMStoreFloat3(&wp, worldPos);

    XMVECTOR localQ = XMLoadFloat4(&m_localQuat);
    XMVECTOR worldQ = XMQuaternionNormalize(XMQuaternionMultiply(parentQv, localQ));
    XMFLOAT3 worldScaleF = GetWorldScale();
    XMVECTOR worldScaleV = XMLoadFloat3(&worldScaleF);

    XMFLOAT4 wq; XMStoreFloat4(&wq, worldQ);

    XMMATRIX S = XMMatrixScalingFromVector(worldScaleV);
    XMMATRIX R = XMMatrixRotationQuaternion(worldQ);
    XMMATRIX T = XMMatrixTranslation(wp.x, wp.y, wp.z);

    return S * R * T;
}

XMFLOAT3 Transform::GetLastLocalPosition() const
{
    return XMFLOAT3{ m_lastPos.x - m_offset.x, m_lastPos.y - m_offset.y, m_lastPos.z - m_offset.z };
}

const XMFLOAT3& Transform::GetLastWorldPosition() const
{
    return m_lastPos;
}

void Transform::SetLastLocalPosition(const XMFLOAT3& pos)
{
    m_lastPos = XMFLOAT3{ pos.x + m_offset.x, pos.y + m_offset.y, pos.z + m_offset.z };
}

void Transform::SetLastWorldPosition(const XMFLOAT3& pos)
{
    m_lastPos = pos;
}

const XMMATRIX Transform::GetMatrixPosition() const
{
    return XMMatrixTranslation(m_pos.x, m_pos.y, m_pos.z);
}

void Transform::SetPosition(XMFLOAT2 pos)
{
    SaveLastPosition();
    m_pos.x = pos.x;
    m_pos.y = pos.y;
    m_dirty = true;
}

void Transform::SetPosition(XMFLOAT3 pos)
{
    SaveLastPosition();
    m_pos = pos;
    m_dirty = true;
}

void Transform::SetPosition(float x, float y, float z)
{
    SaveLastPosition();

    m_pos = XMFLOAT3{ x, y, z };
    m_dirty = true;
}

void Transform::SetPosition(FXMVECTOR pos)
{
    XMFLOAT3 temp;
    XMStoreFloat3(&temp, pos);
    SetPosition(temp);
}

const XMFLOAT3& Transform::GetOffset() const
{
    return m_offset;
}

void Transform::SetOffset(const XMFLOAT3& offset)
{
    SaveLastPosition();
    m_offset = offset;
    m_dirty = true;
}
void Transform::SetOffset(float x, float y, float z)
{
    SetOffset(XMFLOAT3(x, y, z));
}

void Transform::SetOffsetFromDirectionPoint(const XMFLOAT3& direction, const XMFLOAT3& pivot, float distance, bool directionIsLocal)
{
    SaveLastPosition();

    XMVECTOR dirV = XMLoadFloat3(&direction);
    dirV = XMVector3Normalize(dirV);

    if (directionIsLocal)
    {
        XMFLOAT4 worldQuat = GetQuat();
        XMVECTOR worldQ = XMLoadFloat4(&worldQuat);
        dirV = XMVector3Rotate(dirV, worldQ);
        dirV = XMVector3Normalize(dirV);
    }

    XMVECTOR pivotV = XMLoadFloat3(&pivot);
    XMVECTOR targetWorld = pivotV + dirV * distance;

    XMVECTOR posV = XMLoadFloat3(&m_pos);
    XMVECTOR offsetWorld = targetWorld - posV;

    XMVECTOR parentQ = XMLoadFloat4(&m_parentQuat);
    XMVECTOR invParent = XMQuaternionInverse(parentQ);
    XMVECTOR localOffset = XMVector3Rotate(offsetWorld, invParent);

    XMFLOAT3 out;
    XMStoreFloat3(&out, localOffset);
    m_offset = out;

    m_dirty = true;
}

const XMFLOAT3& Transform::GetRotation() const
{
    return m_rot;
}

const XMMATRIX Transform::GetMatrixRotation() const
{
    return XMMatrixRotationX(m_rot.x) * XMMatrixRotationY(m_rot.y) * XMMatrixRotationZ(m_rot.z);
}

XMFLOAT4 Transform::GetQuat() const
{
    XMVECTOR parentQ;
    if (m_parentTransform)
    {
        XMFLOAT4 parentQuatF = m_parentTransform->GetQuat();
        parentQ = XMLoadFloat4(&parentQuatF);
    }
    else
    {
        parentQ = XMLoadFloat4(&m_parentQuat);
    }

    XMVECTOR localQ = XMLoadFloat4(&m_localQuat);
    XMVECTOR worldQ = XMQuaternionNormalize(XMQuaternionMultiply(parentQ, localQ));

    XMFLOAT4 out; XMStoreFloat4(&out, worldQ);
    return out;
}


void Transform::SetQuat(float x, float y, float z, float w)
{
    XMFLOAT4 q{ x, y, z, w };
    XMVECTOR qv = XMLoadFloat4(&q);
    qv = XMQuaternionNormalize(qv);
    XMFLOAT4 local; XMStoreFloat4(&local, qv);
    m_localQuat = local;
    m_parentQuat = XMFLOAT4{ 0.f, 0.f, 0.f, 1.f };

    UpdateAxesFromWorldQuat();
    m_dirty = true;
}

void Transform::SetQuat(const XMFLOAT4 q)
{
    XMVECTOR qv = XMLoadFloat4(&q);
    qv = XMQuaternionNormalize(qv);
    XMFLOAT4 local; XMStoreFloat4(&local, qv);
    m_localQuat = local;
    m_parentQuat = XMFLOAT4{ 0.f, 0.f, 0.f, 1.f };

    UpdateAxesFromWorldQuat();
    m_dirty = true;
}

// Local rotation API (rotation relative au parent)
const XMFLOAT4& Transform::LocalRotation() const
{
    return m_localQuat;
}

void Transform::SetLocalRotation(const XMFLOAT4& q)
{
    XMVECTOR qv = XMLoadFloat4(&q);
    qv = XMQuaternionNormalize(qv);
    XMFLOAT4 out; XMStoreFloat4(&out, qv);
    m_localQuat = out;

    // recompute axes from new world quat (parent * local)
    UpdateAxesFromWorldQuat();
    m_dirty = true;
}

void Transform::SetLocalRotationDegrees(XMFLOAT3 eulerDegrees)
{
    XMVECTOR q = XMQuaternionRotationRollPitchYaw(
        XMConvertToRadians(eulerDegrees.x),
        XMConvertToRadians(eulerDegrees.y),
        XMConvertToRadians(eulerDegrees.z)
    );
    q = XMQuaternionNormalize(q);
    XMFLOAT4 out;
    XMStoreFloat4(&out, q);
    SetLocalRotation(out);
}

void Transform::AddLocalRotation(const XMFLOAT4& q)
{
    XMVECTOR qCurr = XMLoadFloat4(&m_localQuat);
    XMVECTOR qAdd = XMLoadFloat4(&q);
    qAdd = XMQuaternionNormalize(qAdd);

    XMVECTOR qRes = XMQuaternionNormalize(XMQuaternionMultiply(qAdd, qCurr));
    XMFLOAT4 out; XMStoreFloat4(&out, qRes);
    m_localQuat = out;

    UpdateAxesFromWorldQuat();
    m_dirty = true;
}

void Transform::AddLocalRotation(const XMFLOAT3& eulerDegrees)
{
    XMVECTOR deltaQuat = XMQuaternionRotationRollPitchYaw(
        XMConvertToRadians(eulerDegrees.x),
        XMConvertToRadians(eulerDegrees.y),
        XMConvertToRadians(eulerDegrees.z)
    );
    deltaQuat = XMQuaternionNormalize(deltaQuat);

    XMVECTOR currentQuat = XMLoadFloat4(&m_localQuat);
    XMVECTOR result = XMQuaternionNormalize(XMQuaternionMultiply(deltaQuat, currentQuat));

    XMFLOAT4 out;
    XMStoreFloat4(&out, result);
    SetLocalRotation(out);
}

XMFLOAT4 Transform::GetLocalRotationQuaternion() const
{
    return m_localQuat;
}

void Transform::SetParentRotation(const XMFLOAT4& q)
{
    XMVECTOR qv = XMLoadFloat4(&q);
    qv = XMQuaternionNormalize(qv);
    XMFLOAT4 out; XMStoreFloat4(&out, qv);
    m_parentQuat = out;

    // recompute axes from new world quat
    UpdateAxesFromWorldQuat();
    m_dirty = true;
}

XMFLOAT4 Transform::GetParentRotation() const
{
    return m_parentQuat;
}

const XMFLOAT3& Transform::GetScale() const
{
    return m_scale;
}

const XMMATRIX Transform::GetMatrixScale() const
{
    // combine base scale and localScale
    return XMMatrixScaling(m_scale.x * m_localScale.x, m_scale.y * m_localScale.y, m_scale.z * m_localScale.z);
}

XMFLOAT3 Transform::GetWorldScale() const
{
    // combine parent world scale, base scale and localScale
    XMFLOAT3 combinedLocal = XMFLOAT3{ m_scale.x * m_localScale.x, m_scale.y * m_localScale.y, m_scale.z * m_localScale.z };

    if (m_parentTransform)
    {
        XMFLOAT3 parentWorld = m_parentTransform->GetWorldScale();
        return XMFLOAT3{ parentWorld.x * combinedLocal.x, parentWorld.y * combinedLocal.y, parentWorld.z * combinedLocal.z };
    }
    return combinedLocal;
}

// --- LocalScale API implementation ---
const XMFLOAT3& Transform::GetLocalScale() const
{
    return m_localScale;
}

void Transform::SetLocalScale(const XMFLOAT3& s)
{
    m_localScale = s;
    m_dirty = true;
}

void Transform::SetLocalScale(float x, float y, float z)
{
    SetLocalScale(XMFLOAT3(x, y, z));
}

void Transform::SetLocalScale(float uniform)
{
    SetLocalScale(XMFLOAT3(uniform, uniform, uniform));
}

void Transform::UniformLocalScale(float s)
{
    SetLocalScale(s);
}
// ---------------------------------------

void Transform::SetScale(float x, float y, float z)
{
    m_scale = XMFLOAT3(x, y, z);
    m_dirty = true;
}

void Transform::SetScale(float homogeneScale)
{
    m_scale = XMFLOAT3(homogeneScale, homogeneScale, homogeneScale);
    m_dirty = true;
}

void Transform::SetScale(const XMFLOAT3& s)
{
    m_scale = s;
    m_dirty = true;
}

void Transform::UniformScale(float s)
{
    m_scale = XMFLOAT3(s, s, s);
    m_dirty = true;
}

void Transform::SetScale(XMFLOAT2 s)
{
    SetScale(XMFLOAT3(s.x, s.y, 1.f));
}


void Transform::LocalTranslate(Direction dir, float distance, float deltaTime)
{
    XMFLOAT4 worldQuat = GetQuat();
    XMVECTOR worldQ = XMLoadFloat4(&worldQuat);
    XMVECTOR forward = XMVector3Rotate(XMVectorSet(0, 0, 1, 0), worldQ);
    XMVECTOR right   = XMVector3Rotate(XMVectorSet(1, 0, 0, 0), worldQ);
    XMVECTOR up      = XMVector3Rotate(XMVectorSet(0, 1, 0, 0), worldQ);
    XMVECTOR newdelta = XMVectorZero();

    switch (dir)
    {
    case Direction::Forward:  newdelta = forward * distance; break; 
    case Direction::Backward: newdelta = forward * -distance; break;
    case Direction::Right:    newdelta = right * distance; break;
    case Direction::Left:     newdelta = right * -distance; break;
    case Direction::Up:       newdelta = up * distance; break;
    case Direction::Down:     newdelta = up * -distance; break;
    }

    XMFLOAT3 deltaFloat3;
    XMStoreFloat3(&deltaFloat3, newdelta);
    Translate(deltaFloat3, deltaTime);
}

void Transform::GoForward(float distance, float deltaTime)
{
    LocalTranslate(Direction::Forward, distance, deltaTime);
}

void Transform::GoLeft(float distance, float deltaTime)
{
    LocalTranslate(Direction::Left, distance, deltaTime);
}

void Transform::GoRight(float distance, float deltaTime)
{
    LocalTranslate(Direction::Right, distance, deltaTime);
}

void Transform::GoBackward(float distance, float deltaTime)
{
    LocalTranslate(Direction::Backward, distance, deltaTime);
}

void Transform::GoUp(float distance, float deltaTime)
{
    LocalTranslate(Direction::Up, distance, deltaTime);
}

void Transform::GoDown(float distance, float deltaTime)
{
    LocalTranslate(Direction::Down, distance, deltaTime);
}

void Transform::Translate(const XMFLOAT3& delta, float deltaTime)
{
    SaveLastPosition();
    m_pos.x += delta.x * deltaTime;
    m_pos.y += delta.y * deltaTime;
    m_pos.z += delta.z * deltaTime;
    m_dirty = true;
}

void Transform::Translate(const XMFLOAT2& delta, float deltaTime)
{
    SaveLastPosition();
    m_pos.x += delta.x * deltaTime;
    m_pos.y += delta.y * deltaTime;
    m_dirty = true;
}

void Transform::Rotate(const XMFLOAT3& delta, float deltaTime)
{
    m_rot.x += delta.x * deltaTime;
    m_rot.y += delta.y * deltaTime;
    m_rot.z += delta.z * deltaTime;

    XMVECTOR q = XMQuaternionRotationRollPitchYaw(m_rot.x, m_rot.y, m_rot.z);
    XMFLOAT4 out; XMStoreFloat4(&out, q);
    // treat this as local rotation change
    SetLocalRotation(out);

    m_dirty = true;
}

void Transform::GoToDirection(const XMFLOAT3 direction, float distance, float deltaTime)
{
    XMVECTOR dirV = XMLoadFloat3(&direction);
    dirV = XMVector3Normalize(dirV);
    XMVECTOR delta = dirV * distance; // velocity (units/sec)
    XMFLOAT3 deltaFloat3;
    XMStoreFloat3(&deltaFloat3, delta);
    Translate(deltaFloat3, deltaTime);
}

void Transform::GoToPostion(const XMFLOAT3 pos, float deltaTime)
{
    // Move toward target by fraction dt (i.e. displacement = (pos - cur) * dt).
    // We pass the per-second "velocity" = (pos - cur), then Translate will multiply by dt.
    XMFLOAT3 dif = { pos.x - m_pos.x, pos.y - m_pos.y, pos.z - m_pos.z };
    Translate(dif, deltaTime);
}

void Transform::SlowDow(const XMFLOAT3 pos, float m, float deltaTime)
{
    XMFLOAT3 dif = { pos.x - m_pos.x, pos.y - m_pos.y, pos.z - m_pos.z };
    XMFLOAT3 dir = { dif.x * m, dif.y * m, dif.z * m };
    Translate(dir, deltaTime);
}

void Transform::LookAt(const XMFLOAT3 target)
{
    XMVECTOR eyePos = XMLoadFloat3(&m_pos);
    XMVECTOR targetPos = XMLoadFloat3(&target);
    XMVECTOR upDir = XMVectorSet(0, 1, 0, 0);
    XMMATRIX lookAtMatrix = XMMatrixLookAtLH(eyePos, targetPos, upDir);
    XMMATRIX invLookAt = XMMatrixInverse(nullptr, lookAtMatrix);
    XMVECTOR rotQuat = XMQuaternionRotationMatrix(invLookAt);

    XMFLOAT4 out;
    XMStoreFloat4(&out, rotQuat);
    // set as local rotation (keeps parent as-is)
    SetLocalRotation(out);

    XMVECTOR axis;
    float angle;
    XMQuaternionToAxisAngle(&axis, &angle, rotQuat);
    XMFLOAT3 axisFloat3;
    XMStoreFloat3(&axisFloat3, axis);
    m_rot = XMFLOAT3(axisFloat3.x * angle, axisFloat3.y * angle, axisFloat3.z * angle);
}

void Transform::ResetAll()
{
    SaveLastPosition();

    m_pos = XMFLOAT3(0, 0, 0);
    m_rot = XMFLOAT3(0, 0, 0);
    m_scale = XMFLOAT3(1, 1, 1);
    m_localScale = XMFLOAT3(1, 1, 1);
    m_localQuat = XMFLOAT4(0, 0, 0, 1);
    m_parentQuat = XMFLOAT4(0, 0, 0, 1);
    m_dirty = true;
}

void Transform::OrbitAroundAxis(const XMFLOAT3& center, const XMFLOAT3& axis, float radius, float angularSpeed, float dt)
{
    m_orbitAngle += angularSpeed * dt;

    XMVECTOR p = { m_pos.x * axis.x, m_pos.y * axis.y, m_pos.z * axis.z, };

    XMVECTOR centerVec = XMLoadFloat3(&center);
    XMVECTOR axisVec = XMLoadFloat3(&axis);
    XMVECTOR offset = XMVectorSet(radius, 0, 0, 0);
    XMMATRIX rotation = XMMatrixRotationAxis(axisVec, m_orbitAngle);
    XMVECTOR newPos = centerVec + XMVector3Transform(offset, rotation) + p;

    SaveLastPosition();

    XMStoreFloat3(&m_pos, newPos);
}

void Transform::LocalOscillation(const XMFLOAT3& axis, float amplitude, float frequency, float time, float deltaTime)
{
    XMVECTOR axisVec = XMLoadFloat3(&axis);

    m_oscTime += time;
    float phase = frequency * m_oscTime;
    float newOsc = sinf(phase) * amplitude;

    if (!m_oscInitialized)
    {
        m_prevOsc = newOsc;
        m_oscInitialized = true;
    }

    float deltaOsc = newOsc - m_prevOsc;
    m_prevOsc = newOsc;

    XMFLOAT4 worldQuat = GetQuat();
    XMVECTOR parentQ = XMLoadFloat4(&worldQuat);
    XMVECTOR worldAxis = XMVector3Rotate(axisVec, parentQ);

    XMVECTOR deltaVec = worldAxis * deltaOsc; // displacement for this frame

    XMFLOAT3 deltaFloat3;
    XMStoreFloat3(&deltaFloat3, deltaVec);

    if (deltaTime > 1e-6f)
    {
        // convert displacement -> per-second velocity so Translate applies dt once
        XMFLOAT3 vel = { deltaFloat3.x / deltaTime, deltaFloat3.y / deltaTime, deltaFloat3.z / deltaTime };
        Translate(vel, deltaTime);
    }
    else
    {
        // fallback: apply displacement directly
        Translate(deltaFloat3, 1.0f);
    }
}

void Transform::WorldOscillation(const XMFLOAT3& axis, float amplitude, float frequency, float time, float deltaTime)
{
    XMVECTOR axisVec = XMLoadFloat3(&axis);

    m_oscTime += time;
    float phase = frequency * m_oscTime;
    float newOsc = sinf(phase) * amplitude;

    if (!m_oscInitialized)
    {
        m_prevOsc = newOsc;
        m_oscInitialized = true;
    }
    float deltaOsc = newOsc - m_prevOsc;
    m_prevOsc = newOsc;

    XMVECTOR deltaVec = axisVec * deltaOsc;
    XMFLOAT3 deltaFloat3;
    XMStoreFloat3(&deltaFloat3, deltaVec);

    if (deltaTime > 1e-6f)
    {
        XMFLOAT3 vel = { deltaFloat3.x / deltaTime, deltaFloat3.y / deltaTime, deltaFloat3.z / deltaTime };
        Translate(vel, deltaTime);
    }
    else
    {
        Translate(deltaFloat3, 1.0f);
    }
}

void Transform::SetPositionNoRecord(const XMFLOAT3& pos)
{
    // Make GetWorldPosition() return exactly 'pos' by setting m_pos so that
    // m_pos + rotate(m_offset, parentQuat) == pos
    XMVECTOR desired = XMLoadFloat3(&pos);
    XMVECTOR parentQ = XMLoadFloat4(&m_parentQuat);
    XMVECTOR offV = XMLoadFloat3(&m_offset);
    XMVECTOR offRot = XMVector3Rotate(offV, parentQ);
    XMVECTOR basePos = desired - offRot;
    XMFLOAT3 bp; XMStoreFloat3(&bp, basePos);
    m_pos = bp;
    m_dirty = true;
}

XMFLOAT3 Transform::GetPositionNoRecord() const
{
    XMVECTOR basePos = XMLoadFloat3(&m_pos);
    XMVECTOR parentQ = XMLoadFloat4(&m_parentQuat);
    XMVECTOR offV = XMLoadFloat3(&m_offset);
    XMVECTOR offRot = XMVector3Rotate(offV, parentQ);
    XMVECTOR world = basePos + offRot;
    XMFLOAT3 out; XMStoreFloat3(&out, world);
    return out;
}

void Transform::SetParentTransform(Transform* parent)
{
    m_parentTransform = parent;
}

Transform* Transform::GetParentTransform() const
{
    return m_parentTransform;
}

void Transform::SetRotationDegrees(float xDeg, float yDeg, float zDeg)
{
    m_rot.x = XMConvertToRadians(xDeg);
    m_rot.y = XMConvertToRadians(yDeg);
    m_rot.z = XMConvertToRadians(zDeg);

    XMVECTOR q = XMQuaternionRotationRollPitchYaw(m_rot.x, m_rot.y, m_rot.z);
    XMFLOAT4 out; XMStoreFloat4(&out, q);
    SetLocalRotation(out);
}

void Transform::SetRotationDegrees(XMFLOAT3 rot)
{
    SetRotationDegrees(rot.x, rot.y, rot.z);
}

void Transform::SaveLastPosition()
{
    m_lastPos = m_pos;
    // keep last as world: include rotated offset
    XMVECTOR parentQ = XMLoadFloat4(&m_parentQuat);
    XMVECTOR offV = XMLoadFloat3(&m_offset);
    XMVECTOR offRot = XMVector3Rotate(offV, parentQ);
    XMVECTOR wp = XMLoadFloat3(&m_pos);
    wp = XMVectorAdd(wp, offRot);
    XMStoreFloat3(&m_lastPos, wp);
}

void Transform::SetRotation(const XMFLOAT3& r)
{
    m_rot = r;

    XMVECTOR q = XMQuaternionRotationRollPitchYaw(m_rot.x, m_rot.y, m_rot.z);
    q = XMQuaternionNormalize(q);

    XMFLOAT4 localQ;
    XMStoreFloat4(&localQ, q);

    SetLocalRotation(localQ);

    m_dirty = true;
}

void Transform::SetRotation(float x, float y, float z)
{
    SetRotation(XMFLOAT3(x, y, z));
}

void Transform::RotateAroundWorldAxisKeepChildrenOrientation(Entity* owner, const XMFLOAT3& axis, float degrees)
{
    if (!owner) return;

    // 1) sauvegarder quaternions MONDE et positions MONDE des enfants
    std::vector<XMFLOAT4> childrenWorldRotBefore;
    std::vector<XMFLOAT3> childrenWorldPosBefore;
    std::vector<Entity*> children = owner->GetChildren();
    childrenWorldRotBefore.reserve(children.size());
    childrenWorldPosBefore.reserve(children.size());

    for (Entity* c : children) {
        if (c) {
            childrenWorldRotBefore.push_back(c->m_transform.GetQuat());
            childrenWorldPosBefore.push_back(c->m_transform.GetWorldPosition());
        }
        else {
            childrenWorldRotBefore.push_back(XMFLOAT4{ 0.f,0.f,0.f,1.f });
            childrenWorldPosBefore.push_back(XMFLOAT3{ 0.f,0.f,0.f });
        }
    }

    // 2) construire le quaternion delta (espace monde)
    XMVECTOR axisV = XMLoadFloat3(&axis);
    axisV = XMVector3Normalize(axisV);
    float rad = XMConvertToRadians(degrees);
    XMVECTOR deltaQ = XMQuaternionRotationAxis(axisV, rad);
    deltaQ = XMQuaternionNormalize(deltaQ);

    // parent world pos/quat avant changement
    XMFLOAT4 parentWorldOldF = GetQuat();
    XMVECTOR parentWorldOldV = XMLoadFloat4(&parentWorldOldF);
    XMFLOAT3 parentWorldPosF = GetWorldPosition();
    XMVECTOR parentWorldPosV = XMLoadFloat3(&parentWorldPosF);

    // 3) calcul parent monde new = delta * parentOld
    XMVECTOR parentWorldNewV = XMQuaternionNormalize(XMQuaternionMultiply(deltaQ, parentWorldOldV));
    XMFLOAT4 parentWorldNewF; XMStoreFloat4(&parentWorldNewF, parentWorldNewV);

    // appliquer la rotation monde sur le parent (respecte présence d'un grand-parent)
    if (owner->HasParent()) {
        XMFLOAT4 grandWorldF = owner->GetParent()->m_transform.GetQuat();
        XMVECTOR grandWorldV = XMLoadFloat4(&grandWorldF);
        XMVECTOR invGrand = XMQuaternionInverse(grandWorldV);
        XMVECTOR parentLocalV = XMQuaternionNormalize(XMQuaternionMultiply(invGrand, parentWorldNewV));
        XMFLOAT4 parentLocalF; XMStoreFloat4(&parentLocalF, parentLocalV);
        SetLocalRotation(parentLocalF);
        SetParentRotation(grandWorldF);
    }
    else {
        SetQuat(parentWorldNewF); // pas de parent -> SetQuat = rotation monde
    }

    // 4) récupérer parent world mis à jour
    XMFLOAT4 parentWorldNowF = GetQuat();
    XMVECTOR parentWorldNowV = XMLoadFloat4(&parentWorldNowF);
    XMFLOAT3 parentWorldNowPosF = GetWorldPosition();
    XMVECTOR parentWorldNowPosV = XMLoadFloat3(&parentWorldNowPosF);

    // construire matrice monde du parent APRES changement et son inverse
    XMMATRIX parentWorldMat = GetWorldMatrix();
    XMMATRIX invParentWorldMat = XMMatrixInverse(nullptr, parentWorldMat);

    // 5) pour chaque enfant : calculer nouvelle position MONDE (rotation autour du parent),
    //    puis obtenir position locale via inverse matrice et restaurer rotation locale
    for (size_t i = 0; i < children.size(); ++i)
    {
        Entity* c = children[i];
        if (!c) continue;

        // position MONDE avant
        XMVECTOR childWorldBeforePosV = XMLoadFloat3(&childrenWorldPosBefore[i]);

        // new pos MONDE = parentPosAfter + rotate(childBeforePos - parentPosBefore, delta)
        XMVECTOR rel = XMVectorSubtract(childWorldBeforePosV, parentWorldPosV);
        XMVECTOR relRot = XMVector3Rotate(rel, deltaQ);
        XMVECTOR childWorldAfterPosV = XMVectorAdd(parentWorldNowPosV, relRot);

        // convertir position MONDE en position LOCALE (espace parent after)
        XMVECTOR childLocalPosV = XMVector3TransformCoord(childWorldAfterPosV, invParentWorldMat);

        XMFLOAT3 childLocalPosF; XMStoreFloat3(&childLocalPosF, childLocalPosV);
        c->m_transform.SetOffset(childLocalPosF);

        // restaurer la rotation MONDE de l'enfant en recalculant sa rotation LOCALE
        XMVECTOR childWorldBeforeRotV = XMLoadFloat4(&childrenWorldRotBefore[i]);
        XMVECTOR invParentNowV = XMQuaternionInverse(parentWorldNowV);
        XMVECTOR localNewV = XMQuaternionNormalize(XMQuaternionMultiply(invParentNowV, childWorldBeforeRotV));
        XMFLOAT4 localNewF; XMStoreFloat4(&localNewF, localNewV);
        c->m_transform.SetLocalRotation(localNewF);
    }
}

void Transform::SetWorldRotation(const XMFLOAT4& worldQuat)
{
    // worldQuat = rotation cible en espace monde
    XMVECTOR wq = XMLoadFloat4(&worldQuat);

    // récupérer la rotation monde du parent (ou la rotation stockée si pas de parent réel)
    XMVECTOR parentQv;
    if (m_parentTransform) {
        XMFLOAT4 parentQuatF = m_parentTransform->GetQuat();
        parentQv = XMLoadFloat4(&parentQuatF);
    }
    else {
        parentQv = XMLoadFloat4(&m_parentQuat);
    }

    XMVECTOR invParent = XMQuaternionInverse(parentQv);
    XMVECTOR localQv = XMQuaternionNormalize(XMQuaternionMultiply(invParent, wq));
    XMFLOAT4 local; XMStoreFloat4(&local, localQv);

    SetLocalRotation(local);
}

XMFLOAT3 Transform::GetPosition() const
{
    return GetWorldPosition();
}

XMFLOAT3 Transform::GetPositionForward(float distance) const
{
    XMFLOAT3 wp = GetWorldPosition();

    XMFLOAT4 q = GetQuat();
    XMVECTOR qv = XMLoadFloat4(&q);

    XMVECTOR forwardV = XMVector3Rotate(XMVectorSet(0.f, 0.f, 1.f, 0.f), qv);
    forwardV = XMVector3Normalize(forwardV);

    XMFLOAT3 f; XMStoreFloat3(&f, forwardV);

    return XMFLOAT3{ wp.x + f.x * distance, wp.y + f.y * distance, wp.z + f.z * distance };
}

XMFLOAT3 Transform::GetForwardFromEntity()
{
    XMFLOAT4 quat = GetQuat();
    XMVECTOR qv = XMLoadFloat4(&quat);

    XMVECTOR forwardV = XMVector3Rotate(
        XMVectorSet(0.f, 0.f, 1.f, 0.f),
        qv
    );

    forwardV = XMVector3Normalize(forwardV);

    XMFLOAT3 forward;
    XMStoreFloat3(&forward, forwardV);

    return forward;
}