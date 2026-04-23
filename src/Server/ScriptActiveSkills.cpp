#include "pch.h"
#include "ScriptStats.h"
#include "ScriptActiveSkills.h"
#include "NetWork/SerializerNetwork.h"
#include "NetWork/NetBridge.h"

#define MAX_NB_SKILLS 3

void ScriptActiveSkills::Init()
{

}

void ScriptActiveSkills::Update(float dt)
{
    if (!m_pEntity) return;

    // --- PROJECTILES ---
    for (auto it = m_activeProjectiles.begin(); it != m_activeProjectiles.end(); )
    {
        Entity* proj = *it;

        if (!proj || proj->IsDestroyed())
        {
            it = m_activeProjectiles.erase(it);
            continue;
        }

        proj->m_transform.GoForward(10.f, dt);
        ++it;
    }

    // --- LIGHTNING BOLTS ---
    for (auto it = m_lightningBolts.begin(); it != m_lightningBolts.end(); )
    {
        Entity* bolt = *it;

        if (!bolt || bolt->IsDestroyed())
        {
            it = m_lightningBolts.erase(it);
            continue;
        }

        bolt->m_transform.Translate(XMFLOAT3(0.f, -8.f, 0.f), dt);
        ++it;
    }
}

void ScriptActiveSkills::HandleInputs(const std::vector<PlayerState>& states, const std::vector<PlayerState>& prevStates)
{
    auto HasState = [](const std::vector<PlayerState>& vec, PlayerState s)
        {
            return std::find(vec.begin(), vec.end(), s) != vec.end();
        };

    int nbSkill = 0;

    if (HasState(states, PlayerState::AttackSpecial1) && !HasState(prevStates, PlayerState::AttackSpecial1))
        nbSkill = 1;

    if (HasState(states, PlayerState::AttackSpecial2) && !HasState(prevStates, PlayerState::AttackSpecial2))
        nbSkill = 2;

    if (HasState(states, PlayerState::AttackSpecial3) && !HasState(prevStates, PlayerState::AttackSpecial3))
        nbSkill = 3;

    if (nbSkill == 0 || nbSkill > m_maxActiveSkillLevel)
        return;

    PlayerClass playerClass = m_pEntity->GetScript<ScriptStats>()->GetPlayerClass();

    switch (playerClass)
    {
    case PlayerClass::MAGE:
        CastMageSkill(nbSkill);
        break;
    }
}

void ScriptActiveSkills::CastMageSkill(int nbSkill)
{
    switch (nbSkill)
    {
    case 1:
        SkillIgnis();
        break;

    case 2:
        SkillLightningBolt();
        break;

    case 3:
        SkillHollowPurple();
        break;
    }
}

void ScriptActiveSkills::SkillIgnis()
{
    GameManager* gm = GameManager::GetInstance();
    if (!gm) return;

    Scene* current = gm->GetSceneManager().GetCurrentScene();
    if (!current) return;

    EntityManager* em = &gm->GetEntityManager();
    if (!current) return;

    XMFLOAT3 pos = m_pEntity->m_transform.GetPosition();
    XMFLOAT3 forward = m_pEntity->m_transform.GetForwardFromEntity();

    pos.x += forward.x * 2.0f;
    pos.y += forward.y * 2.0f;
    pos.z += forward.z * 2.0f;

    // Local prediction: create local ignis for immediate feedback
    Material* coreMat = new Material();
    coreMat->SetColor(Color::Coral);

    Entity* ignis = current->CreateEntity();
    ignis->SetName("Mage_Ignis");

    ignis->AddComponent<ComponentSphereCollider>();
    ignis->AddComponent<ComponentCollider>();

    ignis->AddComponent<ComponentMeshRenderer>()
        ->SetGeometry(GeometryFactory::CreateSphere());

    ignis->GetComponent<ComponentMeshRenderer>()->SetMaterial(coreMat);
    ignis->m_transform.SetScale(0.4f);

    auto* particles = ignis->AddComponent<ComponentParticleEmiter>();
    particles->SetAllParameters(
        200.f,
        0.4f,
        6.f,
        6.f,
        60.f,
        Color::Orange,
        XMFLOAT3(0, 0, 1)
    );

    ignis->m_transform.SetPosition(
        pos.x + forward.x * 2.0f,
        pos.y + forward.y * 2.0f,
        pos.z + forward.z * 2.0f
    );

    m_activeProjectiles.push_back(ignis);

    Bousk::SerializerNetwork::SerializerNetwork s;
    s.write(static_cast<Bousk::uint8>(NetMsg::Biome3));
    s.write(static_cast<Bousk::uint8>(NetMsg::Projectile));
    s.write(std::string("Mage_Ignis"));
    s.write(pos);
    s.write(m_pEntity->m_transform.GetQuat());

    std::string payload(reinterpret_cast<const char*>(s.buffer()), s.bufferSize());

    Net_SendMsg(NetMsg::Biome3, NetMsg::Projectile, payload, 0);
}

void ScriptActiveSkills::SkillLightningBolt()
{
    GameManager* gm = GameManager::GetInstance();
    if (!gm) return;

    Scene* current = gm->GetSceneManager().GetCurrentScene();
    if (!current) return;

    XMFLOAT3 pos = m_pEntity->m_transform.GetPosition();
    XMFLOAT3 forward = m_pEntity->m_transform.GetForwardFromEntity();

    pos.x += forward.x * 5.0f;
    pos.z += forward.z * 5.0f;

    pos.y += 15.0f;

    auto created = current->CreatePrefabs("Mage_LightningBolt", pos, m_pEntity->m_transform.GetQuat());

    if (!created.empty())
    {
        Entity* bolt = created[0];
        bolt->SetActive(true);

        bolt->m_transform.SetPosition(
            pos.x,
            pos.y - 6.0f,
            pos.z
        );

        m_lightningBolts.push_back(bolt);
    }
}

void ScriptActiveSkills::SkillHollowPurple()
{
    GameManager* gm = GameManager::GetInstance();
    if (!gm) return;

    Scene* current = gm->GetSceneManager().GetCurrentScene();
    if (!current) return;

    XMFLOAT3 pos = m_pEntity->m_transform.GetPosition();
    XMFLOAT3 forward = m_pEntity->m_transform.GetForwardFromEntity();

    pos.x += forward.x * 4.0f;
    pos.y += forward.y * 2.0f;
    pos.z += forward.z * 4.0f;

    auto created = current->CreatePrefabs("Mage_HollowPurple", pos, m_pEntity->m_transform.GetQuat());

    if (!created.empty())
    {
        Entity* orb = created[0];
        orb->SetActive(true);

        orb->m_transform.SetPosition(
            pos.x + forward.x * 3.0f,
            pos.y,
            pos.z + forward.z * 3.0f
        );

        m_activeProjectiles.push_back(orb);
    }
}

void ScriptActiveSkills::UpgradeActiveSkill()
{
    if (m_maxActiveSkillLevel < MAX_NB_SKILLS)
    {
        m_maxActiveSkillLevel++;
    }
}

std::unique_ptr<Script> ScriptActiveSkills::Clone() const
{
	return std::make_unique<ScriptActiveSkills>(*this);
}