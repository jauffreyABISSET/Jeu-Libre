#include "pch.h"
#include "ScriptEnemyIA.h"
#include "ScriptShoot.h"
#include "ScriptStats.h"
#include <Server/AppServer.h>

// =======================================================================================================================================================
// ENEMY AI SCRIPT BASE
// =======================================================================================================================================================

EnemyAIScriptBase::EnemyAIScriptBase(const EnemyConfig& config) : m_config(config)
{
    m_stateMachine = nullptr;
    m_playerCamera = nullptr;
    m_currentAttackCooldown = 0.f;
}

void EnemyAIScriptBase::Init()
{
    m_playerCamera = RenderSystem::Get().GetActiveCamera();
    m_stateMachine = GameManager::GetInstance()->CreateStateMachine(m_pEntity);

    m_currentAttackCooldown = m_config.attackCooldown;

    SetupStateMachine();
}


void EnemyAIScriptBase::Update(float dt)
{
    XMFLOAT3 targetPos = XMFLOAT3{ 0.f, 0.f, 0.f };

    auto players = AppServer::Get()->GetPlayerEntities();
    if (!players.empty())
    {
        // choisir le player le plus proche
        XMFLOAT3 enemyPos = m_pEntity->m_transform.GetPosition();
        float bestSq = FLT_MAX;
        for (Entity* p : players)
        {
            if (!p) continue;
            XMFLOAT3 pp = p->m_transform.GetPosition();
            float dx = pp.x - enemyPos.x;
            float dy = pp.y - enemyPos.y;
            float dz = pp.z - enemyPos.z;
            float dsq = dx * dx + dy * dy + dz * dz;
            if (dsq < bestSq)
            {
                bestSq = dsq;
                targetPos = pp;
            }
        }
    }
    

    if (targetPos.x == 0.f && targetPos.y == 0.f && targetPos.z == 0.f)
        if (m_playerCamera)
            targetPos = m_playerCamera->m_transform.GetPosition();
    

    m_pEntity->m_transform.LookAt(targetPos);
}

std::unique_ptr<Script> EnemyAIScriptBase::Clone() const
{
    return std::make_unique<EnemyAIScriptBase>(*this);
}

float EnemyAIScriptBase::DistanceToPlayer() const
{
    // même logique que dans Update : priorité AppServer -> caméra
    XMFLOAT3 playerPos = XMFLOAT3{ 0.f,0.f,0.f };
    bool havePlayerPos = false;

    if (AppServer::Get())
    {
        auto players = AppServer::Get()->GetPlayerEntities();
        if (!players.empty())
        {
            XMFLOAT3 enemyPos = m_pEntity->m_transform.GetPosition();
            float bestSq = FLT_MAX;
            for (Entity* p : players)
            {
                if (!p) continue;
                XMFLOAT3 pp = p->m_transform.GetPosition();
                float dx = pp.x - enemyPos.x;
                float dy = pp.y - enemyPos.y;
                float dz = pp.z - enemyPos.z;
                float dsq = dx * dx + dy * dy + dz * dz;
                if (dsq < bestSq)
                {
                    bestSq = dsq;
                    playerPos = pp;
                    havePlayerPos = true;
                }
            }
        }
    }

    if (!havePlayerPos)
    {
        if (!m_playerCamera)
            return FLT_MAX;
        playerPos = m_playerCamera->m_transform.GetPosition();
    }

    XMFLOAT3 enemyPos = m_pEntity->m_transform.GetPosition();

    float dx = enemyPos.x - playerPos.x;
    float dy = enemyPos.y - playerPos.y;
    float dz = enemyPos.z - playerPos.z;

    return sqrtf(dx * dx + dy * dy + dz * dz);
}

void EnemyAIScriptBase::SetupStateMachine()
{
    // =========================
    // IDLE
    // =========================
    m_stateMachine->AddState(
        "Idle",
        nullptr,
        [this](Entity*, float dt)
        {
            m_currentAttackCooldown += dt;
        },
        nullptr
    );

    // =========================
    // CHASE
    // =========================
    m_stateMachine->AddState(
        "Chase",
        nullptr,
        [this](Entity* e, float dt)
        {
            XMFLOAT3 enemyPos = e->m_transform.GetPosition();

            // résolution de la position cible (priorité aux players serveur)
            XMFLOAT3 playerPos = XMFLOAT3{ 0.f, 0.f, 0.f };
            bool havePlayer = false;
            if (AppServer::Get())
            {
                auto players = AppServer::Get()->GetPlayerEntities();
                if (!players.empty())
                {
                    float bestSq = FLT_MAX;
                    for (Entity* p : players)
                    {
                        if (!p) continue;
                        XMFLOAT3 pp = p->m_transform.GetPosition();
                        float dx = pp.x - enemyPos.x;
                        float dy = pp.y - enemyPos.y;
                        float dz = pp.z - enemyPos.z;
                        float dsq = dx * dx + dy * dy + dz * dz;
                        if (dsq < bestSq)
                        {
                            bestSq = dsq;
                            playerPos = pp;
                            havePlayer = true;
                        }
                    }
                }
            }

            if (!havePlayer && m_playerCamera)
            {
                playerPos = m_playerCamera->m_transform.GetPosition();
            }

            XMVECTOR ePos = XMLoadFloat3(&enemyPos);
            XMVECTOR pPos = XMLoadFloat3(&playerPos);

            XMVECTOR diff = pPos - ePos;
            float lenSq = XMVectorGetX(XMVector3LengthSq(diff));
            if (lenSq < 1e-6f)
                return; // trop proche ou même position, éviter normalisation

            XMVECTOR dir = XMVector3Normalize(diff);
            XMVECTOR newPos = ePos + dir * m_config.speed * dt;

            XMFLOAT3 out;
            XMStoreFloat3(&out, newPos);

            e->m_transform.SetPosition(out);
        },
        nullptr
    );

    // =========================
    // ATTACK
    // =========================
    m_stateMachine->AddState(
        "Attack",
        [this](Entity* e, float)
        {
            OnAttackEnter(e);
        },
        [this](Entity* e, float dt)
        {
            m_currentAttackCooldown += dt;
            OnAttackUpdate(e, dt);
        },
        [this](Entity* e, float)
        {
            m_currentAttackCooldown = 0.f;
            OnAttackExit(e);
        }
    );

    // =========================
    // TRANSITIONS
    // =========================

    // Idle -> Chase
    m_stateMachine->AddTransition(
        "Idle",
        "Chase",
        {
            [this](Entity*, float)
            {
                return DistanceToPlayer() <= m_config.followDistance || m_config.followDistance < 0.f;
            }
        }
    );

    // Chase -> Attack
    m_stateMachine->AddTransition(
        "Chase",
        "Attack",
        {
            [this](Entity*, float)
            {
                return DistanceToPlayer() <= m_config.attackDistance;
            }
        }
    );

    // Attack -> Idle
    m_stateMachine->AddTransition(
        "Attack",
        "Idle",
        {
            [this](Entity*, float)
            {
                return m_currentAttackCooldown >= m_config.attackCooldown;
            }
        }
    );

    // Chase -> Idle
    m_stateMachine->AddTransition(
        "Chase",
        "Idle",
        {
            [this](Entity*, float)
            {
                return DistanceToPlayer() > m_config.followDistance && m_config.followDistance >= 0.f;
            }
        }
    );

    m_stateMachine->SetInitialState("Idle");
}

// =======================================================================================================================================================
// GHOST ENEMY SCRIPT
// =======================================================================================================================================================

void CapybaraEnemyScript::OnAttackEnter(Entity* e)
{
    // HIT THE PLAYER
    //e->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(Color::DarkRed);

    for (Entity* player : GameManager::GetInstance()->GetSceneManager().GetCurrentScene()->GetEntitiesOfThisScene())
    {
        if (player && player->GetName() == "Player")
        {
            //for (const auto& s : player->GetScripts())
            //{
            //    if (auto hm = dynamic_cast<ScriptHealthManager*>(s.get()))
            //    {
            //        hm->TakeDamage(m_config.damage);
            //        break;
            //    }
            //}
        }
    }
}

void CapybaraEnemyScript::OnAttackExit(Entity* e)
{
    //e->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(m_config.baseColor);
}

// =======================================================================================================================================================
// SHOOTER ENEMY SCRIPT
// =======================================================================================================================================================

void ShooterEnemyScript::OnAttackEnter(Entity* e)
{
    e->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(Color::DarkBlue);
    //e->GetScript<ScriptShoot>()->Shoot();
    // SHOOT A PROJECTILE
}

void ShooterEnemyScript::OnAttackExit(Entity* e)
{
    e->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(m_config.baseColor);
}

// =======================================================================================================================================================
// RAIL BASE ENEMY SCRIPT
// =======================================================================================================================================================

void RailEnemyBaseScript::Init()
{
    EnemyAIScriptBase::Init();

    Scene* scene = GameManager::GetInstance()->GetSceneManager().GetCurrentScene();
    if (!scene)
        return;

    for (Entity* e : scene->GetEntitiesOfThisScene())
    {
        if (e && e->GetName() == "Rails" && !e->HasParent())
            m_rails.push_back(e);
    }

    m_railIndexFloat = 0.f;
}

void RailEnemyBaseScript::Update(float dt)
{
    if (m_rails.empty())
        return;

    EnemyAIScriptBase::Update(dt);

    MoveOnRail(dt);
}

void RailEnemyBaseScript::MoveOnRail(float dt)
{
    m_railIndexFloat += RailDirection() * m_config.speed * dt;

    int railCount = static_cast<int>(m_rails.size());

    if (m_railIndexFloat < 0.f)
        m_railIndexFloat += railCount;
    else if (m_railIndexFloat >= railCount)
        m_railIndexFloat -= railCount;

    int index0 = static_cast<int>(floor(m_railIndexFloat));
    int index1 = (index0 + (RailDirection() > 0 ? 1 : -1) + railCount) % railCount;

    float t = m_railIndexFloat - index0;
    if (t < 0.f) t += 1.f;

    // === POSITIONS ===
    float railHeightOffset = 2.5f;

    XMFLOAT3 pos0 = m_rails[index0]->m_transform.GetPosition();
    XMFLOAT3 pos1 = m_rails[index1]->m_transform.GetPosition();

    XMFLOAT3 interpPos = XMFLOAT3();
    interpPos.x = pos0.x + (pos1.x - pos0.x) * t;
    interpPos.y = pos0.y + (pos1.y - pos0.y) * t;
    interpPos.z = pos0.z + (pos1.z - pos0.z) * t;

    // === ROTATION ===
    XMFLOAT4 q0 = m_rails[index0]->m_transform.GetQuat();
    XMFLOAT4 q1 = m_rails[index1]->m_transform.GetQuat();

    XMVECTOR quat0 = XMLoadFloat4(&q0);
    XMVECTOR quat1 = XMLoadFloat4(&q1);
    XMVECTOR interpQuat = XMQuaternionSlerp(quat0, quat1, t);
    XMVECTOR up = XMVector3Rotate(XMVectorSet(0.f, 1.f, 0.f, 0.f), interpQuat);

    // === APPLY OFFSET ===
    XMVECTOR basePos = XMLoadFloat3(&interpPos);
    XMVECTOR finalPos = basePos + up * railHeightOffset;

    XMFLOAT3 outPos;
    XMStoreFloat3(&outPos, finalPos);

    // === APPLY TRANSFORM ===
    m_pEntity->m_transform.SetPosition(outPos);

    XMFLOAT4 outQuat;
    XMStoreFloat4(&outQuat, interpQuat);
    m_pEntity->m_transform.SetQuat(outQuat);
}

void RailEnemyBaseScript::OnAttackEnter(Entity* e)
{
    e->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(Color::DarkRed);

    // PROBABLY SAME AS GHOST
}

void RailEnemyBaseScript::OnAttackExit(Entity* e)
{
    e->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(m_config.baseColor);
}

RailEnemyBaseScript::RailEnemyBaseScript() : EnemyAIScriptBase(RailEnemyConfig())
{
    m_railIndexFloat = 0.f;
}

// =======================================================================================================================================================
// RAIL FORWARD ENEMY SCRIPT
// =======================================================================================================================================================

float RailEnemyForwardScript::RailDirection() const
{
    return 1.0f;
}

// =======================================================================================================================================================
// RAIL BACKWARD ENEMY SCRIPT
// =======================================================================================================================================================

float RailEnemyBackwardScript::RailDirection() const
{
    return -1.0f;
}