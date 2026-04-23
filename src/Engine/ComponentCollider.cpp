#include "pch.h"
#include "ComponentCollider.h"

static Entity tempEntity;

static std::pair<XMFLOAT3, XMFLOAT3> ComputeEntityAABB(const Entity* e)
{

    if (!e) return { XMFLOAT3{0.f,0.f,0.f}, XMFLOAT3{0.f,0.f,0.f} };

    if (e->HasComponent<ComponentBoxCollider>())
    {
        return e->GetComponent<ComponentBoxCollider>()->ComputeWorldAABB();
    }

    if (e->HasComponent<ComponentSphereCollider>())
    {
        auto pairSphere = e->GetComponent<ComponentSphereCollider>()->ComputeWorldSphere();
        XMFLOAT3 c = pairSphere.first;
        float r = pairSphere.second;
        return { XMFLOAT3{ c.x - r, c.y - r, c.z - r }, XMFLOAT3{ c.x + r, c.y + r, c.z + r } };
    }

    if (e->HasComponent<ComponentMeshCollider>())
    {
        auto mc = e->GetComponent<ComponentMeshCollider>();
        if (mc && !mc->m_generatedBoxes.empty())
        {
            bool first = true;
            XMFLOAT3 mn{}, mx{};
            for (Entity* be : mc->m_generatedBoxes)
            {
                if (!be) continue;
                auto a = be->GetComponent<ComponentBoxCollider>()->ComputeWorldAABB();
                if (first)
                {
                    mn = a.first; mx = a.second; first = false;
                }
                else
                {
                    mn.x = XMMin(mn.x, a.first.x); mn.y = XMMin(mn.y, a.first.y); mn.z = XMMin(mn.z, a.first.z);
                    mx.x = XMMax(mx.x, a.second.x); mx.y = XMMax(mx.y, a.second.y); mx.z = XMMax(mx.z, a.second.z);
                }
            }
            if (!first) return { mn, mx };
        }

        if (mc && !mc->m_vertices.empty())
        {
            XMFLOAT3 mn{ std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity(), std::numeric_limits<float>::infinity() };
            XMFLOAT3 mx{ -std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity(), -std::numeric_limits<float>::infinity() };
            for (const XMFLOAT3& v : mc->m_vertices)
            {
                mn.x = XMMin(mn.x, v.x); mn.y = XMMin(mn.y, v.y); mn.z = XMMin(mn.z, v.z);
                mx.x = XMMax(mx.x, v.x); mx.y = XMMax(mx.y, v.y); mx.z = XMMax(mx.z, v.z);
            }
            XMFLOAT3 wp = e->m_transform.GetWorldPosition();
            mn.x += wp.x; mn.y += wp.y; mn.z += wp.z;
            mx.x += wp.x; mx.y += wp.y; mx.z += wp.z;
            return { mn, mx };
        }
    }

    XMFLOAT3 p = e->m_transform.GetWorldPosition();
    const float eps = 0.001f;
    return { XMFLOAT3{p.x - eps, p.y - eps, p.z - eps}, XMFLOAT3{p.x + eps, p.y + eps, p.z + eps} };
}

static float GetBoundingSphereRadius(const Entity* e)
{
    auto aabb = ComputeEntityAABB(e);
    XMFLOAT3 size{ aabb.second.x - aabb.first.x, aabb.second.y - aabb.first.y, aabb.second.z - aabb.first.z };
    float maxAxis = XMMax(XMMax( size.x, size.y), size.z);
    return maxAxis * 0.5f;
}

static XMFLOAT3 GetWorldCenter(const Entity* e)
{
    auto aabb = ComputeEntityAABB(e);
    return XMFLOAT3{ (aabb.first.x + aabb.second.x) * 0.5f,
                     (aabb.first.y + aabb.second.y) * 0.5f,
                     (aabb.first.z + aabb.second.z) * 0.5f };
}

static bool EarlyRejectByCenterDistance(const Entity* a, const Entity* b)
{
    if (!a || !b) return true;

    XMFLOAT3 ca = GetWorldCenter(a);
    XMFLOAT3 cb = GetWorldCenter(b);

    XMVECTOR va = XMLoadFloat3(&ca);
    XMVECTOR vb = XMLoadFloat3(&cb);
    XMVECTOR diff = va - vb;
    float dist2 = XMVectorGetX(XMVector3LengthSq(diff));

    float ra = GetBoundingSphereRadius(a);
    float rb = GetBoundingSphereRadius(b);
    float rsum = ra + rb;

    return dist2 > rsum * rsum;
}

static bool ComputeOBBMTV(const ComponentBoxCollider* A, const ComponentBoxCollider* B, XMFLOAT3& outNormal, float& outPenetration)
{
    if (!A || !B) return false;

    // Récupérer OBBs
    XMFLOAT3 CA; XMFLOAT3 axesA[3]; XMFLOAT3 halfA;
    XMFLOAT3 CB; XMFLOAT3 axesB[3]; XMFLOAT3 halfB;
    A->ComputeWorldOBB(CA, axesA, halfA);
    B->ComputeWorldOBB(CB, axesB, halfB);

    XMVECTOR cA = XMLoadFloat3(&CA);
    XMVECTOR cB = XMLoadFloat3(&CB);
    XMVECTOR tVworld = cB - cA;

    // axes as XMVECTOR (unit) - normaliser pour sécurité
    XMVECTOR Ai[3];
    Ai[0] = XMVector3Normalize(XMLoadFloat3(&axesA[0]));
    Ai[1] = XMVector3Normalize(XMLoadFloat3(&axesA[1]));
    Ai[2] = XMVector3Normalize(XMLoadFloat3(&axesA[2]));

    XMVECTOR Bj[3];
    Bj[0] = XMVector3Normalize(XMLoadFloat3(&axesB[0]));
    Bj[1] = XMVector3Normalize(XMLoadFloat3(&axesB[1]));
    Bj[2] = XMVector3Normalize(XMLoadFloat3(&axesB[2]));

    float a[3] = { fabsf(halfA.x), fabsf(halfA.y), fabsf(halfA.z) };
    float b[3] = { fabsf(halfB.x), fabsf(halfB.y), fabsf(halfB.z) };

    // Rotation matrix R_ij = Ai dot Bj
    float R_[3][3];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            R_[i][j] = XMVectorGetX(XMVector3Dot(Ai[i], Bj[j]));

    // t expressed in A frame: tA[i] = dot(t, Ai)
    float tA[3];
    for (int i = 0; i < 3; ++i)
        tA[i] = XMVectorGetX(XMVector3Dot(tVworld, Ai[i]));

    // absolute R with epsilon
    const float EPS = 1e-6f;
    float absR[3][3];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            absR[i][j] = fabsf(R_[i][j]) + EPS;

    // keep minimal overlap axis
    float minOverlap = FLT_MAX;
    XMVECTOR minAxisV = XMVectorZero();

    auto testAxisA = [&](int i) -> bool {
        float ra = a[i];
        float rb = b[0] * absR[i][0] + b[1] * absR[i][1] + b[2] * absR[i][2];
        float dist = fabsf(tA[i]);
        float overlap = ra + rb - dist;
        if (overlap < 0.f) return false;
        if (overlap < minOverlap)
        {
            minOverlap = overlap;
            float s = (tA[i] < 0.f) ? -1.f : 1.f;
            minAxisV = Ai[i] * s;
        }
        return true;
    };

    auto testAxisB = [&](int j) -> bool {
        float tB = XMVectorGetX(XMVector3Dot(tVworld, Bj[j]));
        float ra = a[0] * absR[0][j] + a[1] * absR[1][j] + a[2] * absR[2][j];
        float rb = b[j];
        float dist = fabsf(tB);
        float overlap = ra + rb - dist;
        if (overlap < 0.f) return false;
        if (overlap < minOverlap)
        {
            minOverlap = overlap;
            float s = (tB < 0.f) ? -1.f : 1.f;
            minAxisV = Bj[j] * s;
        }
        return true;
    };

    auto testAxisCross = [&](int i, int j) -> bool {
        // axis = Ai x Bj
        int i1 = (i + 1) % 3;
        int i2 = (i + 2) % 3;

        // t' = tA[i2]*R[i1][j] - tA[i1]*R[i2][j]
        float tval = tA[i2] * R_[i1][j] - tA[i1] * R_[i2][j];
        float ra = a[i1] * absR[i2][j] + a[i2] * absR[i1][j];
        float rb = b[(j + 1) % 3] * absR[i][(j + 2) % 3] + b[(j + 2) % 3] * absR[i][(j + 1) % 3];
        float dist = fabsf(tval);
        float overlap = ra + rb - dist;
        if (overlap < 0.f) return false;
        if (overlap < minOverlap)
        {
            minOverlap = overlap;
            XMVECTOR axisV = XMVector3Cross(Ai[i], Bj[j]);
            float s = (tval < 0.f) ? -1.f : 1.f;
            minAxisV = axisV * s;
        }
        return true;
    };

    // Test 3 axes Ai
    for (int i = 0; i < 3; ++i)
    {
        if (!testAxisA(i)) return false;
    }
    // Test 3 axes Bj
    for (int j = 0; j < 3; ++j)
    {
        if (!testAxisB(j)) return false;
    }
    // Test 9 cross axes
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (!testAxisCross(i, j)) return false;

    float axisLen = XMVectorGetX(XMVector3Length(minAxisV));
    if (axisLen <= 1e-6f) return false;

    XMVECTOR normN = XMVector3Normalize(minAxisV);
    XMFLOAT3 nF; XMStoreFloat3(&nF, normN);
    outNormal = nF;
    outPenetration = minOverlap;
    return true;
}

static bool ComputeMTV(const Entity* a, const Entity* b, XMFLOAT3& outNormal, float& outPenetration)
{
    if (!a || !b) return false;

    bool aIsBox = a->HasComponent<ComponentBoxCollider>();
    bool bIsBox = b->HasComponent<ComponentBoxCollider>();
    bool aIsSphere = a->HasComponent<ComponentSphereCollider>();
    bool bIsSphere = b->HasComponent<ComponentSphereCollider>();

    if (a->HasComponent<ComponentMeshCollider>() && !aIsBox && !aIsSphere)
    {
        auto mc = a->GetComponent<ComponentMeshCollider>();
        if (mc && !mc->m_generatedBoxes.empty())
            aIsBox = true;
    }
    if (b->HasComponent<ComponentMeshCollider>() && !bIsBox && !bIsSphere)
    {
        auto mc = b->GetComponent<ComponentMeshCollider>();
        if (mc && !mc->m_generatedBoxes.empty())
            bIsBox = true;
    }

    if (aIsBox && bIsBox)
    {
        const ComponentBoxCollider* cbA = a->HasComponent<ComponentBoxCollider>() ? a->GetComponent<ComponentBoxCollider>() : nullptr;
        const ComponentBoxCollider* cbB = b->HasComponent<ComponentBoxCollider>() ? b->GetComponent<ComponentBoxCollider>() : nullptr;

        if ((cbA && cbA->CanRotate()) || (cbB && cbB->CanRotate()))
        {
            return ComputeOBBMTV(cbA, cbB, outNormal, outPenetration);
        }

        auto aa = ComputeEntityAABB(a);
        auto bb = ComputeEntityAABB(b);

        float ox = XMMin(aa.second.x, bb.second.x) - XMMax(aa.first.x, bb.first.x);
        float oy = XMMin(aa.second.y, bb.second.y) - XMMax(aa.first.y, bb.first.y);
        float oz = XMMin(aa.second.z, bb.second.z) - XMMax(aa.first.z, bb.first.z);

        if (ox <= 0 || oy <= 0 || oz <= 0) return false;

        if (ox <= oy && ox <= oz)
        {
            float centerA = (aa.first.x + aa.second.x) * 0.5f;
            float centerB = (bb.first.x + bb.second.x) * 0.5f;
            outNormal = XMFLOAT3{ centerA < centerB ? -1.f : 1.f, 0.f, 0.f };
            outPenetration = ox;
        }
        else if (oy <= ox && oy <= oz)
        {
            float centerA = (aa.first.y + aa.second.y) * 0.5f;
            float centerB = (bb.first.y + bb.second.y) * 0.5f;
            outNormal = XMFLOAT3{ 0.f, centerA < centerB ? -1.f : 1.f, 0.f };
            outPenetration = oy;
        }
        else
        {
            float centerA = (aa.first.z + aa.second.z) * 0.5f;
            float centerB = (bb.first.z + bb.second.z) * 0.5f;
            outNormal = XMFLOAT3{ 0.f, 0.f, centerA < centerB ? -1.f : 1.f };
            outPenetration = oz;
        }
        return true;
    }

    if (aIsSphere && bIsSphere)
    {
        XMFLOAT3 cA = a->m_transform.GetPosition();
        XMFLOAT3 cB = b->m_transform.GetPosition();
        float rA = a->GetComponent<ComponentSphereCollider>()->GetRadius().x;
        float rB = b->GetComponent<ComponentSphereCollider>()->GetRadius().x;

        XMVECTOR vA = XMLoadFloat3(&cA);
        XMVECTOR vB = XMLoadFloat3(&cB);
        XMVECTOR diff = vA - vB;
        float dist = XMVectorGetX(XMVector3Length(diff));
        float rsum = rA + rB;
        if (dist <= 1e-6f)
        {
            outNormal = XMFLOAT3{ 0.f, 1.f, 0.f };
            outPenetration = rsum;
            return true;
        }
        if (dist >= rsum) return false;
        XMVECTOR n = XMVector3Normalize(diff);
        XMFLOAT3 nF; XMStoreFloat3(&nF, n);
        outNormal = nF;
        outPenetration = rsum - dist;
        return true;
    }

    const Entity* sphere = nullptr;
    const Entity* box = nullptr;
    if (aIsSphere && bIsBox) { sphere = a; box = b; }
    else if (bIsSphere && aIsBox) { sphere = b; box = a; }

    if (sphere && box)
    {
        XMFLOAT3 sCenter = sphere->m_transform.GetWorldPosition();
        float r = sphere->GetComponent<ComponentSphereCollider>()->GetRadius().x;

        auto boxAABB = ComputeEntityAABB(box);

        XMFLOAT3 closest;
        closest.x = XMMax(boxAABB.first.x, XMMin(sCenter.x, boxAABB.second.x));
        closest.y = XMMax(boxAABB.first.y, XMMin(sCenter.y, boxAABB.second.y));
        closest.z = XMMax(boxAABB.first.z, XMMin(sCenter.z, boxAABB.second.z));

        XMVECTOR cV = XMLoadFloat3(&closest);
        XMVECTOR sV = XMLoadFloat3(&sCenter);
        XMVECTOR diff = sV - cV;
        float dist = XMVectorGetX(XMVector3Length(diff));

        if (dist >= r) return false;
        if (dist <= 1e-6f)
        {
            outNormal = XMFLOAT3{ 0.f, 1.f, 0.f };
            outPenetration = r;
            return true;
        }
        XMVECTOR n = XMVector3Normalize(diff);
        XMFLOAT3 nF; XMStoreFloat3(&nF, n);
        if (sphere == b) { nF.x = -nF.x; nF.y = -nF.y; nF.z = -nF.z; }
        outNormal = nF;
        outPenetration = r - dist;
        return true;
    }

    return false;
}

ComponentCollider::ComponentCollider(Entity * e) : Component(e)
{
    m_pEntity = e;
}

ComponentCollider::~ComponentCollider()
{
}

void ComponentCollider::Init()
{
}

bool ComponentCollider::Intersects(const Entity* other) const
{
    if (!m_pEntity || !other) return false;

    if (EarlyRejectByCenterDistance(m_pEntity, other))
        return false;

    XMFLOAT3 n; float pen = 0.f;
    return ComputeMTV(m_pEntity, other, n, pen);
}

std::unique_ptr<Component> ComponentCollider::Clone() const
{
    return std::make_unique<ComponentCollider>(*this);
}

void ComponentCollider::Serialize(nlohmann::json& j) const
{
    j["type"] = "Collider";
}

void ComponentCollider::Deserialize(const nlohmann::json& j)
{
    if (j.contains("type") && j["type"] == "Collider") {
    }
}

ComponentType* ComponentCollider::GetTag()
{
    m_type = ComponentType::Collider; 
    
    return &m_type;
}

Entity* ComponentCollider::GetOtherEntity() const
{
    return m_otherEntity;
}

void ComponentCollider::Update(float dt)
{

}

void ComponentCollider::FixedUpdate(float dt)
{
    if (ignoreFirstFrame) {
        ignoreFirstFrame = false;
        return;
    }

    if (!m_pEntity) return;
    if (!m_pEntity->IsActive()) return;

    if (!m_pEntity->HasComponent<ComponentBoxCollider>() &&
        !m_pEntity->HasComponent<ComponentSphereCollider>() &&
        !m_pEntity->HasComponent<ComponentMeshCollider>())
        return;

    bool prevColliding = m_isColliding;
    Entity* prevOther = m_otherEntity;

    m_isColliding = false;
    m_otherEntity = nullptr;

    Scene* scene = m_pEntity->GetScene();
    if (!scene) return;

    for (Entity* e : scene->GetEntitiesOfThisScene())
    {
        if (e == m_pEntity) continue;
        if (!e->IsActive()) continue;

        if (!e->HasComponent<ComponentBoxCollider>() &&
            !e->HasComponent<ComponentSphereCollider>() &&
            !e->HasComponent<ComponentMeshCollider>())
            continue;

        if (m_pEntity->HasComponent<ComponentRigidBody>() &&
            m_pEntity->GetComponent<ComponentRigidBody>()->IsKinematic())
            continue;

        bool early = EarlyRejectByCenterDistance(m_pEntity, e);

        if (early) continue;

        XMFLOAT3 normal; float penetration = 0.f;
        bool hit = ComputeMTV(m_pEntity, e, normal, penetration);

        if (!hit) continue;

        m_isColliding = true;
        m_otherEntity = e;
        OnCollision(e, dt);
    }

    if (!prevColliding && m_isColliding)
    {
        if (OnCollisionEnter)
            OnCollisionEnter(m_otherEntity, dt);

        if (m_pEntity)
        {
            const auto& scripts = m_pEntity->GetScripts();
            for (const auto& sPtr : scripts)
            {
                if (!sPtr) continue;
                sPtr->OnCollisionEnter(m_otherEntity);
            }
        }
    }
    else if (prevColliding && !m_isColliding)
    {
        if (OnCollisionExit)
            OnCollisionExit(prevOther, dt);

        if (m_pEntity)
        {
            const auto& scripts = m_pEntity->GetScripts();
            for (const auto& sPtr : scripts)
            {
                if (!sPtr) continue;
                sPtr->OnCollisionExit(prevOther);
            }
        }
    }

    m_wasColliding = m_isColliding;
    m_prevOther = m_otherEntity;
}

void ComponentCollider::OnCollision(Entity* other, float dt)
{
    if (!m_pEntity || !other) return;

    const float skin = 0.001f;
    const float maxCorrection = 2.0f;
    const float kMaxSlopeDegrees = 45.f;
    const float kSlopeCos = cosf(XMConvertToRadians(kMaxSlopeDegrees));

    XMFLOAT3 normal{ 0.f, 0.f, 0.f };
    float penetration = 0.f;
    if (!ComputeMTV(m_pEntity, other, normal, penetration))
    {
        XMFLOAT3 dir = { m_pEntity->m_transform.GetWorldPosition().x - m_pEntity->m_transform.GetLastWorldPosition().x,
                         m_pEntity->m_transform.GetWorldPosition().y - m_pEntity->m_transform.GetLastWorldPosition().y,
                         m_pEntity->m_transform.GetWorldPosition().z - m_pEntity->m_transform.GetLastWorldPosition().z };
        XMVECTOR dv = XMLoadFloat3(&dir);
        float len = XMVectorGetX(XMVector3Length(dv));
        if (len <= 1e-6f) return;
        XMVECTOR n = XMVector3Normalize(dv);
        XMStoreFloat3(&normal, n);
        penetration = XMMin(len, maxCorrection);
    }

    if (penetration > maxCorrection) penetration = maxCorrection;
    float correction = penetration + skin;
    XMVECTOR nV = XMLoadFloat3(&normal);

    XMFLOAT3 curF = m_pEntity->m_transform.GetWorldPosition();
    XMVECTOR curV = XMLoadFloat3(&curF);

    XMFLOAT3 otherF = other->m_transform.GetWorldPosition();
    XMVECTOR otherV = XMLoadFloat3(&otherF);

    XMVECTOR toThis = curV - otherV;
    if (XMVectorGetX(XMVector3Dot(nV, toThis)) < 0.0f)
    {
        nV = -nV;
        XMFLOAT3 nf; XMStoreFloat3(&nf, nV);
        normal = nf;
    }

    float upDot = XMVectorGetX(XMVector3Dot(nV, XMVectorSet(0.f, 1.f, 0.f, 0.f)));
    bool isGround = upDot >= kSlopeCos;

    ComponentRigidBody* rb = nullptr;
    if (m_pEntity->HasComponent<ComponentRigidBody>())
        rb = m_pEntity->GetComponent<ComponentRigidBody>();

    if (isGround && rb)
    {
        rb->SetGrounded(true);

        XMFLOAT3 velF = rb->GetVelocity();
        XMVECTOR velV = XMLoadFloat3(&velF);
        float vn = XMVectorGetX(XMVector3Dot(velV, nV));
        if (vn < 0.f)
        {
            XMVECTOR correctedVel = velV - nV * vn;
            XMFLOAT3 outVel; XMStoreFloat3(&outVel, correctedVel);
            rb->SetVelocity(outVel);
        }
    }

    XMVECTOR newPosV = curV + nV * correction;
    XMFLOAT3 newPosF; XMStoreFloat3(&newPosF, newPosV);
    m_pEntity->m_transform.SetPositionNoRecord(newPosF);

    const int maxIters = 4;
    int iter = 0;

    while (iter < maxIters && Intersects(other))
    {
        curF = m_pEntity->m_transform.GetWorldPosition();
        curV = XMLoadFloat3(&curF);

        otherF = other->m_transform.GetWorldPosition();
        otherV = XMLoadFloat3(&otherF);

        toThis = curV - otherV;
        if (XMVectorGetX(XMVector3Dot(nV, toThis)) < 0.0f)
            nV = -nV;

        correction *= 1.5f;
        newPosV = curV + nV * correction;
        XMStoreFloat3(&newPosF, newPosV);
        m_pEntity->m_transform.SetPositionNoRecord(newPosF);

        ++iter;
    }

    if (m_pEntity->HasComponent<ComponentRigidBody>())
    {
        auto rbLocal = m_pEntity->GetComponent<ComponentRigidBody>();
        XMFLOAT3 velF = rbLocal->GetVelocity();
        XMVECTOR velV = XMLoadFloat3(&velF);
        float vn = XMVectorGetX(XMVector3Dot(velV, nV));
        if (vn < 0.f)
        {
            XMVECTOR correctedVel = velV - nV * vn;


            if (!isGround)
            {
                float speed = XMVectorGetX(XMVector3Length(correctedVel));
                if (speed <= m_slideStopThreshold)
                {
                    correctedVel = XMVectorZero();
                }
                else
                {
                    float damp = 1.0f - m_slideFriction * dt;
                    if (damp < 0.0f) damp = 0.0f;
                    correctedVel = correctedVel * damp;
                }
            }

            XMFLOAT3 outVel; XMStoreFloat3(&outVel, correctedVel);
            rbLocal->SetVelocity(outVel);
        }
    }
}

