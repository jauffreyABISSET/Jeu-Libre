#include "pch.h"
#include "ComponentEvent.h"
#include "Entity.h"
#include <cmath>
#include <cfloat>

ComponentEvent::ComponentEvent(Entity* e) : Component(e)
{
    m_pEntity = e;
}

ComponentEvent::~ComponentEvent()
{
}

void ComponentEvent::Init()
{
    // noop or prepare bounding box if needed later
}

void ComponentEvent::Update(float dt)
{
    (void)dt;
}

void ComponentEvent::FixedUpdate(float dt)
{
    (void)dt;

    if (m_triggerEntity.empty()) return;

    XMFLOAT3 ownerPos = m_pEntity->m_transform.GetPosition();
    float minDist = FLT_MAX;
    bool anyValid = false;

    for (Entity* e : m_triggerEntity) {
        if (!e) continue;
        XMFLOAT3 trgPos = e->m_transform.GetPosition();
        float dx = trgPos.x - ownerPos.x;
        float dy = trgPos.y - ownerPos.y;
        float dz = trgPos.z - ownerPos.z;
        float dist = std::sqrt(dx * dx + dy * dy + dz * dz);
        if (dist < minDist) minDist = dist;
        anyValid = true;
    }

    if (!anyValid) return;

    m_distanceToTrigger = minDist;

    if (m_distanceToTrigger < m_triggerEventRange)
    {
        if (!m_playerInside)
        {
            m_playerInside = true;
            if (OnPlayerEnter && (m_maxEnterTriggerCount == -1 || m_enterTriggerCount < m_maxEnterTriggerCount)) {
                OnPlayerEnter();
                m_enterTriggerCount++;
            }
        }

        // stay event
        if (m_playerInside && (m_maxStayTriggerCount == -1 || m_stayTriggerCount < m_maxStayTriggerCount)) {
            if (OnPlayerStay) {
                OnPlayerStay();
                m_stayTriggerCount++;
            }
        }
    }
    else
    {
        if (m_playerInside)
        {
            m_playerInside = false;
            // exit event
            if (OnPlayerExit && (m_maxExitTriggerCount == -1 || m_exitTriggerCount < m_maxExitTriggerCount)) {
                OnPlayerExit();
                m_exitTriggerCount++;
            }
        }
    }
}

std::unique_ptr<Component> ComponentEvent::Clone() const
{
    return std::make_unique<ComponentEvent>(*this);
}

ComponentType* ComponentEvent::GetTag()
{
    return new ComponentType(ComponentType::BoxEvent);
}

void ComponentEvent::Serialize(nlohmann::json& j) const
{
    j["type"] = "ComponentBoxEvent";
    j["triggerEventRange"] = m_triggerEventRange;
}

void ComponentEvent::Deserialize(const nlohmann::json& j)
{
    if (j.contains("triggerEventRange")) {
        m_triggerEventRange = j["triggerEventRange"].get<float>();
    }
}

void ComponentEvent::SetDistanceToTrigger(float range)
{
    m_triggerEventRange = range;
}

void ComponentEvent::SetTrigger(Entity* triggerEntity)
{
    if (!triggerEntity) return;
    m_triggerEntity.push_back(triggerEntity);
}

void ComponentEvent::SetTrigger(const std::vector<Entity*> triggerEntities)
{
    m_triggerEntity = triggerEntities;
}

void ComponentEvent::SetEventEnter(std::function<void()> event, int maxTrigger)
{
    OnPlayerEnter = event;
    m_maxEnterTriggerCount = maxTrigger;
}

void ComponentEvent::SetEventStay(std::function<void()> event, int maxTrigger)
{
    OnPlayerStay = event;
    m_maxStayTriggerCount = maxTrigger;
}

void ComponentEvent::SetEventExit(std::function<void()> event, int maxTrigger)
{
    OnPlayerExit = event;
    m_maxExitTriggerCount = maxTrigger;
}

