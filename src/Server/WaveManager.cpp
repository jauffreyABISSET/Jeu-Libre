#include "pch.h"
#include "WaveManager.h"
#include "AppServer.h"

void WaveManagerScript::Init()
{
    GameManager* gm = GameManager::GetInstance();
    m_sceneManager = &gm->GetSceneManager();
	m_waveTimer = 5;
    std::cerr << "[WaveManager] Init: maxWaves=" << m_maxWaves << " maxEnemies=" << m_maxEnemies << " waveDuration=" << m_waveDuration << "\n";
}

void WaveManagerScript::Update(float dt)
{
    m_waveTimer -= dt;

    m_aliveEnemies.erase(std::remove_if(m_aliveEnemies.begin(), m_aliveEnemies.end(), [](Entity* e)
        {
            return !e || !e->IsActive();
        }),
        m_aliveEnemies.end()
    );

    if (GetKeyUp(Keyboard::G))
    {
        for (Entity* entity : m_aliveEnemies)
        {
            entity->SetActive(false);
        }
    }

    const bool unlimited = (m_maxWaves <= 0);
    if ((m_aliveEnemies.empty() || m_waveTimer <= 0.f) && (unlimited || m_currentWave < m_maxWaves))
    {
        SpawnWave();

        GameManager* gm = GameManager::GetInstance();
        if (gm)
        {
            SceneManager& sm = gm->GetSceneManager();
        }
    }

    // --- nouvelle détection: si toutes les vagues ont été jouées et plus d'ennemis vivant -> notifier (once)
    bool finishedAllWaves = (m_maxWaves > 0) && (m_currentWave >= m_maxWaves);
    if (finishedAllWaves && m_aliveEnemies.empty() && !m_notifiedRoomCleared)
    {
        m_notifiedRoomCleared = true;

        // calcule un centre de la "zone" :
        XMFLOAT3 center{0.f, 0.f, 0.f};
        if (m_hasSpawnZone)
        {
            const auto& min = m_spawnZone.first;
            const auto& max = m_spawnZone.second;
            center.x = (min.x + max.x) * 0.5f;
            center.y = (min.y + max.y) * 0.5f;
            center.z = (min.z + max.z) * 0.5f;
        }
        else if (m_pEntity)
        {
            // fallback : position monde du premier enfant / entité de la salle
            auto children = m_pEntity->GetChildren();
            if (!children.empty())
            {
                center = children.front()->m_transform.GetWorldPosition();
            }
            else
            {
                center = m_pEntity->m_transform.GetWorldPosition();
            }
        }

        // Log diagnostique
        std::cerr << "[WaveManager] Room cleared notification center=("
                  << center.x << "," << center.y << "," << center.z << ")\n";

        // Appel serveur pour broadcast — implémente BroadcastRoomCleared dans AppServer
        if (AppServer::Get())
        {
            AppServer::Get()->BroadcastRoomCleared(sceneToSpawn, center);
        }
    }
}

void WaveManagerScript::SetMaxWaves(int value)
{
    m_maxWaves = value;
}

void WaveManagerScript::SetMaxEnemiesPerWave(int value)
{
    m_maxEnemies = value;
}

void WaveManagerScript::SpawnOneEnemy()
{
    Scene* scene = GameManager::GetInstance()->GetSceneManager().GetCurrentScene();
    if (!scene) return;

    XMFLOAT3 spawnPos = RandomSpawnAroundPlayer();
    Entity* enemy = EnemyFactory::SpawnCapybara(scene, spawnPos);
    if (!enemy) return;

    enemy->m_transform.SetPosition(spawnPos);

    float halfHeight = 0.5f;

    if (auto* mr = enemy->GetComponent<ComponentMeshRenderer>())
    {
        if (auto* geo = mr->GetGeometry())
        {
            XMFLOAT3 mn = geo->GetLocalMin();
            XMFLOAT3 mx = geo->GetLocalMax();
            XMFLOAT3 worldScale = enemy->m_transform.GetWorldScale();
            halfHeight = ((mx.y - mn.y) * 0.5f) * worldScale.y;
        }
        else
        {
            XMFLOAT3 worldScale = enemy->m_transform.GetWorldScale();
            halfHeight = XMMax(0.5f, fabsf(worldScale.y) * 0.5f);
        }
    }
    else
    {
        XMFLOAT3 worldScale = enemy->m_transform.GetWorldScale();
        halfHeight = XMMax(0.5f, fabsf(worldScale.y) * 0.5f);
    }

    XMFLOAT3 finalPos = spawnPos;
    finalPos.y = spawnPos.y + halfHeight + 0.05f;
    enemy->m_transform.SetPosition(finalPos);

    if (auto* rb = enemy->GetComponent<ComponentRigidBody>())
    {
        rb->SetVelocity(XMFLOAT3{ 0.f, 0.f, 0.f });
        rb->SetKinematic(false);
    }

    m_aliveEnemies.push_back(enemy);

    if (AppServer::Get())
    {
        uint32_t netId = AppServer::Get()->GetNetEntityId(enemy);
        if (netId == 0) {
            netId = AppServer::Get()->RegisterNetEntity(enemy);
            std::cerr << "WaveManager: registered net entity id=" << netId << " entityID=" << enemy->GetID() << "\n";
        }

        XMFLOAT3 pos = enemy->m_transform.GetPosition();
        XMFLOAT4 quat = enemy->m_transform.GetQuat();

        AppServer::Get()->BroadcastEnemySpawn(sceneToSpawn, netId, EnemyType::CAPYBARA, pos, quat);
    }
}

XMFLOAT3 WaveManagerScript::RandomSpawnAroundPlayer()
{
    XMFLOAT3 pos = XMFLOAT3(0.f, 0.f, 0.f);

    if (m_hasSpawnZone)
    {
        const XMFLOAT3& min = m_spawnZone.first;
        const XMFLOAT3& max = m_spawnZone.second;

        pos.x = Random::GetFloat(min.x, max.x);
        pos.y = Random::GetFloat(min.y, max.y);
        pos.z = Random::GetFloat(min.z, max.z);

        return pos;
    }

    if (m_pEntity && !m_pEntity->GetChildren().empty())
    {
        auto* child = m_pEntity->GetChildren()[0];

        XMFLOAT3 worldPos = child->m_transform.GetWorldPosition();
        XMFLOAT3 worldScale = child->m_transform.GetWorldScale();

        float halfX = XMMax(0.5f, fabsf(worldScale.x) * 0.5f);
        float halfY = XMMax(0.5f, fabsf(worldScale.y) * 0.5f);
        float halfZ = XMMax(0.5f, fabsf(worldScale.z) * 0.5f);

        pos.x = Random::GetFloat(worldPos.x - halfX, worldPos.x + halfX);
        pos.z = Random::GetFloat(worldPos.z - halfZ, worldPos.z + halfZ);

        pos.y = worldPos.y + halfY + 0.05f;
    }

    return pos;
}

std::unique_ptr<Script> WaveManagerScript::Clone() const
{
    auto clone = std::make_unique<WaveManagerScript>();

    clone->m_currentWave = m_currentWave;
    clone->m_lastWaveEnemyCount = m_lastWaveEnemyCount;
    clone->m_waveDuration = m_waveDuration;
    clone->m_waveTimer = m_waveTimer;

    clone->m_aliveEnemies.clear();

    clone->m_spawnZone = m_spawnZone;
    clone->m_hasSpawnZone = m_hasSpawnZone;

    return clone;
}

int WaveManagerScript::GetCurrentWave() const
{
    return m_currentWave;
}

bool WaveManagerScript::IsWaveInProgress() const
{
    return !m_aliveEnemies.empty();
}

void WaveManagerScript::SpawnWave()
{
    m_currentWave++;
    m_waveTimer = m_waveDuration;

    int minEnemies = m_lastWaveEnemyCount;
    int maxEnemies = m_lastWaveEnemyCount + 3;
    
    if (m_currentWave == 1)
        minEnemies = maxEnemies = 3;

    int effectiveMax = (m_maxEnemies > 0) ? m_maxEnemies : (m_lastWaveEnemyCount + 3);
    if (effectiveMax < 1) effectiveMax = 3;

    if (maxEnemies > effectiveMax) maxEnemies = effectiveMax;
    if (maxEnemies < minEnemies) maxEnemies = minEnemies;

    int enemyCount = Random::GetInt(minEnemies, maxEnemies);
    m_lastWaveEnemyCount = enemyCount;

    for (int i = 0; i < enemyCount; ++i)
        SpawnOneEnemy();
}

void WaveManagerScript::SetSpawnZone(const std::pair<XMFLOAT3, XMFLOAT3>& zone)
{
    m_spawnZone = zone;
    m_hasSpawnZone = true;
}