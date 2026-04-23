#include "pch.h"
#include "ComponentLightFader.h"
#include "Entity.h"
#include "Scene.h"

#ifdef min
#undef min
#undef max
#endif

ComponentLightZone::ComponentLightZone(Entity* e)
    : Component(e)
{
}

void ComponentLightZone::Init()
{
    if (!m_pEntity) return;

    m_light = m_pEntity->GetComponent<ComponentLight>();
    if (m_light)
        m_baseIntensity = m_light->GetData().intensity;
}

void ComponentLightZone::Update(float dt)
{
    if (!m_pEntity || !m_light || !m_player) return;

    Scene* scene = m_pEntity->GetScene();
    if (!scene) return;

    XMFLOAT3 lightPos = m_pEntity->m_transform.GetWorldPosition();
    XMFLOAT3 playerPos = m_player->m_transform.GetWorldPosition();

    // -------- light -> player --------
    float playerDist = Distance(lightPos, playerPos);
    float playerFade = ComputeFade(playerDist, m_playerRange);

    // intensité réelle de la lumière
    float lightIntensity = m_baseIntensity * playerFade;
    m_light->SetIntensity(lightIntensity);

    // -------- light -> objects --------
    for (Entity* e : scene->GetEntitiesOfThisScene())
    {
        if (!e) continue;

        auto* mesh = e->GetComponent<ComponentMeshRenderer>();
        if (!mesh) continue;

        XMFLOAT3 objPos = e->m_transform.GetWorldPosition();
        float objDist = Distance(lightPos, objPos);

        if (objDist > m_objectRange) continue;

        float objFade = ComputeFade(objDist, m_objectRange);

        float finalFade = playerFade * objFade;
        finalFade = std::clamp(finalFade, 0.0f, 0.6f);

        XMFLOAT4 col = mesh->GetOverrideColor();

        if (m_affectGlobalLighting)
        {
            col.w = std::max(col.w, finalFade);
        }

        mesh->SetOverrideColor(col);
    }
}

float ComponentLightZone::Distance(const XMFLOAT3& a, const XMFLOAT3& b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return sqrtf(dx * dx + dy * dy + dz * dz);
}

float ComponentLightZone::ComputeFade(float dist, float range)
{
    float t = std::clamp(dist / range, 0.0f, 1.0f);

    // smootherstep
    float s = t * t * t * (t * (t * 6 - 15) + 10);

    return 1.0f - s;
}

void ComponentLightZone::SetPlayer(Entity* player)
{
    m_player = player;
}

void ComponentLightZone::SetPlayerRange(float range)
{
    m_playerRange = range;
}

void ComponentLightZone::SetObjectRange(float range)
{
    m_objectRange = range;
}

void ComponentLightZone::SetAffectGlobalLighting(bool v)
{
    m_affectGlobalLighting = v;
}

std::unique_ptr<Component> ComponentLightZone::Clone() const
{
    return std::make_unique<ComponentLightZone>(*this);
}

ComponentType* ComponentLightZone::GetTag()
{
    m_type = ComponentType::Light;
    return &m_type;
}

void ComponentLightZone::Serialize(nlohmann::json& j) const
{
    j["type"] = "LightZone";
    j["playerRange"] = m_playerRange;
    j["objectRange"] = m_objectRange;
    j["affectGlobal"] = m_affectGlobalLighting;
}

void ComponentLightZone::Deserialize(const nlohmann::json& j)
{
    if (j.contains("playerRange"))
        m_playerRange = j["playerRange"];

    if (j.contains("objectRange"))
        m_objectRange = j["objectRange"];

    if (j.contains("affectGlobal"))
        m_affectGlobalLighting = j["affectGlobal"];
}