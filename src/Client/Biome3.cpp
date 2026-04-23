#include "pch.h"
#include "Biome3.h"

void Biome3::Init()
{
    m_gm = GameManager::GetInstance();
    m_sm = &m_gm->GetSceneManager();
    m_em = &m_gm->GetEntityManager();
    m_lm = &m_gm->GetLightManager();

	LockMouseCursor(true);
    ShowMouseCursor(false);

    m_player = AppClient::GetAppClient()->GetLocalPlayer();

    auto& loader = NetWork::LoadOBJ::Get();

    loader.Add("BasicRoom", "../../res/OBJ/Temple/TempleBasicRoom.obj");
    loader.Add("TempleRoomBoss", "../../res/OBJ/Temple/TempleRoomBoss.obj");
    loader.Add("Capybara", "../../res/OBJ/Enemies/Capybara.obj");
    loader.Add("Chest", "../../res/OBJ/Items/Chest.obj");
    loader.Add("WarriorCharacter", "../../res/OBJ/Warrior/Warrior.obj");
    loader.Add("BulletBasic", "../../res/OBJ/Bullets/BasicBullet.obj");

    loader.PreloadAll();

    AppClient::GetAppClient()->SendStats();
}

void Biome3::Update(const GameTimer& gt)
{
    std::unordered_map<uint32_t, NetEntityCmd> localCmdsMap;
    {
        std::lock_guard<std::mutex> lk(m_netCmdsMutex);
        if (!m_pendingCmds.empty()) {
            localCmdsMap.swap(m_pendingCmds);
        }
    }

    if (!localCmdsMap.empty())
    {
        for (const auto& kv : localCmdsMap)
        {
            const NetEntityCmd& cmd = kv.second;

            auto itExists = m_networkEntities.find(cmd.netId);
            if (itExists != m_networkEntities.end() && itExists->second)
            {
                Entity* existing = itExists->second;
                existing->m_transform.SetPosition(cmd.pos);
                existing->m_transform.SetQuat(cmd.quat);

                continue;
            }

            Entity* e = nullptr;
            if (cmd.type != EnemyType::NONE) {
                e = EnemyFactory::SpawnCapybara(this, cmd.pos);

                e->SetName("Enemy_" + std::to_string(cmd.netId));
                e->m_transform.SetPosition(cmd.pos);
                e->m_transform.SetQuat(cmd.quat);

                m_networkEntities[cmd.netId] = e;
            }

            if (cmd.bulletType != BulletType::NONE)
            {
                e = BulletFactory::SpawnBullet(this, cmd.bulletType, cmd.pos, cmd.quat);

                e->SetName("Bullet_" + std::to_string(cmd.netId));
                e->m_transform.SetPosition(cmd.pos);
                e->m_transform.SetQuat(cmd.quat);

                m_networkEntities[cmd.netId] = e;
            }
        }
    }

    std::unordered_map<ItemType, XMFLOAT3> localItems;
    {
        std::lock_guard<std::mutex> lk(m_itemMutex);
        if (!m_pendingItems.empty()) localItems.swap(m_pendingItems);
    }

    if (!localItems.empty())
    {
        for (const auto& kv : localItems)
        {
            const ItemType& type = kv.first;
            const XMFLOAT3& pos = kv.second;
            if (type == ItemType::Chest)
                Itemfactory::Item::SpawnChest(this, pos);
            if (type == ItemType::WeaponType) {
                AppClient* appClient = AppClient::GetAppClient();
                ScriptStats* stats = appClient->GetLocalPlayer()->GetEntity()->GetScript<ScriptStats>();
                PlayerClass playerClass = stats->GetPlayerClass();

                Itemfactory::Item::SpawnWeapon(this, pos, playerClass);
            }
            if (type == ItemType::Potion)
                Itemfactory::Item::SpawnHealthPotion(this, pos);
        }
    }

    if (!m_pendingSpawns.empty())
    {
        std::vector<RoomNetData> localSpawns;
        {
            std::lock_guard<std::mutex> lk(m_pendingSpawnsMutex);
            localSpawns.swap(m_pendingSpawns);
        }

		int id = 0;
        for (const auto& roomData : localSpawns)
        {
			//BasicRoom
            if (id != localSpawns.size() - 1) {
                Entity* room = CreateOBJ("BasicRoom", "BasicRoom", "Spawner");
                room->m_transform.SetPosition(roomData.pos);

                for (Entity* part : room->GetChildren())
                {
                    if (part->GetName().rfind("Sink", 0) == 0)
                    {
                        auto* light = part->AddComponent<ComponentLight>();
                        light->SetType(LightType::POINT);
                        light->SetColor(Color::Red);
                        light->SetRange(20.f);
                        light->SetIntensity(2.f);
                        light->SetStrength(2.f);
                        light->SetLightOffset(XMFLOAT3(0.f, 7.f, 0.f));

                        auto* zone = part->AddComponent<ComponentLightZone>();
                        zone->SetPlayer(m_player->GetEntity());
                        zone->SetAffectGlobalLighting(true);
                        zone->SetPlayerRange(40.f);
                        zone->SetObjectRange(55.f);

                        auto* emitter = part->AddComponent<ComponentParticleEmiter>();
                        emitter->SetAllParameters(
                            600.0f,    // emissionRate
                            0.8f,       // particleLifetime
                            60.0f,     // particleSized
                            1.2f,      // particleSpeed
                            95.0f,     // spreadAngle
                            Color::Orange,
                            XMFLOAT3(0.f, 1.f, 0.f)
                        );
                        emitter->SetEmissionOffset(XMFLOAT3(0.f, 0.4f, 0.f));

                        auto* pzone = part->AddComponent<ComponentParticleZone>();
                        pzone->SetPlayer(m_player->GetEntity());
                        pzone->SetAffectGlobal(true);
                        pzone->SetPlayerRange(40.f);
                        pzone->SetMinParticleSize(0.5f);
                    }
                }
                if (roomData.doorOpened[0]) {
                    for (Entity* part : room->GetChildren()) {
                        if (part->GetName() == "DoorNorth")
                        {
                            part->AddScript<ScriptDoorAnimation>();
                            break;
                        }
                    }
                }
                if (roomData.doorOpened[1]) {
                    for (Entity* part : room->GetChildren()) {
                        if (part->GetName() == "DoorEast")
                        {
                            part->AddScript<ScriptDoorAnimation>();
                            break;
                        }
                    }
                }
                if (roomData.doorOpened[2]) {
                    for (Entity* part : room->GetChildren()) {
                        if (part->GetName() == "DoorSouth")
                        {
                            part->AddScript<ScriptDoorAnimation>();
                            break;
                        }
                    }
                }
                if (roomData.doorOpened[3]) {
                    for (Entity* part : room->GetChildren()) {
                        if (part->GetName() == "DoorWest")
                        {
                            part->AddScript<ScriptDoorAnimation>();
                            break;
                        }
                    }
                }
                id++;
            }
			//BossRoom
            else {
                Entity* room = CreateOBJ("TempleRoomBoss", "TempleRoomBoss", "Spawner");
                room->m_transform.SetPosition(roomData.pos);
                 for (Entity* part : room->GetChildren())
                {
                     if (part->GetName().rfind("Sink", 0) == 0)
                     {
                         auto* light = part->AddComponent<ComponentLight>();
                         light->SetType(LightType::POINT);
                         light->SetColor(Color::Red);
                         light->SetRange(20.f);
                         light->SetIntensity(2.f);
                         light->SetStrength(2.f);
                         light->SetLightOffset(XMFLOAT3(0.f, 7.f, 0.f));

                         auto* zone = part->AddComponent<ComponentLightZone>();
                         zone->SetPlayer(m_player->GetEntity());
                         zone->SetAffectGlobalLighting(true);
                         zone->SetPlayerRange(40.f);
                         zone->SetObjectRange(55.f);

                         auto* emitter = part->AddComponent<ComponentParticleEmiter>();
                         emitter->SetAllParameters(
                             600.0f,    // emissionRate
                             0.8f,       // particleLifetime
                             60.0f,     // particleSized
                             1.2f,      // particleSpeed
                             95.0f,     // spreadAngle
                             Color::Orange,
                             XMFLOAT3(0.f, 1.f, 0.f)
                         );
                        emitter->SetEmissionOffset(XMFLOAT3(0.f, 0.4f, 0.f));
                        auto* pzone = part->AddComponent<ComponentParticleZone>();
                        pzone->SetPlayer(m_player->GetEntity());
                        pzone->SetAffectGlobal(true);
                        pzone->SetPlayerRange(40.f);
                        pzone->SetMinParticleSize(0.5f);
                    }
                 }
                 if (roomData.doorOpened[0]) {
                     for (Entity* part : room->GetChildren()) {
                         if (part->GetName() == "DoorNorth") 
                         {
                             part->AddScript<ScriptDoorAnimation>();
                             break;
                         }
                     }
                 }
                 if (roomData.doorOpened[1]) {
                     for (Entity* part : room->GetChildren()) {
                         if (part->GetName() == "DoorEast") 
                         {
                             part->AddScript<ScriptDoorAnimation>();
                             break;
                         }
                     }
				 }
                 if (roomData.doorOpened[2]) {
                     for (Entity* part : room->GetChildren()) {
                         if (part->GetName() == "DoorSouth")
                         {
                             part->AddScript<ScriptDoorAnimation>();
                             break;
                         }
                     }
                 }
                 if (roomData.doorOpened[3]) {
                     for (Entity* part : room->GetChildren()) {
                         if (part->GetName() == "DoorWest")
                         {
                             part->AddScript<ScriptDoorAnimation>();
                             part->AddComponent<ComponentBoxCollider>();
                             break;
                         }
                     }
                 }
            }
        }
    }
}

void Biome3::Draw(const GameTimer& gt)
{

}

void Biome3::NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort)
{
    if (!data || size == 0) return;

    // Diagnostic log ajouté : affiche taille + premiers octets + sender
    std::cerr << "[Biome3::NetworkReceivePacket] recv size=" << size
              << " from " << senderId << ":" << senderPort << "\n";
    {
        size_t dump = std::min<size_t>(size, 8);
        std::cerr << "[Biome3::NetworkReceivePacket] bytes:";
        for (size_t i = 0; i < dump; ++i) std::cerr << " " << std::hex << static_cast<int>(data[i]);
        std::cerr << std::dec << "\n";
    }

    Bousk::SerializerNetwork::DeserializerNetwork d(data, size);
    uint8_t rawType = 0;
    if (!d.read(rawType)) return;
    NetMsg type = static_cast<NetMsg>(rawType);

    if (type == NetMsg::Biome3)
    {
        uint8_t innerRaw = 0;
        if (!d.read(innerRaw)) return;
        type = static_cast<NetMsg>(innerRaw);
    }

    if (type == NetMsg::Enemy)
    {
        uint32_t netId;
        uint8_t etype;
        XMFLOAT3 pos;
        XMFLOAT4 quat;

        if (!d.read(netId)) return;
        if (!d.read(etype)) return;
        if (!d.read(pos)) return;
        if (!d.read(quat)) return;

        NetEntityCmd cmd;
        cmd.netId = netId;
        cmd.type = static_cast<EnemyType>(etype);
        cmd.pos = pos;
        cmd.quat = quat;
        cmd.spawn = true;

        {
            std::lock_guard<std::mutex> lk(m_netCmdsMutex);
            m_pendingCmds[netId] = cmd;
        }

        return;
    }

    if (type == NetMsg::Item)
    {
        uint8_t itemTypeRaw = 0;
        XMFLOAT3 pos;

        if (!d.read(itemTypeRaw)) return;
        if (!d.read(pos)) return;

        ItemType itemType = static_cast<ItemType>(itemTypeRaw);

        if (itemType == ItemType::Chest)
        {
            std::lock_guard<std::mutex> lk(m_itemMutex);
            m_pendingItems.emplace(itemType, pos);
        }

        if (itemType == ItemType::WeaponType)
        {
            std::lock_guard<std::mutex> lk(m_itemMutex);
            m_pendingItems.emplace(itemType, pos);
        }

        if (itemType == ItemType::Potion)
        {
            std::lock_guard<std::mutex> lk(m_itemMutex);
            m_pendingItems.emplace(itemType, pos);
        }

        return;
    }

    if (type == NetMsg::GenerationMap)
    {
        std::vector<RoomNetData> rooms;
        Bousk::uint32 roomCount = 0;
        if (!d.read(roomCount)) return;
        std::cerr << "[Biome3::NetworkReceivePacket] GenerationMap roomCount=" << roomCount << "\n";
        for (Bousk::uint32 i = 0; i < roomCount; ++i)
        {
            RoomNetData r;
            if (!d.read(r.pos)) return;
            for (int j = 0; j < 4; ++j)
            {
                bool opened;
                if (!d.read(opened)) return;
                r.doorOpened[j] = opened;
            }
            for (int j = 0; j < 4; ++j)
            {
                uint8_t msg;
                if (!d.read(msg)) return;
                r.doorEventMsg[j] = msg;
            }
            rooms.push_back(r);
        }

        SceneManager& sm = GameManager::GetInstance()->GetSceneManager();
        sm.EnqueueAction([this, rooms = std::move(rooms)]() 
            {
            std::lock_guard<std::mutex> lk(this->m_pendingSpawnsMutex);
            this->m_pendingSpawns = std::move(rooms);
        });
    }

    if (type == NetMsg::Projectile)
    {
        uint32_t netId;
        uint8_t etype;
        XMFLOAT3 pos;
        XMFLOAT4 quat;

        if (!d.read(netId)) return;
        if (!d.read(etype)) return;
        if (!d.read(pos)) return;
        if (!d.read(quat)) return;

        NetEntityCmd cmd;
        cmd.netId = netId;
        cmd.bulletType = static_cast<BulletType>(etype);
        cmd.pos = pos;
        cmd.quat = quat;
        cmd.spawn = true;

        {
            std::lock_guard<std::mutex> lk(m_netCmdsMutex);
            m_pendingCmds[netId] = cmd;
        }
    }
    if (type == NetMsg::DestroyEntity)
    {
        uint32_t netId;
        if (!d.read(netId)) return;

        SceneManager& sm = GameManager::GetInstance()->GetSceneManager();
        sm.EnqueueAction([this, netId]() {
            auto it = m_networkEntities.find(netId);
            if (it == m_networkEntities.end()) {
                std::cerr << "[Biome3] DestroyEntity: netId " << netId << " not found in m_networkEntities\n";
                return;
            }

            Entity* e = it->second;
            m_networkEntities.erase(it);

            if (!e) return;

            std::cerr << "[Biome3] DestroyEntity: scheduling destruction for netId " << netId << " entityID=" << e->GetID() << " name=" << e->GetName() << "\n";

            e->SetActive(false);

            if (e->HasChild())
            {
                for (Entity* child : e->GetChildren())
                {
                    if (!child) continue;
                    child->SetActive(false);
                    if (!child->IsDestroyed())
                    {
                        child->SetDestroyed(true);
                        this->MarkEntityToDestroy(child);
                    }
                }
            }

            if (!e->IsDestroyed())
            {
                e->SetDestroyed(true);
                this->MarkEntityToDestroy(e);
            }
        });
    }
}

void Biome3::NetworkSendPacket(UDPSocket* socket)
{

}