#include "pch.h"
#include "ScriptEventRooms.h"

void ScriptEventRooms::Init()
{
	m_events.clear();
	GenerateEvents();

	if (!m_events.empty())
		m_idxEvent = Random::GetInt(0, static_cast<int>(m_events.size()) - 1);
	else
		m_idxEvent = 0;
}

void ScriptEventRooms::SetSpecificIndex(int index)
{
	if (index >= 0 && index < static_cast<int>(m_events.size())) {
		m_idxEvent = index;
	}
}

void ScriptEventRooms::Update(float dt)
{
	(void)dt;
}

void ScriptEventRooms::FixedUpdate(float dt)
{
	(void)dt;
}

void ScriptEventRooms::GenerateEvents()
{
	NetMsg biomeMsg = NetMsg::Biome1;
	if (m_pEntity) {
		Scene* scene = m_pEntity->GetScene();
		if (scene) {
			std::string sname = scene->GetName();
			if (sname.find("Biome1") != std::string::npos) biomeMsg = NetMsg::Biome1;
			else if (sname.find("Biome2") != std::string::npos) biomeMsg = NetMsg::Biome2;
			else if (sname.find("Biome3") != std::string::npos) biomeMsg = NetMsg::Biome3;
		}
	}

	m_events.clear();

	m_events.push_back([this, biomeMsg]() { Event1(biomeMsg); });
	m_events.push_back([this, biomeMsg]() { Event1(biomeMsg); });
	m_events.push_back([this, biomeMsg]() { Event1(biomeMsg); });
	m_events.push_back([this, biomeMsg]() { Event1(biomeMsg); });
	m_events.push_back([this, biomeMsg]() { Event1(biomeMsg); });
	m_events.push_back([this, biomeMsg]() { Event1(biomeMsg); });
	m_events.push_back([this, biomeMsg]() { Event1(biomeMsg); });
	m_events.push_back([this, biomeMsg]() { Event1(biomeMsg); });
}

void ScriptEventRooms::ActivateEvent()
{
	if (m_idxEvent >= 0 && m_idxEvent < static_cast<int>(m_events.size())) {
		m_events[m_idxEvent]();
	}
}

void ScriptEventRooms::Event1(NetMsg msg)
{
	m_pEntity->AddScript<WaveManagerScript>();
	WaveManagerScript* wave = m_pEntity->GetScript<WaveManagerScript>();
	if (!wave) return;

	wave->SetSceneToSpawn(msg);
	wave->SetMaxWaves(1);

	for (Entity* child : m_pEntity->GetChildren())
	{
		if (!child) continue;
		if (child->GetName() == "Spawner")
		{
			ComponentBoxCollider* box = child->AddComponent<ComponentBoxCollider>();
			wave->SetSpawnZone(box->GetGlobalBounce());

			child->RemoveComponent<ComponentBoxCollider>();
			child->SetActive(false);

			continue;
		}
	}
}

void ScriptEventRooms::Event2(NetMsg msg)
{
	m_pEntity->AddScript<WaveManagerScript>();
	WaveManagerScript* wave = m_pEntity->GetScript<WaveManagerScript>();
	if (!wave) return;

	wave->SetSceneToSpawn(msg);
	wave->SetMaxWaves(2);

	for (Entity* child : m_pEntity->GetChildren())
	{
		if (!child) continue;
		if (child->GetName() == "Spawner")
		{
			ComponentBoxCollider* box = child->AddComponent<ComponentBoxCollider>();
			wave->SetSpawnZone(box->GetGlobalBounce());
			child->RemoveComponent<ComponentBoxCollider>();

			child->SetActive(false);
			continue;
		}
	}
}


void ScriptEventRooms::Event3(NetMsg msg)
{
	m_pEntity->AddScript<WaveManagerScript>();
	WaveManagerScript* wave = m_pEntity->GetScript<WaveManagerScript>();
	if (!wave) return;

	wave->SetSceneToSpawn(msg);
	wave->SetMaxWaves(2);

	for (Entity* child : m_pEntity->GetChildren())
	{
		if (!child) continue;
		if (child->GetName() == "Spawner")
		{
			ComponentBoxCollider* box = child->AddComponent<ComponentBoxCollider>();
			wave->SetSpawnZone(box->GetGlobalBounce());
			child->RemoveComponent<ComponentBoxCollider>();

			child->SetActive(false);

			continue;
		}
	}
}

void ScriptEventRooms::Event4(NetMsg msg)
{
	for (Entity* child : m_pEntity->GetChildren())
	{
		if (!child) continue;
		if (child->GetName() == "Spawner")
		{
			AppServer* app = GameManager::GetInstance()->GetAppManager().GetAppInstance<AppServer>();

			ComponentBoxCollider* box = child->AddComponent<ComponentBoxCollider>();

			XMFLOAT3 center = { 0.f, 0.f, 0.f };
			center.x = (box->GetGlobalBounce().first.x + box->GetGlobalBounce().second.x) / 2.f;
			center.y = (box->GetGlobalBounce().first.y + box->GetGlobalBounce().second.y) / 2.f;
			center.z = (box->GetGlobalBounce().first.z + box->GetGlobalBounce().second.z) / 2.f;

			child->RemoveComponent<ComponentBoxCollider>();

			app->BroadcastItem(msg, ItemType::Chest, center);

			child->SetActive(false);

			continue;
		}
	}
}

void ScriptEventRooms::Event5(NetMsg msg)
{
	for (Entity* child : m_pEntity->GetChildren())
	{
		if (!child) continue;
		if (child->GetName() == "Spawner")
		{
			AppServer* app = GameManager::GetInstance()->GetAppManager().GetAppInstance<AppServer>();

			ComponentBoxCollider* box = child->AddComponent<ComponentBoxCollider>();

			XMFLOAT3 center = { 0.f, 0.f, 0.f };
			center.x = (box->GetGlobalBounce().first.x + box->GetGlobalBounce().second.x) / 2.f;
			center.y = (box->GetGlobalBounce().first.y + box->GetGlobalBounce().second.y) / 2.f;
			center.z = (box->GetGlobalBounce().first.z + box->GetGlobalBounce().second.z) / 2.f;

			child->RemoveComponent<ComponentBoxCollider>();

			app->BroadcastItem(msg, ItemType::WeaponType, center);

			child->SetActive(false);

			continue;
		}
	}
}

void ScriptEventRooms::Event6(NetMsg msg)
{
	for (Entity* child : m_pEntity->GetChildren())
	{
		if (!child) continue;
		if (child->GetName() == "Spawner")
		{
			AppServer* app = GameManager::GetInstance()->GetAppManager().GetAppInstance<AppServer>();

			ComponentBoxCollider* box = child->AddComponent<ComponentBoxCollider>();

			XMFLOAT3 center = { 0.f, 0.f, 0.f };
			center.x = (box->GetGlobalBounce().first.x + box->GetGlobalBounce().second.x) / 2.f;
			center.y = (box->GetGlobalBounce().first.y + box->GetGlobalBounce().second.y) / 2.f;
			center.z = (box->GetGlobalBounce().first.z + box->GetGlobalBounce().second.z) / 2.f;

			child->RemoveComponent<ComponentBoxCollider>();

			app->BroadcastItem(msg, ItemType::Potion, center);

			child->SetActive(false);

			continue;
		}
	}
}


void ScriptEventRooms::Event7(NetMsg msg)
{
	m_pEntity->AddScript<WaveManagerScript>();
	WaveManagerScript* wave = m_pEntity->GetScript<WaveManagerScript>();
	if (!wave) return;

	wave->SetSceneToSpawn(msg);
	wave->SetMaxWaves(1);
	wave->SetMaxEnemiesPerWave(1);

	for (Entity* child : m_pEntity->GetChildren())
	{
		if (!child) continue;
		if (child->GetName() == "Spawner")
		{
			ComponentBoxCollider* box = child->AddComponent<ComponentBoxCollider>();
			wave->SetSpawnZone(box->GetGlobalBounce());
			child->RemoveComponent<ComponentBoxCollider>();
			child->RemoveComponent<ComponentCollider>();
			child->SetActive(false);
			continue;
		}
	}
}

void ScriptEventRooms::Event8(NetMsg msg)
{
	for (Entity* child : m_pEntity->GetChildren())
	{
		if (!child) continue;
		if (child->GetName() == "Spawner")
		{
			ComponentBoxCollider* boxComp = child->AddComponent<ComponentBoxCollider>();
			auto bounds = boxComp->GetGlobalBounce();
			XMFLOAT3 pos = {
				(bounds.first.x + bounds.second.x) * 0.5f,
				(bounds.first.y + bounds.second.y) * 0.5f,
				(bounds.first.z + bounds.second.z) * 0.5f
			};
			child->RemoveComponent<ComponentBoxCollider>();

			Scene* scene = m_pEntity->GetScene();
			if (!scene) {
				child->SetActive(false);
				continue;
			}

			Entity* spawned = EnemyFactory::SpawnCapybara(scene, pos);
			if (!spawned) {
				child->SetActive(false);
				continue;
			}

			if (AppServer::Get())
			{
				uint32_t netId = AppServer::Get()->RegisterNetEntity(spawned);
				XMFLOAT4 quat = spawned->m_transform.GetQuat();
				AppServer::Get()->BroadcastEnemySpawn(msg, netId, EnemyType::CAPYBARA, pos, quat);
			}

			child->SetActive(false);
			continue;
		}
	}
}