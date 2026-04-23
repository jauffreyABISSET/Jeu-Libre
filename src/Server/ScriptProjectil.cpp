#include "pch.h"
#include "ScriptProjectil.h"
#include "ScriptShoot.h"

void ScriptProjectile::Init()
{
    m_timer = 0.f;
    m_ignoreTimer = 0.f;
    m_colliderAdded = false;

    if (!m_pEntity) {
        std::cerr << "[ScriptProjectile::Init] WARNING: m_pEntity == nullptr\n";
        return;
    }

    auto* statsScript = m_pEntity->GetScript<ScriptStats>();
    if (!statsScript) {
        std::cerr << "[ScriptProjectile::Init] WARNING: projectile has no ScriptStats (entityID=" << m_pEntity->GetID() << " name=\"" << m_pEntity->GetName() << "\")\n";
        m_stats = nullptr;
    } else {
        m_stats = &statsScript->GetStats().bulletStats;
        std::cerr << "[ScriptProjectile::Init] entityID=" << m_pEntity->GetID()
                  << " name=\"" << m_pEntity->GetName()
                  << "\" bullet lifetime=" << m_stats->lifetime
                  << " speed=" << m_stats->speed << " ptr=" << m_stats << "\n";
    }

    XMFLOAT3 pos = m_pEntity->m_transform.GetPosition();
    m_pEntity->m_transform.SetLastWorldPosition(pos);

    Scene* bulletScene = m_pEntity ? m_pEntity->GetScene() : nullptr;
    std::cerr << "[ScriptProjectile::Init] entityID=" << m_pEntity->GetID()
              << " scenePtr=" << static_cast<const void*>(bulletScene) << "\n";
}

void ScriptProjectile::Update(float dt)
{
    if (!m_pEntity) return;

    if (!m_colliderAdded)
    {
        m_ignoreTimer += dt;
        if (m_ignoreTimer >= m_ignoreDelay)
        {
            m_pEntity->AddComponent<ComponentBoxCollider>();
            m_pEntity->AddComponent<ComponentCollider>();

            m_colliderAdded = true;
        }
    }

	m_pEntity->m_transform.GoForward(m_stats->speed, dt);

    m_timer += dt;
    if (m_timer >= m_stats->lifetime)
    {
        std::cerr << "[ScriptProjectile] lifetime expired -> netId=" << m_netId
                  << " entityID=" << (m_pEntity ? m_pEntity->GetID() : -1) << "\n";

        AppServer* app = AppServer::Get();
        if (app)
        {
            if (m_netId != 0)
            {
                std::cerr << "[ScriptProjectile] calling eBroadcastDestroyNetEntity for netId=" << m_netId << "\n";
                app->eBroadcastDestroyNetEntity(m_netId);
                app->UnregisterNetEntity(m_netId);
                std::cerr << "[ScriptProjectile] unregistered netId=" << m_netId << "\n";
                m_netId = 0;
            } else {
                std::cerr << "[ScriptProjectile] WARNING: m_netId == 0, no broadcast\n";
            }
        } else {
            std::cerr << "[ScriptProjectile] WARNING: AppServer::Get() == nullptr\n";
        }

        GameManager* gm = GameManager::GetInstance();
        Scene* current = gm->GetSceneManager().GetCurrentScene();
        Entity* toDestroy = m_pEntity;
        if (toDestroy)
        {
            toDestroy->SetActive(false);
            toDestroy->SetDestroyed(true);

            if (current)
                current->DestroyEntity(toDestroy);
            else
                GameManager::GetInstance()->GetEntityManager().DestroyEntity(toDestroy);
        }
    }
}

void ScriptProjectile::OnCollisionEnter(Entity* other)
{
    if (!m_pEntity) return;
    if (!other) return;

    // Ignore collisions with other projectiles early
    if (other->HasScript<ScriptProjectile>()) {
        return;
    }

    // Résolution de l'entité "stat target" : si le collider touché est un enfant (box),
    // remonter la hiérarchie jusqu'à trouver une entité qui possède un ScriptStats.
    Entity* statTarget = other;
    while (statTarget && !statTarget->HasScript<ScriptStats>()) {
        if (!statTarget->HasParent()) {
            statTarget = nullptr;
            break;
        }
        statTarget = statTarget->m_parent; // accès direct au parent (utilisé ailleurs dans le code)
    }

    bool otherHasBox = (other->GetComponent<ComponentBoxCollider>() != nullptr);
    bool otherHasCollider = (other->GetComponent<ComponentCollider>() != nullptr);
    const char* targetName = statTarget ? statTarget->GetName().c_str() : "(no-stats-target)";

    std::cerr << "[ScriptProjectile] OnCollisionEnter -> netId=" << m_netId
              << " entityID=" << (m_pEntity ? m_pEntity->GetID() : -1)
              << " rawHit id=" << other->GetID()
              << " rawHit name=\"" << other->GetName() << "\""
              << " hasBox=" << (otherHasBox ? 1 : 0)
              << " hasCollider=" << (otherHasCollider ? 1 : 0)
              << " resolvedTarget=" << (statTarget ? std::to_string(statTarget->GetID()) : std::string("none"))
              << " resolvedName=\"" << targetName << "\""
              << "\n";

    // Si on a trouvé une entité avec ScriptStats, appliquer les dégâts dessus.
    if (statTarget && statTarget->HasScript<ScriptStats>())
    {
        ScriptStats* targetStats = statTarget->GetScript<ScriptStats>();
        ScriptStats* bulletStats = m_pEntity->GetScript<ScriptStats>();

        if (targetStats && bulletStats)
        {
            float damage = bulletStats->GetStats().GetAttack();
            targetStats->GetStats().TakeDamage(damage);

            if (targetStats->GetStats().IsDead())
            {
                AppServer* app = AppServer::Get();
                if (app)
                {
                    if (!statTarget->IsDestroyed())
                    {
                        uint32_t targetNetId = app->GetNetEntityId(statTarget);
                        if (targetNetId != 0)
                        {
                            std::cerr << "[ScriptProjectile] target died -> broadcasting destroy netId=" << targetNetId << " entityID=" << statTarget->GetID() << "\n";
                            app->eBroadcastDestroyNetEntity(targetNetId);
                            app->UnregisterNetEntity(targetNetId);
                        }
                        else
                        {
                            std::cerr << "[ScriptProjectile] WARNING: target dead but netId == 0 (entityID=" << statTarget->GetID() << ")\n";
                        }

                        Scene* current = GameManager::GetInstance()->GetSceneManager().GetCurrentScene();
                        statTarget->SetActive(false);
                        statTarget->SetDestroyed(true);
                        if (current)
                            current->DestroyEntity(statTarget);
                        else
                            GameManager::GetInstance()->GetEntityManager().DestroyEntity(statTarget);
                    }
                    else
                    {
                        std::cerr << "[ScriptProjectile] target already destroyed, skipping destruction\n";
                    }
                }
                else
                {
                    std::cerr << "[ScriptProjectile] WARNING: AppServer::Get() == nullptr when trying to destroy dead target\n";
                }
            }
        }
    }

    AppServer* app = AppServer::Get();

    if (m_netId != 0)
    {
        std::cerr << "[ScriptProjectile] collision: broadcasting destroy netId=" << m_netId << "\n";
        if (app) {
            app->eBroadcastDestroyNetEntity(m_netId);
            app->UnregisterNetEntity(m_netId);
        }
        m_netId = 0;
    }
    else
        std::cerr << "[ScriptProjectile] WARNING: collision but m_netId == 0\n";

    GameManager* gm = GameManager::GetInstance();
    Scene* current = gm->GetSceneManager().GetCurrentScene();
    Entity* toDestroy = m_pEntity;
    if (toDestroy)
    {
        toDestroy->SetActive(false);
        toDestroy->SetDestroyed(true);

        if (current)
            current->DestroyEntity(toDestroy);
        else
            GameManager::GetInstance()->GetEntityManager().DestroyEntity(toDestroy);
    }
}