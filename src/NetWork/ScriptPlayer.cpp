#include "pch.h"
#include "ScriptPlayer.h"
#include "ScriptStats.h"
#include "ComponentRigidBody.h"
#include "ComponentSphereCollider.h"
#include "ComponentMeshRenderer.h"
#include "GeometryFactory.h"

void ScriptPlayerAttack::Init()
{
    m_pSceneManager = &GameManager::GetInstance()->GetSceneManager();
    m_pCurrentScene = m_pSceneManager->GetCurrentScene();
}

void ScriptPlayerAttack::Update(float dt)
{
    //if (GetButton(Mouse::MOUSELEFT))
    //{
    //    if (!m_pCurrentScene || !m_pEntity) return;

    //    Entity* weaponSocket = nullptr;
    //    for (Entity* c : m_pEntity->GetChildren())
    //    {
    //        if (!c) continue;
    //        if (c->GetName() == "WeaponSocket") { weaponSocket = c; break; }
    //    }

    //    if (weaponSocket && !weaponSocket->GetChildren().empty())
    //    {
    //        // position devant le socket
    //        XMFLOAT3 socketPos = weaponSocket->m_transform.GetPosition();

    //        // forward du joueur (local forward Z)
    //        XMFLOAT4 playerQuat = m_pEntity->m_transform.GetQuat();
    //        XMVECTOR qv = XMLoadFloat4(&playerQuat);
    //        XMVECTOR forwardV = XMVector3Rotate(XMVectorSet(0.f, 0.f, 1.f, 0.f), qv);
    //        forwardV = XMVector3Normalize(forwardV);
    //        XMFLOAT3 forward; XMStoreFloat3(&forward, forwardV);

    //        const float offset = 1.5f; // devant le socket
    //        XMFLOAT3 spawnPos = {
    //            socketPos.x + forward.x * offset,
    //            socketPos.y + forward.y * offset,
    //            socketPos.z + forward.z * offset
    //        };

    //        // create bullet from OBJ (BasicBullet must be registered via loader.Add)
    //        Entity* bullet = nullptr;
    //        if (m_pCurrentScene)
    //        {
    //            // CreateOBJ(name, group) est utilisé ailleurs (Lobby), on l'appelle ici aussi
    //            // le second param sert à organiser le nommage des groupes dans la scène
    //            bullet = m_pCurrentScene->CreateOBJ("BasicBullet", "Bullets");
    //        }

    //        // fallback si CreateOBJ non disponible ou échoue -> création d'entité vide
    //        if (!bullet)
    //        {
    //            bullet = m_pCurrentScene ? m_pCurrentScene->CreateEntity() : nullptr;
    //        }

    //        if (bullet)
    //        {
    //            bullet->SetName("BasicBullet");
    //            bullet->m_transform.SetPosition(spawnPos);
    //            bullet->m_transform.SetQuat(playerQuat);

    //            // s'assurer qu'un collider existe (utile pour collisions)
    //            if (!bullet->GetComponent<ComponentSphereCollider>())
    //                bullet->AddComponent<ComponentSphereCollider>();

    //            // ajouter / récupérer rigidbody et appliquer vélocité
    //            ComponentRigidBody* rb = bullet->GetComponent<ComponentRigidBody>();
    //            if (!rb)
    //                rb = bullet->AddComponent<ComponentRigidBody>();

    //            if (rb)
    //            {
    //                rb->SetKinematic(false);
    //                const float speed = 40.f;
    //                rb->SetVelocity(XMFLOAT3{ forward.x * speed, forward.y * speed, forward.z * speed });
    //            }

    //            // ajout auto-destruction pour cleanup
    //            auto* sd = bullet->AddScript<ScriptSelfDestruct>();
    //            if (sd) sd->SetLifetime(5.f);

    //            bullet->SetActive(true);
    //        }

    //        // on ne continue pas la logique de "melee find closest" quand on a tiré
    //        return;
    //    }

    //    // --- code d'origine : attaque au corps à corps (si pas d'arme équipée) ---
    //    const float radius = 5.0f;
    //    const float radius2 = radius * radius;

    //    XMFLOAT3 myPos = m_pEntity->m_transform.GetPosition();

    //    Entity* closest = nullptr;
    //    float bestDist2 = radius2;

    //    auto entities = m_pCurrentScene->GetEntitiesOfThisScene();
    //    for (Entity* e : entities)
    //    {
    //        if (!e || e == m_pEntity) continue;
    //        if (!e->IsActive()) continue;

    //        XMFLOAT3 pos = e->m_transform.GetPosition();
    //        float dx = pos.x - myPos.x;
    //        float dy = pos.y - myPos.y;
    //        float dz = pos.z - myPos.z;
    //        float dist2 = dx * dx + dy * dy + dz * dz;

    //        if (dist2 < bestDist2)
    //        {
    //            bestDist2 = dist2;
    //            closest = e;
    //        }
    //    }

    //    if (closest)
    //    {
    //        int damage = 1;
    //        for (const auto& s : closest->GetScripts())
    //        {
    //            if (auto ss = dynamic_cast<ScriptStats*>(s.get()))
    //            {
    //                damage = static_cast<int>(ss->GetStats().GetAttack());
    //                break;
    //            }
    //        }

    //        for (const auto& s : closest->GetScripts())
    //        {
    //            // ex : appliquer damage si vous avez un ScriptHealthManager
    //            // if (auto hm = dynamic_cast<ScriptHealthManager*>(s.get()))
    //            // {
    //            //     hm->TakeDamage(static_cast<float>(damage));
    //            //     break;
    //            // }
    //        }
    //    }
    //}
}

std::unique_ptr<Script> ScriptPlayerAttack::Clone() const
{
    return std::make_unique<ScriptPlayerAttack>(*this);
}
