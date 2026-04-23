#include "pch.h"
#include "ComponentBoxColliderDebug.h"


ComponentBoxColliderDebug::ComponentBoxColliderDebug(Entity* e) : Component(e)
{
}

ComponentBoxColliderDebug::~ComponentBoxColliderDebug()
{
    // Destroy all debug entities created
    for (auto& kv : m_debugMap)
    {
        Entity* dbg = kv.second;
        if (dbg)
        {
            dbg->Destroy();
        }
    }
    m_debugMap.clear();
}

void ComponentBoxColliderDebug::Init()
{
}

void ComponentBoxColliderDebug::Update(float dt)
{
    (void)dt;
    if (!m_pEntity) return;

    Scene* scene = m_pEntity->GetScene();
    if (!scene) return;

    std::vector<Entity*> entities = scene->GetEntitiesOfThisScene();

    std::unordered_map<const ComponentBoxCollider*, ComponentBoxCollider*> found;
    for (Entity* ent : entities)
    {
        if (!ent) continue;
        auto* cb = ent->GetComponent<ComponentBoxCollider>();
        if (!cb) continue;
        found.emplace(cb, cb);

        auto it = m_debugMap.find(cb);
        if (it == m_debugMap.end())
        {
            Entity* dbg = scene->CreateEntity();
            if (!dbg) continue;
            dbg->SetName(std::string("Dbg_Box_") + std::to_string(ent->GetID()));

            auto* mr = dbg->AddComponent<ComponentMeshRenderer>();
            if (mr)
            {
                mr->SetGeometry(GeometryFactory::CreateCube());
                Material* mat = new Material();
				mat->SetUnNormalizedColor(Color::SetRandom(true));
                mr->SetMaterial(mat);
            }

            m_debugMap.emplace(cb, dbg);
        }
    }

    std::vector<const ComponentBoxCollider*> toRemove;
    for (auto& kv : m_debugMap)
    {
        const ComponentBoxCollider* cb = kv.first;
        Entity* dbgEnt = kv.second;
        if (!cb || !dbgEnt)
        {
            toRemove.push_back(cb);
            continue;
        }

        if (found.find(cb) == found.end())
        {
            toRemove.push_back(cb);
            continue;
        }

        if (cb->CanRotate())
        {
            XMFLOAT3 center;
            XMFLOAT3 axes[3];
            XMFLOAT3 halfExtents;
            cb->ComputeWorldOBB(center, axes, halfExtents);

            XMVECTOR a0 = XMLoadFloat3(&axes[0]);
            XMVECTOR a1 = XMLoadFloat3(&axes[1]);
            XMVECTOR a2 = XMLoadFloat3(&axes[2]);

            XMMATRIX rotMat = XMMATRIX(a0, a1, a2, XMVectorSet(0.f, 0.f, 0.f, 1.f));
            XMVECTOR quatV = XMQuaternionNormalize(XMQuaternionRotationMatrix(rotMat));
            XMFLOAT4 quatF; XMStoreFloat4(&quatF, quatV);

            dbgEnt->m_transform.SetPosition(center);
            dbgEnt->m_transform.SetQuat(quatF);
            dbgEnt->m_transform.SetScale(halfExtents);
        }
        else
        {
            // compute world AABB and set debug entity transform (previous behavior)
            auto aabb = cb->ComputeWorldAABB();
            XMFLOAT3 mn = aabb.first;
            XMFLOAT3 mx = aabb.second;

            XMFLOAT3 center{ (mn.x + mx.x) * 0.5f, (mn.y + mx.y) * 0.5f, (mn.z + mx.z) * 0.5f };
            XMFLOAT3 half{ (mx.x - mn.x) * 0.5f, (mx.y - mn.y) * 0.5f, (mx.z - mn.z) * 0.5f };

            dbgEnt->m_transform.SetPosition(center);
            dbgEnt->m_transform.SetScale(half);
            dbgEnt->m_transform.SetQuat(XMFLOAT4{0.f,0.f,0.f,1.f});
        }
    }

    // remove stale debug entities
    for (const ComponentBoxCollider* k : toRemove)
    {
        auto it = m_debugMap.find(k);
        if (it != m_debugMap.end())
        {
            Entity* dbg = it->second;
            if (dbg) dbg->Destroy();
            m_debugMap.erase(it);
        }
    }
}

std::unique_ptr<Component> ComponentBoxColliderDebug::Clone() const
{
    auto clone = std::make_unique<ComponentBoxColliderDebug>(nullptr);
    return clone;
}

ComponentType* ComponentBoxColliderDebug::GetTag()
{
	return std::make_unique<ComponentType>(ComponentType::BoxColliderDebug).release();
}

void ComponentBoxColliderDebug::Serialize(nlohmann::json& j) const
{
    // No data to serialize for this debug component
}

void ComponentBoxColliderDebug::Deserialize(const nlohmann::json& j)
{
    // No data to deserialize for this debug component
}
