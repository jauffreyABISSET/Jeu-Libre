#include "pch.h"
#include "Biome1.h"
#include "AppClient.h"

void Biome1::Init()
{
    m_gm = GameManager::GetInstance();
    m_sm = &m_gm->GetSceneManager();
    m_em = &m_gm->GetEntityManager();
    m_lm = &m_gm->GetLightManager();

    LockMouseCursor(true);
    ShowMouseCursor(false);

    m_player = AppClient::GetAppClient()->GetLocalPlayer();
    if (!m_player || !m_player->GetEntity()) {
        std::cerr << "Biome1::Init - warning: local player or player entity is null\n";
        // on continue, mais Biome1 doit tolérer l'absence temporaire du player
    }
    Entity* test = CreateEntity();
	//test->AddComponent<ComponentBoxColliderDebug>();

    auto& loader = NetWork::LoadOBJ::Get();

    loader.Add("BossRoomBiome1", "../../res/OBJ/Foret/SceneForetBoss2.obj");
    loader.Add("BasicRoomBiome1", "../../res/OBJ/Foret/SceneForetBasic.obj");
    loader.Add("Capybara", "../../res/OBJ/Enemies/Capybara.obj");

    loader.PreloadAll();

    AppClient::GetAppClient()->SendStats();
}

void Biome1::Update(const GameTimer& gt)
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

                if (auto* mr = existing->GetComponent<ComponentMeshRenderer>())
                    mr->SetVisible(true);
                continue;
            }

            Entity* e = nullptr;
            if (cmd.type == EnemyType::CAPYBARA)
                e = EnemyFactory::SpawnCapybara(this, cmd.pos);

            if (e)
            {
                e->SetName("Enemy_" + std::to_string(cmd.netId));
                e->m_transform.SetPosition(cmd.pos);
                e->m_transform.SetQuat(cmd.quat);
                e->SetActive(true);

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
        bool hasFirstBasic = false;
        XMFLOAT3 firstBasicPos{0.f,0.f,0.f};

        for (const auto& roomData : localSpawns)
        {
            // Decide if this room must be a boss room.
            // Only mark the last room as boss when there is more than one room.
            bool isBossRoom = (localSpawns.size() > 1) && (id == static_cast<int>(localSpawns.size()) - 1);

            if (!isBossRoom) {
                // BasicRoom
                Entity* room = CreateOBJ("BasicRoomBiome1", "Wood", "Spawner");
                room->m_transform.SetPosition(roomData.pos);

                // remember first basic room position to teleport player there later
                if (!hasFirstBasic) {
                    firstBasicPos = roomData.pos;
                    hasFirstBasic = true;
                }

                for (Entity* part : room->GetChildren())
                {
                    part->AddComponent<ComponentBoxCollider>();

                    if (part->GetName().rfind("Socle", 0) == 0)
                    {
                        auto* light = part->AddComponent<ComponentLight>();
                        light->SetType(LightType::POINT);
                        light->SetColor(Color::GhostWhite);
                        light->SetRange(20.f);
                        light->SetIntensity(1.9f);

                        auto* zone = part->AddComponent<ComponentLightZone>();
                        zone->SetPlayer(m_player->GetEntity());
                        zone->SetAffectGlobalLighting(true);
                        zone->SetPlayerRange(25.f);

                        auto* emitter = part->AddComponent<ComponentParticleEmiter>();
                        emitter->SetAllParameters(
                            500.0f,    // emissionRate
                            0.25f,     // particleLifetime
                            70.0f,     // particleSize
                            1.0f,      // particleSpeed
                            45.0f,     // spreadAngle
                            Color::Orange,
                            XMFLOAT3(0.f, 1.f, 0.f)
                        );
                        emitter->SetEmissionOffset(XMFLOAT3(0.f, 0.05f, 0.f));

                        auto* pzone = part->AddComponent<ComponentParticleZone>();
                        pzone->SetPlayer(m_player->GetEntity());
                        pzone->SetAffectGlobal(true);
                        pzone->SetPlayerRange(25.f);
                        pzone->SetMinParticleSize(0.5f);
                    }
                    if (part->GetName().rfind("Moon", 0) == 0)
                    {
                        auto* spotLightCompMoon = part->AddComponent<ComponentLight>();
                        spotLightCompMoon->SetType(LightType::SPOT);
                        spotLightCompMoon->SetColor(Color::White);
                        spotLightCompMoon->SetIntensity(1.f);
                        spotLightCompMoon->SetRange(600.f);
                        spotLightCompMoon->SetStrength(1.f);
                        spotLightCompMoon->UseEntityForward(false);
                        spotLightCompMoon->SetDirection(-0.5f, -1.f, 0.f);
                        spotLightCompMoon->SetAngle(80.f);
                        spotLightCompMoon->SetPenumbra(81.f);

                        Material* matMoon = new Material();
                        matMoon->SetColor(Color::DarkBlue);

                        Entity* lightMoon = m_em->CreateEntity();
                        lightMoon->SetParent(part);
                        lightMoon->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateSphere());
                        lightMoon->GetComponent<ComponentMeshRenderer>()->SetMaterial(matMoon);
                        lightMoon->m_transform.SetOffset(XMFLOAT3(20.f, -20.f, 0.f));
                        lightMoon->m_transform.SetScale(XMFLOAT3(0.1f, 0.1f, 0.1f));

                        auto* lightCompMoon = lightMoon->AddComponent<ComponentLight>();
                        lightCompMoon->SetType(LightType::POINT);
                        lightCompMoon->SetColor(Color::GhostWhite);
                        lightCompMoon->SetIntensity(0.07f);
                        lightCompMoon->SetRange(100.f);
                        lightCompMoon->SetStrength(0.07f);
                    }
                }
            }
            else {
                // BossRoom
                Entity* room = CreateOBJ("BossRoomBiome1", "Wood", "Spawner");
                room->m_transform.SetPosition(roomData.pos);
                for (Entity* part : room->GetChildren())
                {
                    if (part->GetName().rfind("Socle", 0) == 0)
                    {
                        auto* light = part->AddComponent<ComponentLight>();
                        light->SetType(LightType::POINT);
                        light->SetColor(Color::GhostWhite);
                        light->SetRange(20.f);
                        light->SetIntensity(1.2f);

                        auto* zone = part->AddComponent<ComponentLightZone>();
                        zone->SetPlayer(m_player->GetEntity());
                        zone->SetAffectGlobalLighting(true);
                        zone->SetPlayerRange(25.f);

                        auto* emitter = part->AddComponent<ComponentParticleEmiter>();
                        emitter->SetAllParameters(
                            500.0f,    // emissionRate
                            0.25f,     // particleLifetime
                            70.0f,     // particleSize
                            1.0f,      // particleSpeed
                            45.0f,     // spreadAngle
                            Color::Orange,
                            XMFLOAT3(0.f, 1.f, 0.f)
                        );
                        emitter->SetEmissionOffset(XMFLOAT3(0.f, 0.05f, 0.f));

                        auto* pzone = part->AddComponent<ComponentParticleZone>();
                        pzone->SetPlayer(m_player->GetEntity());
                        pzone->SetAffectGlobal(true);
                        pzone->SetPlayerRange(25.f);
                        pzone->SetMinParticleSize(0.5f);
                    }
                }
            }

            id++;
        }

        if (hasFirstBasic && m_player && m_player->GetEntity())
        {
            Entity* playerEnt = m_player->GetEntity();
            XMFLOAT3 tp = firstBasicPos;
            tp.y += 1.0f;
            playerEnt->m_transform.SetPosition(tp);
        }
        // trouver portail
        if (!m_portail)
        {
            for (Entity* e : m_em->GetEntities())
            {
                if (e->GetName().find("Portail") != std::string::npos)
                {
                    m_portail = e;
                    std::cerr << "[Biome1] Portail trouvé\n";
                    break;
                }
            }
        }

        // trouver spawn boss
        if (!m_spawnBoss)
        {
            for (Entity* e : m_em->GetEntities())
            {
                if (e->GetName().find("SpawnBoss") != std::string::npos)
                {
                    m_spawnBoss = e;
                    std::cerr << "[Biome1] SpawnBoss trouvé\n";
                    break;
                }
            }
        }

        if (m_roomCleared && m_portail && m_player && m_player->GetEntity())
        {
            XMFLOAT3 pPos = m_player->GetEntity()->m_transform.GetPosition();
            XMFLOAT3 portalPos = m_portail->m_transform.GetPosition();

            float dx = pPos.x - portalPos.x;
            float dz = pPos.z - portalPos.z;

            float dist = sqrtf(dx * dx + dz * dz);

            if (dist < 3.0f)
            {
                std::cerr << "[Biome1] Teleport vers SpawnBoss\n";

                if (m_spawnBoss)
                {
                    XMFLOAT3 bossPos = m_spawnBoss->m_transform.GetPosition();
                    bossPos.y += 1.0f;

                    m_player->GetEntity()->m_transform.SetPosition(bossPos);

                    std::cerr << "[Biome1] Player teleported to SpawnBoss\n";
                }

                m_roomCleared = false;
            }
        }
        // --- Nouveau : téléportation immédiate si plus aucun ennemi réseau vivant ---
        if (!m_roomCleared)
        {
            bool anyEnemy = false;
            for (const auto& kv : m_networkEntities)
            {
                Entity* e = kv.second;
                if (!e) continue;
                const std::string& name = e->GetName();
                // identification simple d'un enemy côté client
                if (name.find("Enemy") != std::string::npos || name.find("Capybara") != std::string::npos)
                {
                    anyEnemy = true;
                    break;
                }
                // fallback : script Stats marquant un ennemi
                if (e->GetScript<ScriptStats>() && e->GetScript<ScriptStats>()->GetEnemyClass() != EnemyType::NONE)
                {
                    anyEnemy = true;
                    break;
                }
            }

            if (!anyEnemy)
            {
                std::cerr << "[Biome1] Aucun ennemi restant -> demande TeleportRequest au serveur\n";
                AppClient* app = AppClient::GetAppClient();
                if (app)
                {
                    app->SendNetMsg(NetMsg::RoomEvent, std::string("TeleportRequest"), static_cast<uint32_t>(app->GetID()));
                }
                // marquer pour éviter d'envoyer plusieurs requêtes
                m_roomCleared = true;
            }
        }
    }
}

void Biome1::Draw(const GameTimer& gt)
{

}

void Biome1::NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort)
{
    if (!data || size == 0) return;

    // Diagnostic log ajouté : affiche taille + premiers octets + sender
    std::cerr << "[Biome1::NetworkReceivePacket] recv size=" << size
        << " from " << senderId << ":" << senderPort << "\n";
    {
        size_t dump = std::min<size_t>(size, 8);
        std::cerr << "[Biome1::NetworkReceivePacket] bytes:";
        for (size_t i = 0; i < dump; ++i) std::cerr << " " << std::hex << static_cast<int>(data[i]);
        std::cerr << std::dec << "\n";
    }

    Bousk::SerializerNetwork::DeserializerNetwork d(data, size);
    uint8_t rawType = 0;
    if (!d.read(rawType)) return;
    NetMsg type = static_cast<NetMsg>(rawType);

    if (type == NetMsg::Biome1)
    {
        uint8_t innerRaw = 0;
        if (!d.read(innerRaw)) return;
        type = static_cast<NetMsg>(innerRaw);
    }

    // --- RoomEvent handling (added) ---
    if (type == NetMsg::RoomEvent)
    {
        uint8_t eventRaw = 0;
        XMFLOAT3 center{0.f,0.f,0.f};
        if (!d.read(eventRaw)) return;
        if (!d.read(center)) return;

        RoomEventType ev = static_cast<RoomEventType>(eventRaw);
        if (ev == RoomEventType::Cleared)
        {
            std::cerr << "[Biome1] Received RoomEvent::Cleared center=("
                << center.x << "," << center.y << "," << center.z << ")\n";

            // Create light on local player and set flag
            m_roomCleared = true;

            SceneManager& sm = GameManager::GetInstance()->GetSceneManager();
            sm.EnqueueAction([this, center]() {
                if (m_player && m_player->GetEntity())
                {
                    Entity* playerEnt = m_player->GetEntity();

                    // Add a point light to the player (if not already)
                    if (!playerEnt->HasComponent<ComponentLight>())
                    {
                        auto* light = playerEnt->AddComponent<ComponentLight>();
                        light->SetType(LightType::POINT);
                        light->SetColor(Color::Yellow);
                        light->SetRange(40.f);
                        light->SetIntensity(2.5f);
                        light->SetStrength(1.5f);

                        // LightZone so it affects global lighting and follows player
                        auto* zone = playerEnt->AddComponent<ComponentLightZone>();
                        zone->SetPlayer(playerEnt);
                        zone->SetAffectGlobalLighting(true);
                        zone->SetPlayerRange(60.f);

                        this->m_roomClearedLight = playerEnt;
                    }
                }

                // Activate portal in this scene to request teleport when player enters it.
                // We search for entity named "Portal" and set its enter callback.
                Scene* scene = GameManager::GetInstance()->GetSceneManager().GetCurrentScene();
                if (!scene) return;

                for (Entity* ent : scene->GetEntitiesOfThisScene())
                {
                    if (!ent) continue;
                    if (ent->GetName() == "Portal")
                    {
                        ComponentEvent* ce = nullptr;
                        if (!ent->HasComponent<ComponentEvent>())
                        {
                            ce = ent->AddComponent<ComponentEvent>();
                        }
                        else
                        {
                            ce = ent->GetComponent<ComponentEvent>();
                        }

                        if (ce)
                        {
                            // capture this pointer
                            ce->SetTrigger(m_player->GetEntity());
                            ce->SetDistanceToTrigger(6.f);

                            // when entered, send teleport request to server
                            ce->SetEventEnter([this]() {
                                if (!this->m_roomCleared) {
                                    std::cerr << "[Biome1] Portal entered but room not cleared yet\n";
                                    return;
                                }
                                AppClient* app = AppClient::GetAppClient();
                                if (!app) return;
                                std::cerr << "[Biome1] Portal entered -> sending TeleportRequest\n";
                                app->SendNetMsg(NetMsg::RoomEvent, std::string("TeleportRequest"), static_cast<uint32_t>(app->GetID()));
                            }, 1);
                        }
                    }
                }
            });

        }

        return;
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
        std::cerr << "[Biome1::NetworkReceivePacket] GenerationMap roomCount=" << roomCount << "\n";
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

    if (type == NetMsg::DestroyEntity)
    {
        uint32_t netId;
        if (!d.read(netId)) return;

        SceneManager& sm = GameManager::GetInstance()->GetSceneManager();
        sm.EnqueueAction([this, netId]() {
            auto it = m_networkEntities.find(netId);
            if (it == m_networkEntities.end()) {
                std::cerr << "[Biome1] DestroyEntity: netId " << netId << " not found in m_network_entities\n";
                return;
            }

            Entity* e = it->second;
            m_networkEntities.erase(it);

            if (!e) return;

            std::cerr << "[Biome1] DestroyEntity: scheduling destruction for netId " << netId << " entityID=" << e->GetID() << " name=" << e->GetName() << "\n";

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
    if (type == NetMsg::RoomEvent)
    {
        std::string payload;
        if (!d.read(payload)) return;

        if (payload == "RoomCleared")
        {
            std::cerr << "[Biome1] Room cleared\n";
            m_roomCleared = true;
        }
    }
}

void Biome1::NetworkSendPacket(UDPSocket* socket)
{

}
