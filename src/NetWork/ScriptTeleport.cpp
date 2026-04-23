#include "pch.h"
#include "ScriptTeleport.h"

void ScriptTeleport::Init()
{
    if (!m_hasInitial && m_pEntity)
    {
        m_initialPos = m_pEntity->m_transform.GetPosition();
        m_hasInitial = true;
    }
}

void ScriptTeleport::Update(float dt)
{
    if (!m_pEntity) return;

    XMFLOAT3 pos = m_pEntity->m_transform.GetPosition();

    if (pos.y <= -10.0f)
    {
        m_pEntity->m_transform.SetPosition(m_initialPos);
        std::cerr << "ScriptTeleport: entity teleported to initial position (" 
                  << m_initialPos.x << "," << m_initialPos.y << "," << m_initialPos.z << ")\n";
    }
}

std::unique_ptr<Script> ScriptTeleport::Clone() const
{
    return std::make_unique<ScriptTeleport>(*this);
}