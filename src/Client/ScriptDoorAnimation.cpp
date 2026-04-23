#include "pch.h"
#include "ScriptDoorAnimation.h"

void ScriptDoorAnimation::PlayAnimation()
{
	playing = true;

	XMFLOAT3 lastworldpos = m_pEntity->m_transform.GetPosition();
	m_pEntity->RemoveParent();
	m_pEntity->m_transform.SetPositionNoRecord(lastworldpos);
	m_lastOPsNoRecord = lastworldpos;
}

void ScriptDoorAnimation::Init()
{
	m_parent = m_pEntity->GetParent();

	if (m_pEntity->GetName() == "DoorNorth") {
		m_doorObjectif = m_parent->GetChildByName("GliderNorth");
	}
	else if (m_pEntity->GetName() == "DoorEast") {
		m_doorObjectif = m_parent->GetChildByName("GliderEast");
	}
	else if (m_pEntity->GetName() == "DoorSouth") {
		m_doorObjectif = m_parent->GetChildByName("GliderSouth");
	}
	else if (m_pEntity->GetName() == "DoorWest") {
		m_doorObjectif = m_parent->GetChildByName("GliderWest");
	}

	m_pEntity->AddComponent<ComponentEvent>();
}

void ScriptDoorAnimation::Update(const float dt)
{
	if (m_trigger == nullptr && once != true) {

		m_trigger = AppClient::GetAppClient()->GetLocalPlayer()->GetEntity();
	}
	else {
		m_pEntity->GetComponent<ComponentEvent>()->SetTrigger(m_trigger);
		m_pEntity->GetComponent<ComponentEvent>()->SetDistanceToTrigger(10.5f);
		m_pEntity->GetComponent<ComponentEvent>()->SetEventEnter([this]() {
			PlayAnimation();
			});

		once = true;
	}

	if (playing) {
		m_pEntity->m_transform.Translate(XMFLOAT3(0,1,0), dt);
	}
}
