#include "pch.h"
#include "ComponentMeshCollider.h"
#include "Render/Geometry.h"
#include "Render/GeometryFactory.h"
#include "Engine/GameManager.h"
#include "Engine/SceneManager.h"
#include "Engine/Entity.h"
#include "Engine/ComponentBoxCollider.h"
#include <iostream>
#include <algorithm>

ComponentMeshCollider::ComponentMeshCollider(Entity* e) : Component(e)
{

}

ComponentMeshCollider::~ComponentMeshCollider()
{
    ClearGeneratedBoxes();
}

void ComponentMeshCollider::Init()
{
    if (!m_generatedBoxes.empty()) return;

    if (!m_pEntity) return;

    if (auto mr = m_pEntity->GetComponent<ComponentMeshRenderer>())
    {
        if (Geometry* geo = mr->GetGeometry())
        {
            if (m_vertices.empty())
            {
                m_vertices = geo->GetVerticesPos();
            }

            auto bbox = geo->GetBondingBox();
            XMFLOAT3 size{ bbox.second.x - bbox.first.x, bbox.second.y - bbox.first.y, bbox.second.z - bbox.first.z };
            float maxAxis = XMMax(XMMax( size.x, size.y), size.z );

            float sizeLocal = XMMax(0.001f, maxAxis);

            float initialBoxSizeLocal = sizeLocal / 32.0f;
            BuildBoxColliders(initialBoxSizeLocal);
        }
    }
}

void ComponentMeshCollider::Update(float)
{

}

std::unique_ptr<Component> ComponentMeshCollider::Clone() const
{
    return std::make_unique<ComponentMeshCollider>(*this);
}

void ComponentMeshCollider::Serialize(nlohmann::json& j) const
{
    j["type"] = "MeshCollider";
}

void ComponentMeshCollider::Deserialize(const nlohmann::json&)
{

}

ComponentType* ComponentMeshCollider::GetTag()
{
    m_type = ComponentType::MeshCollider;
    return &m_type;
}

void ComponentMeshCollider::BuildBoxColliders(float /*boxSizeLocal*/)
{
    ClearGeneratedBoxes();
    if (!m_pEntity) return;

    std::vector<uint32_t> indices;
    Geometry* geo = nullptr;
    if (auto mr = m_pEntity->GetComponent<ComponentMeshRenderer>())
        if ((geo = mr->GetGeometry()))
            indices = geo->GetIndices();

    if (m_vertices.empty() && geo)
        m_vertices = geo->GetVerticesPos();

    Scene* targetScene = m_pEntity->GetScene();
    if (!targetScene) {
        auto activeScenes = GameManager::GetInstance()->GetSceneManager().GetActiveScenes();
        if (activeScenes.empty()) return;
        targetScene = activeScenes.front();
    }

    if (indices.empty())
    {
        const size_t vcount = m_vertices.size();
        if (vcount >= 3)
        {
            indices.reserve((vcount / 3) * 3);
            for (uint32_t i = 0; i + 2 < vcount; i += 3)
            {
                indices.push_back(i);
                indices.push_back(i + 1);
                indices.push_back(i + 2);
            }
        }
    }


    if (m_vertices.empty() || indices.empty())
    {
        return;
    }

    XMMATRIX worldMat = m_pEntity->m_transform.GetWorldMatrix();
    const float eps = 1e-6f;
    size_t triCount = indices.size() / 3;
    const size_t kMaxBoxes = 200;

    if (triCount > kMaxBoxes)
    {
        XMFLOAT3 mn = m_vertices[0];
        XMFLOAT3 mx = m_vertices[0];
        for (const auto& v : m_vertices)
        {
            mn.x = XMMin(mn.x, v.x); mn.y = XMMin(mn.y, v.y); mn.z = XMMin(mn.z, v.z);
            mx.x = XMMax(mx.x, v.x); mx.y = XMMax(mx.y, v.y); mx.z = XMMax(mx.z, v.z);
        }

        XMFLOAT3 centerLocal{ (mn.x + mx.x) * 0.5f, (mn.y + mx.y) * 0.5f, (mn.z + mx.z) * 0.5f };
        XMFLOAT3 halfLocal{ (mx.x - mn.x) * 0.5f, (mx.y - mn.y) * 0.5f, (mx.z - mn.z) * 0.5f };

        Entity* boxEnt = targetScene->CreateEntity();
        if (boxEnt)
        {
            boxEnt->m_transform.SetPosition(m_pEntity->m_transform.GetWorldPosition());
            boxEnt->m_transform.SetOffset(centerLocal);
            boxEnt->m_transform.SetParentRotation(m_pEntity->m_transform.GetQuat());
            boxEnt->m_transform.SetScale(XMFLOAT3{ 1.f, 1.f, 1.f });

            boxEnt->SetParent(m_pEntity);
            m_pEntity->AddChild(boxEnt);

            if (auto cb = boxEnt->AddComponent<ComponentBoxCollider>())
            {
                cb->CanRotate(false);
                cb->SetSize(halfLocal);
                cb->SetOffset(XMFLOAT3{ 0.f, 0.f, 0.f });
            }

            m_generatedBoxes.push_back(boxEnt);
        }

        return;
    }

    // per-triangle boxes
    for (size_t t = 0; t < triCount; ++t)
    {
        uint32_t i0 = indices[t * 3 + 0];
        uint32_t i1 = indices[t * 3 + 1];
        uint32_t i2 = indices[t * 3 + 2];

        if (i0 >= m_vertices.size() || i1 >= m_vertices.size() || i2 >= m_vertices.size())
            continue;

        const XMFLOAT3& v0 = m_vertices[i0];
        const XMFLOAT3& v1 = m_vertices[i1];
        const XMFLOAT3& v2 = m_vertices[i2];

        XMFLOAT3 mn = v0;
        XMFLOAT3 mx = v0;
        mn.x = XMMin(mn.x, v1.x); mn.y = XMMin(mn.y, v1.y); mn.z = XMMin(mn.z, v1.z);
        mn.x = XMMin(mn.x, v2.x); mn.y = XMMin(mn.y, v2.y); mn.z = XMMin(mn.z, v2.z);
        mx.x = XMMax(mx.x, v1.x); mx.y = XMMax(mx.y, v1.y); mx.z = XMMax(mx.z, v1.z);
        mx.x = XMMax(mx.x, v2.x); mx.y = XMMax(mx.y, v2.y); mx.z = XMMax(mx.z, v2.z);

        if ((mx.x - mn.x) <= eps && (mx.y - mn.y) <= eps && (mx.z - mn.z) <= eps)
            continue;

        XMFLOAT3 centerLocal{ (mn.x + mx.x) * 0.5f, (mn.y + mx.y) * 0.5f, (mn.z + mx.z) * 0.5f };
        XMFLOAT3 halfLocal{ (mx.x - mn.x) * 0.5f, (mx.y - mn.y) * 0.5f, (mx.z - mn.z) * 0.5f };

        Entity* boxEnt = targetScene->CreateEntity();
        if (!boxEnt) continue;

        boxEnt->m_transform.SetPosition(m_pEntity->m_transform.GetWorldPosition());
        boxEnt->m_transform.SetOffset(centerLocal);
        boxEnt->m_transform.SetParentRotation(m_pEntity->m_transform.GetQuat());
        boxEnt->m_transform.SetScale(XMFLOAT3{ 1.0f, 1.0f, 1.0f });

        boxEnt->SetParent(m_pEntity);
        m_pEntity->AddChild(boxEnt);

        auto* cb = boxEnt->AddComponent<ComponentBoxCollider>();
        if (cb)
        {
            cb->CanRotate(false);
            cb->SetSize(halfLocal);
            cb->SetOffset(XMFLOAT3{ 0.f, 0.f, 0.f });
        }

        m_generatedBoxes.push_back(boxEnt);
    }

}

void ComponentMeshCollider::ClearGeneratedBoxes()
{
    if (m_generatedBoxes.empty()) return;

    EntityManager& em = GameManager::GetInstance()->GetEntityManager();

    for (Entity* e : m_generatedBoxes)
    {
        if (!e) continue;
        if (e->HasParent())
        {
            Entity* p = e->m_parent;
            if (p)
            {
                auto& children = p->m_children;
                for (auto it = children.begin(); it != children.end(); ++it)
                {
                    if ((*it) == e)
                    {
                        children.erase(it);
                        break;
                    }
                }
            }
        }

        em.DestroyEntity(e);
    }

    m_generatedBoxes.clear();
}