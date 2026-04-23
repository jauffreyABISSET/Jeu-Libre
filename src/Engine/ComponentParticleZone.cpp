#include "pch.h"
#include "ComponentParticleEmiter.h"
#include "Render/ParticleManager.h"

ComponentParticleZone::ComponentParticleZone(Entity* e)
    : Component(e)
{
}

void ComponentParticleZone::Init()
{
    if (!m_pEntity) return;

    m_emitter = m_pEntity->GetComponent<ComponentParticleEmiter>();
    if (m_emitter)
    {
        m_baseRate = m_emitter->GetEmissionRate();
        m_baseSize = m_emitter->GetParticleSize();
    }
}

void ComponentParticleZone::Update(float dt)
{
    if (!m_pEntity || !m_emitter || !m_player) return;

    XMFLOAT3 emitterPos = m_pEntity->m_transform.GetWorldPosition();
    XMFLOAT3 playerPos = m_player->m_transform.GetWorldPosition();

    float dist = Distance(emitterPos, playerPos);
    float fade = ComputeFade(dist, m_playerRange);

    m_emitter->SetVisibility(fade);

    float newRate = m_baseRate * fade;

    if (newRate < 1.0f) newRate = 0.0f;

    m_emitter->SetEmissionRate(newRate);

    // Shrink particle size when player moves away; min configurable via m_minParticleSize
    float minSize = m_minParticleSize;
    float newSize = m_baseSize;
    if (m_baseSize > minSize)
    {
        newSize = minSize + (m_baseSize - minSize) * fade;
    }
    newSize = std::clamp(newSize, minSize, XMMax(minSize, m_baseSize));
    m_emitter->SetParticleSize(newSize);
}

float ComponentParticleZone::Distance(const XMFLOAT3& a, const XMFLOAT3& b) const
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

float ComponentParticleZone::ComputeFade(float dist, float range) const
{
    float t = std::clamp(dist / range, 0.0f, 1.0f);
    // smootherstep
    float s = t * t * t * (t * (t * 6 - 15) + 10);
    return 1.0f - s;
}

void ComponentParticleZone::SetPlayer(Entity* player)
{
    m_player = player;
}

void ComponentParticleZone::SetPlayerRange(float range)
{
    m_playerRange = range;
}

void ComponentParticleZone::SetAffectGlobal(bool v)
{
    m_affectGlobal = v;
}

std::unique_ptr<Component> ComponentParticleZone::Clone() const
{
    return std::make_unique<ComponentParticleZone>(*this);
}

ComponentType* ComponentParticleZone::GetTag()
{
    m_type = ComponentType::Light;
    return &m_type;
}

void ComponentParticleZone::Serialize(nlohmann::json& j) const
{
    j["type"] = "ParticleZone";
    j["playerRange"] = m_playerRange;
    j["affectGlobal"] = m_affectGlobal;
}

void ComponentParticleZone::Deserialize(const nlohmann::json& j)
{
    if (j.contains("playerRange")) m_playerRange = j["playerRange"].get<float>();
    if (j.contains("affectGlobal")) m_affectGlobal = j["affectGlobal"].get<bool>();
}