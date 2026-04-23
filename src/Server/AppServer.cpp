#include "pch.h"
#include "AppServer.h"
#include <chrono>
#include <thread>
#include <ScriptTeleport.h>
#include <iomanip>
#include <sstream>

#include <crtdbg.h>
#include <ScriptShoot.h>

AppServer::AppServer() : m_id(1), m_nextNetEntityId(10000)
{
    s_instance = this;
    InitializeCriticalSection(&m_netEntitiesCS);
    InitializeCriticalSection(&m_playersCS);
}

AppServer::~AppServer()
{
    DeleteCriticalSection(&m_netEntitiesCS);
    DeleteCriticalSection(&m_playersCS);
    if (s_instance == this) s_instance = nullptr;
}

static void DumpPacket(const Bousk::uint8* data, size_t size, const std::string& label = "")
{
    if (!data || size == 0) return;

    std::ostringstream oss;
    oss << "[PacketDump] " << label << " size=" << size << " bytes\n";

    // Print first byte as NetMsg if present
    if (size >= 1)
    {
        uint8_t rawType = data[0];
        oss << "  type(byte0)=" << static_cast<int>(rawType) << "\n";
    }

    oss << "  hex:";
    for (size_t i = 0; i < size; ++i)
    {
        if (i % 16 == 0) oss << "\n    ";
        oss << std::hex << std::setw(2) << std::setfill('0') << (static_cast<int>(data[i]) & 0xff) << " ";
    }
    oss << std::dec << "\n";

    std::cerr << oss.str();
}

uint32_t AppServer::RegisterNetEntity(Entity* e)
{
    if (!e) return 0;
    EnterCriticalSection(&m_netEntitiesCS);

    if (m_nextNetEntityId < 10000) m_nextNetEntityId = 10000;

    uint32_t id = m_nextNetEntityId++;

    while (m_players.find(id) != m_players.end() || m_netEntities.find(id) != m_netEntities.end())
    {
        std::cerr << "[AppServer] RegisterNetEntity: collision detected for id=" << id << ", incrementing\n";
        id = m_nextNetEntityId++;
    }

    m_netEntities.emplace(id, e);

    LeaveCriticalSection(&m_netEntitiesCS);

    std::cerr << "[AppServer] RegisterNetEntity id=" << id << " entityID=" << e->GetID() << " name=\"" << e->GetName() << "\"\n";
    return id;
}

uint32_t AppServer::GetNetEntityId(Entity* e) const
{
    if (!e) return 0;
    EnterCriticalSection(const_cast<CRITICAL_SECTION*>(&m_netEntitiesCS));

    for (const auto& netEntity : m_netEntities)
    {
        if (netEntity.second == e) {
            uint32_t found = netEntity.first;
            LeaveCriticalSection(const_cast<CRITICAL_SECTION*>(&m_netEntitiesCS));
            return found;
        }
    }

    LeaveCriticalSection(const_cast<CRITICAL_SECTION*>(&m_netEntitiesCS));
    return 0;
}

void AppServer::UnregisterNetEntity(uint32_t netId)
{
    EnterCriticalSection(&m_netEntitiesCS);

    auto it = m_netEntities.find(netId);
    if (it != m_netEntities.end())
    {
        m_netEntities.erase(it);
        std::cerr << "[AppServer] UnregisterNetEntity id=" << netId << "\n";
    }

    LeaveCriticalSection(&m_netEntitiesCS);
}

AppServer * AppServer::s_instance = nullptr;

void AppServer::Init()
{
    CreateDebugConsole("Server");

    PreloadOBJ();

    m_gm = GameManager::GetInstance();
    m_sm = &m_gm->GetSceneManager();

    m_sm->AddScene<Lobby>();
    m_sm->AddScene<Biome1>();
    m_sm->AddScene<Biome3>();

    LPVOID lpParameter = NULL;

    if (!Sockets::Start())
        std::cerr << "Erreur initialisation : " << Sockets::GetError() << std::endl;

    UDPSocket* socket = new UDPSocket();
    socket->SetNonBlocking(true);
    m_socket = socket;

    if (!m_socket->Bind("0.0.0.0", 1888))
        std::cerr << "Erreur connection : " << Sockets::GetError() << std::endl;

    m_listenPort = 1888;

    StartReceiveThread();
}

void AppServer::Update(const GameTimer& gt)
{
    if (GetKey(Keyboard::ESCAPE))
        PostQuitMessage(0);
}

void AppServer::FixedUpdate(float dt)
{

}

void AppServer::PreloadOBJ()
{
    auto& loader = NetWork::LoadOBJ::Get();

    loader.Add("Mountain", "../../res/OBJ/Environment/Mountain.obj");
    loader.Add("House1", "../../res/OBJ/Environment/House1.obj");
    loader.Add("House2", "../../res/OBJ/Environment/House2.obj");
    loader.Add("House3", "../../res/OBJ/Environment/House3.obj");
    loader.Add("House4", "../../res/OBJ/Environment/House4.obj");
    loader.Add("House5", "../../res/OBJ/Environment/House5.obj");
    loader.Add("House6", "../../res/OBJ/Environment/House6.obj");
    loader.Add("House7", "../../res/OBJ/Environment/House7.obj");
    loader.Add("House8", "../../res/OBJ/Environment/House8.obj");
    loader.Add("Well", "../../res/OBJ/Environment/Well.obj");
    loader.Add("Trees", "../../res/OBJ/Environment/Trees.obj");
    loader.Add("Border", "../../res/OBJ/Environment/BorderMap.obj");
    loader.Add("Portal", "../../res/OBJ/Environment/Portal.obj");
    loader.Add("Statue", "../../res/OBJ/Environment/StatuSelectClass.obj");
    loader.Add("SkillTree", "../../res/OBJ/Environment/skillTree.obj");

    loader.Add("BasicRoom", "../../res/OBJ/Temple/TempleBasicRoom.obj");
    loader.Add("BasicRoomBiome1", "../../res/OBJ/Foret/SceneForetBasic.obj");
    loader.Add("Capybara", "../../res/OBJ/Enemies/Capybara.obj");
    loader.Add("Chest", "../../res/OBJ/Items/Chest.obj");
    loader.Add("WarriorCharacter", "../../res/OBJ/Warrior/Warrior.obj");

    loader.PreloadAll();
}

static DWORD WINAPI ReceiveThreadStatic(LPVOID lpParameter)
{
    AppServer* pThis = static_cast<AppServer*>(lpParameter);
    if (pThis)
    {
        return pThis->ReceiveThread(lpParameter);
    }
    return 0;
}

void AppServer::StartReceiveThread()
{
    HANDLE hThread = CreateThread(nullptr, 0, &ReceiveThreadStatic, this, 0, nullptr);

    if (!hThread) {
        std::cerr << "Failed to create thread. Error: " << GetLastError() << "\n";
    }
    else {
        CloseHandle(hThread);
    }
}

void AppServer::ReceivePackets()
{
    Bousk::uint8 buffer[1024];
    std::string ip;
    u_short port = 0;

    int received = m_socket->ReceiveFrom(buffer, sizeof(buffer), ip, port);

    if (port == m_listenPort) {
        std::cerr << "[AppServer] Ignoring packet from self (port match)\n";
        return;
    }

    if (received <= 0) {
        int err = Sockets::GetError();
        if (err == WSAEWOULDBLOCK) {
            return;
        }
        std::cerr << "ReceivePackets: ReceiveFrom failed, err=" << err
            << " (ip=\"" << ip << "\" port=" << port << ")\n";
        return;
    }

    Bousk::SerializerNetwork::DeserializerNetwork d(buffer, static_cast<size_t>(received));

    Bousk::uint8 rawType;
    if (!d.read(rawType)) {
        std::cerr << "ReceivePackets: failed to read rawType (received=" << received << ")\n";
        return;
    }

    NetMsg type = static_cast<NetMsg>(rawType);

    if (type == NetMsg::Input)
    {
        if (m_sm) {
            m_sm->DispatchNetworkPacket(buffer, static_cast<size_t>(received), 0, static_cast<int>(port));
        }
        return;
    }

    if (type == NetMsg::StatsUpdate)
    {
        Bousk::uint32 clientId = 0;
        if (!d.read(clientId)) {
            std::cerr << "ReceivePackets: StatsUpdate - failed to read clientId (received=" << received << ")\n";
            return;
        }

        EnterCriticalSection(&m_playersCS);
        auto it = m_players.find(static_cast<uint32_t>(clientId));
        if (it == m_players.end()) {
            std::cerr << "ReceivePackets: StatsUpdate - unknown clientId=" << clientId << "\n";
            LeaveCriticalSection(&m_playersCS);
            return;
        }

        ServerPlayer& sp = it->second;
		Stats& playerStats = sp.pawn->GetEntity()->GetScript<ScriptStats>()->GetStats();
        std::unique_ptr<Player>& pawnPtr = sp.pawn;
        LeaveCriticalSection(&m_playersCS);

        if (!pawnPtr || !pawnPtr->GetEntity()) {
            std::cerr << "ReceivePackets: StatsUpdate - pawn or entity missing for clientId=" << clientId << "\n";
            return;
        }

        ScriptStats* scriptStats = pawnPtr->GetEntity()->GetScript<ScriptStats>();
        if (!scriptStats) {
            std::cerr << "ReceivePackets: StatsUpdate - ScriptStats missing for clientId=" << clientId << "\n";
            return;
        }
		Bousk::uint8 playerClass = 0;
        float attack = 0.f;
        float attackSpeed = 0.f;
        float cooldown = 0.f;
        float criticalChance = 0.f;
        float criticalDamage = 0.f;
        float health = 0.f;
        float moveSpeed = 0.f;
        float regen = 0.f;

		if (!d.read(playerClass) ||
            !d.read(attack) ||
            !d.read(attackSpeed) ||
            !d.read(cooldown) ||
            !d.read(criticalChance) ||
            !d.read(criticalDamage) ||
            !d.read(health) ||
            !d.read(moveSpeed) ||
            !d.read(regen))
        {
            std::cerr << "ReceivePackets: failed to read stats from StatsUpdate (received=" << received << ")\n";
            return;
        }
		scriptStats->SetClass(static_cast<PlayerClass>(playerClass));
        playerStats.SetAttackBoost(attack);
        playerStats.SetAttackSpeedBoost(attackSpeed);
        playerStats.SetCooldownBoost(cooldown);
        playerStats.SetCriticalChanceBoost(criticalChance);
        playerStats.SetCriticalDamageBoost(criticalDamage);
        playerStats.SetHealthBoost(health);
        playerStats.SetMovementSpeedBoost(moveSpeed);
        playerStats.SetRegenBoost(regen);
        BroadcastRoomCleared(NetMsg::Biome1, XMFLOAT3(0, 0, 0));
        return;
    }

    if (type == NetMsg::SwitchScene)
    {
        Bousk::uint8 sceneType;
        if (!d.read(sceneType)) {
            std::cerr << "ReceivePackets: failed to read sceneType (received=" << received << ")\n";
            return;
        }

        if (m_sm) {
            m_sm->DispatchNetworkPacket(buffer, static_cast<size_t>(received), 0, static_cast<int>(port));
        }

        std::vector<AddrLocal> playersSnapshot;
        EnterCriticalSection(&m_playersCS);

        playersSnapshot.reserve(m_players.size());
        for (const auto& client : m_players) {
            playersSnapshot.push_back({ client.second.ip, client.second.port, client.second.logged });
        }

        LeaveCriticalSection(&m_playersCS);

        for (const auto& p : playersSnapshot)
        {
            if (!p.logged) continue;
            int sent = m_socket->SendTo(buffer, static_cast<int>(received), p.ip.c_str(), p.port);

            if (sent <= 0) {
                int err = Sockets::GetError();
                std::cerr << "ReceivePackets: Broadcast SwitchScene SendTo failed to " << p.ip << ":" << p.port << " err=" << err << "\n";
            }
        }

        NetMsg newScene = static_cast<NetMsg>(sceneType);
        if (newScene == NetMsg::Biome3)
        {
            if (m_sm)
            {
                Biome3* biomeScene = m_sm->GetScene<Biome3>();
                if (biomeScene)
                {
                    biomeScene->StartGeneration();
                }
            }
        }
        if (newScene == NetMsg::Biome1)
        {
            if (m_sm)
            {
                Biome1* biomeScene1 = m_sm->GetScene<Biome1>();
                if (biomeScene1)
                {
                    biomeScene1->StartGeneration();
                }
            }
        }

        EnterCriticalSection(&m_playersCS);

        for (auto& client : m_players)
        {
            ServerPlayer& sp = client.second;
            sp.pawn->GetEntity()->GetComponent<ComponentRigidBody>()->SetGroundPos(-2.f);
        }

        LeaveCriticalSection(&m_playersCS);

        return;
    }

    if (type == NetMsg::Login || type == NetMsg::Register)
    {
        DoLogin(d, ip, port, received);
    }
    else if (type == NetMsg::Logout)
    {
        Bousk::uint32 id;
        d.read(id);

        EnterCriticalSection(&m_playersCS);

        auto it = m_players.find(id);
        if (it != m_players.end())
        {
            if (it->second.logged)
                it->second.lastInput = { PlayerState::Hiden };
            it->second.logged = false;
        }

        LeaveCriticalSection(&m_playersCS);
    }

    if (type == NetMsg::RoomEvent)
    {
        std::string payload;
        if (!d.read(payload)) {
            std::cerr << "[AppServer] RoomEvent: failed to read payload\n";
            return;
        }

        if (payload == "ForceClearRoom")
        {
            std::cerr << "[AppServer] RoomEvent ForceClearRoom received, destroying enemies\n";

            // 1) essayer de trouver la position du Boss dans la scène Biome1
            XMFLOAT3 teleportPos{0.f, 1.f, 0.f};
            bool bossFound = false;
            if (m_sm)
            {
                Biome1* biome = m_sm->GetScene<Biome1>();
                if (biome)
                {
                    for (Entity* e : biome->GetEntitiesOfThisScene())
                    {
                        if (!e) continue;
                        std::string ename = e->GetName();
                        // heuristique : nom contenant "Boss" ou "TempleRoomBoss"
                        if (ename.find("spawnboss") != std::string::npos || ename.find("BossRoomBiome1") != std::string::npos)
                        {
                            teleportPos = e->m_transform.GetPosition();
                            teleportPos.y += 1.0f;
                            bossFound = true;
                            std::cerr << "[AppServer] Found boss entity \"" << ename << "\" -> teleportPos="
                                      << teleportPos.x << "," << teleportPos.y << "," << teleportPos.z << "\n";
                            break;
                        }
                    }
                }
            }

            // 2) collecter ennemis à détruire et calculer centre si pas de boss trouvé
            std::vector<std::pair<uint32_t, XMFLOAT3>> toDestroy;
            EnterCriticalSection(&m_netEntitiesCS);
            for (const auto& kv : m_netEntities)
            {
                uint32_t netId = kv.first;
                Entity* e = kv.second;
                if (!e) continue;
                std::string name = e->GetName();
                bool isEnemy = (name.rfind("Enemy_", 0) == 0) || (name.find("Capybara") != std::string::npos);
                if (!isEnemy)
                {
                    // fallback via ScriptStats if présent
                    if (e->GetScript<ScriptStats>() && e->GetScript<ScriptStats>()->GetEnemyClass() != EnemyType::NONE)
                        isEnemy = true;
                }
                if (isEnemy)
                {
                    toDestroy.emplace_back(netId, e->m_transform.GetPosition());
                }
            }
            LeaveCriticalSection(&m_netEntitiesCS);

            if (toDestroy.empty())
            {
                std::cerr << "[AppServer] ForceClearRoom: no enemy found\n";
                return;
            }

            // calculer le centre
            XMFLOAT3 center{0.f, 0.f, 0.f};
            for (auto &p : toDestroy) { center.x += p.second.x; center.y += p.second.y; center.z += p.second.z; }
            center.x /= static_cast<float>(toDestroy.size());
            center.y /= static_cast<float>(toDestroy.size());
            center.z /= static_cast<float>(toDestroy.size());

            // détruire et broadcaster
            for (const auto &p : toDestroy)
            {
                uint32_t nid = p.first;
                // broadcast DestroyEntity message aux clients
                eBroadcastDestroyNetEntity(nid);

                // côté serveur : supprimer de map et marquer entité à détruire
                EnterCriticalSection(&m_netEntitiesCS);
                auto it = m_netEntities.find(nid);
                Entity* ent = nullptr;
                if (it != m_netEntities.end()) { ent = it->second; m_netEntities.erase(it); }
                LeaveCriticalSection(&m_netEntitiesCS);

                if (ent)
                {
                    Scene* scene = ent->GetScene();
                    if (scene)
                    {
                        ent->SetActive(false);
                        if (!ent->IsDestroyed()) { ent->SetDestroyed(true); scene->MarkEntityToDestroy(ent); }
                    }
                }
                std::cerr << "[AppServer] Destroyed net entity id=" << nid << "\n";
            }

            // TELEPORTER LES JOUEURS COTE SERVEUR (authoritative) vers le centre calculé
            std::cerr << "[AppServer] Teleporting players to center(" << center.x << "," << center.y << "," << center.z << ")\n";
            EnterCriticalSection(&m_playersCS);
            for (auto& kv : m_players)
            {
                ServerPlayer& sp = kv.second;
                if (!sp.logged || !sp.pawn || !sp.pawn->GetEntity()) continue;
                // positionner la pawn côté serveur (snapshots propageront la nouvelle position)
                sp.pawn->GetEntity()->m_transform.SetPosition(center.x, center.y + 1.0f, center.z);
                // remettre vitesse à zéro si rigidbody présent
                if (sp.pawn->GetEntity()->GetComponent<ComponentRigidBody>())
                {
                    sp.pawn->GetEntity()->GetComponent<ComponentRigidBody>()->SetVelocity(XMFLOAT3{0.f,0.f,0.f});
                }
            }
            LeaveCriticalSection(&m_playersCS);

            // 5) broadcast RoomCleared (avec centre) aux clients pour effets visuels
            BroadcastRoomCleared(NetMsg::Biome1, teleportPos);
        }
        else if (payload == "TeleportRequest")
        {
            std::cerr << "[AppServer] Received TeleportRequest from " << ip << ":" << port << "\n";
            // trouver le player correspondant à l'ip/port
            uint32_t foundId = 0;
            EnterCriticalSection(&m_playersCS);
            for (const auto& kv : m_players)
            {
                if (kv.second.ip == ip && kv.second.port == port)
                {
                    foundId = kv.first;
                    break;
                }
            }

            if (foundId != 0)
            {
                ServerPlayer& sp = m_players[foundId];
                if (sp.pawn && sp.pawn->GetEntity())
                {
                    Biome1* biome = m_sm ? m_sm->GetScene<Biome1>() : nullptr;
                    if (biome)
                    {
                        // chercher l'entité SpawnBoss dans la scène
                        for (Entity* e : biome->GetEntitiesOfThisScene())
                        {
                            if (!e) continue;
                            if (e->GetName().find("SpawnBoss") != std::string::npos)
                            {
                                XMFLOAT3 bossPos = e->m_transform.GetPosition();
                                bossPos.y += 1.0f;
                                sp.pawn->GetEntity()->m_transform.SetPosition(bossPos);
                                // reset velocity / ground if nécessaire
                                if (sp.pawn->GetEntity()->GetComponent<ComponentRigidBody>())
                                {
                                    sp.pawn->GetEntity()->GetComponent<ComponentRigidBody>()->SetVelocity(XMFLOAT3{0.f,0.f,0.f});
                                }
                                std::cerr << "[AppServer] Teleported player id=" << foundId << " to SpawnBoss\n";
                                break;
                            }
                        }
                    }
                }
            }
            LeaveCriticalSection(&m_playersCS);
            return;
        }
    }
}

DWORD WINAPI AppServer::ReceiveThread(LPVOID lpParameter)
{
    AppServer* pThis = static_cast<AppServer*>(lpParameter);
    if (!pThis) return 0;

    using clock = std::chrono::steady_clock;
    auto lastWorldTime = clock::now();
    auto lastSnapshotTime = clock::now();

    const std::chrono::duration<double> worldInterval(1.0 / SERVER_TICK_RATE);
    const std::chrono::duration<double> snapshotInterval(1.0 / static_cast<double>(SERVER_TICK_RATE));

    while (true)
    {
        pThis->ReceivePackets();

        auto now = clock::now();
        if (now - lastWorldTime >= worldInterval)
        {
            double dt = std::chrono::duration_cast<std::chrono::duration<double>>(now - lastWorldTime).count();
            if (dt > 0.1) dt = 0.1;

            pThis->UpdateWorld(static_cast<float>(dt));

            if (pThis->m_sm && pThis->m_socket) {
                pThis->m_sm->NetworkTick(static_cast<float>(dt), pThis->m_socket);
            }
            lastWorldTime = now;
        }

        now = clock::now();
        if (now - lastSnapshotTime >= snapshotInterval)
        {
            pThis->SendSnapshot();
            lastSnapshotTime = now;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

    return 0;
}

void AppServer::DoLogin(Bousk::SerializerNetwork::DeserializerNetwork deserializer, std::string ip, u_short port, int bytes_received)
{
    std::string msg;
    std::string username;
    std::string password;
    Bousk::uint32 id_client = 0;

    if (!deserializer.read(msg))
    {
        std::cerr << "DoLogin: no msg read\n";
        return;
    }

    std::cerr << "DoLogin: received msg (len=" << msg.size() << "): \"" << msg << "\"\n";

    std::istringstream iss(msg);
    std::string line;

    NetMsg requestType = NetMsg::Unknown;

    // Command
    if (std::getline(iss, line))
    {
        if (!line.empty() && line.back() == '\r') line.pop_back();

        if (line == "RequestRegister")
            requestType = NetMsg::Register;
        else if (line == "RequestLogin")
            requestType = NetMsg::Login;
        else
            requestType = NetMsg::Unknown;
    }

    // Username
    if (std::getline(iss, line))
    {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        username = line;
    }

    // Password
    if (std::getline(iss, line))
    {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        password = line;
    }

    if (requestType == NetMsg::Register)
    {
        // Registration request
        if (m_accountManager.VerifyUserExists(username) == false)
        {
            m_accountManager.GetUserDatabase().emplace(username, User{ username, password });

            std::string answer = "ok register";
            Bousk::uint32 id = static_cast<Bousk::uint32>(m_id);

            Bousk::SerializerNetwork::SerializerNetwork serializer;

            serializer.write(static_cast<Bousk::uint8>(NetMsg::Register));
            serializer.write(answer);
            serializer.write(id);

            m_socket->SendTo(serializer.buffer(), serializer.bufferSize(), ip.c_str(), port);

            std::cerr << "Register ok for id " << id << "\n";

            JsonExporter::SaveUserData(username, password, "../../saves/ServerUserData.json");
        }
        else {
            // username already exists
            deserializer.read(id_client);

            std::string answer = "username already exist";
            Bousk::SerializerNetwork::SerializerNetwork serializer;

            serializer.write(answer);

            m_socket->SendTo(serializer.buffer(), serializer.bufferSize(), ip.c_str(), port);
        }
    }
    else if (requestType == NetMsg::Login)
    {
        // Login request
        if (m_accountManager.VerifyUserExists(username) == false) {
            deserializer.read(id_client);

            std::string answer = "user not found";

            Bousk::SerializerNetwork::SerializerNetwork serializer;

            serializer.write(answer);

            m_socket->SendTo(serializer.buffer(), serializer.bufferSize(), ip.c_str(), port);
        }
        else if (m_accountManager.ValidateCredentials(username, password) == false)
        {
            deserializer.read(id_client);

            std::string answer = "password not found";

            Bousk::SerializerNetwork::SerializerNetwork serializer;

            serializer.write(answer);

            m_socket->SendTo(serializer.buffer(), serializer.bufferSize(), ip.c_str(), port);
        }
        else {
            deserializer.read(id_client);
            Bousk::uint32 id = static_cast<Bousk::uint32>(m_id++);

            ServerPlayer player{};
            player.id = id;
            player.ip = ip;
            player.port = port;
            player.lastInput = { PlayerState::Idle };
            player.logged = true;

            auto pawn = std::make_unique<Player>(PlayerClass::NONE);
            pawn->GetEntity()->AddComponent<ComponentRigidBody>()->SetKinematic(false);
            pawn->GetEntity()->AddComponent<ComponentGravity>();
            pawn->GetEntity()->GetComponent<ComponentRigidBody>()->SetGroundPos(70.f);

            pawn->GetEntity()->AddScript<ScriptShoot>();
            pawn->GetEntity()->AddScript<ScriptStats>();
            pawn->GetEntity()->AddScript<scriptApplyInput>();
            pawn->GetEntity()->AddScript<ScriptActiveSkills>();
            pawn->GetEntity()->GetScript<ScriptActiveSkills>()->UpgradeActiveSkill();
            pawn->GetEntity()->GetScript<ScriptActiveSkills>()->UpgradeActiveSkill();
            player.pawn = std::move(pawn);

            EnterCriticalSection(&m_playersCS);

            m_players.emplace(id, std::move(player));
            m_lastInputTime[id] = std::chrono::steady_clock::now();

            LeaveCriticalSection(&m_playersCS);

            {
                EnterCriticalSection(&m_playersCS);

                auto itStored = m_players.find(id);
                if (itStored != m_players.end())
                {
                    ServerPlayer& stored = itStored->second;
                    if (m_sm)
                    {
                        Lobby* lobbyScene = m_sm->GetScene<Lobby>();
                        if (lobbyScene)
                        {
                            lobbyScene->AddPlayerReference(&stored);
                        }
                    }
                }

                LeaveCriticalSection(&m_playersCS);
            }

            std::string answer = "ok login";

            Bousk::SerializerNetwork::SerializerNetwork serializer;
            serializer.write(static_cast<Bousk::uint8>(NetMsg::Login));
            serializer.write(answer);
            serializer.write(id);

            m_socket->SendTo(serializer.buffer(), serializer.bufferSize(), ip.c_str(), port);

            std::cerr << "login ok player id : " << id << "\n";
        }
    }
    else
    {
        std::cerr << "DoLogin: unknown request type or malformed command\n";
    }
}

static uint32_t s_snapshotSeq = 0;
static bool s_endRunBroadcasted = false;

void AppServer::SendSnapshot()
{
    Bousk::SerializerNetwork::SerializerNetwork s;

    s.write((uint8)NetMsg::Snapshot);
    s.write((uint32)s_snapshotSeq);

    std::vector<PInfo> playersSnapshot;
    {
        EnterCriticalSection(&m_playersCS);

        playersSnapshot.reserve(m_players.size());
        for (const auto& [id, p] : m_players)
        {
            playersSnapshot.push_back({ id, p.pawn ? p.pawn->GetEntity() : nullptr, p.logged });
        }

        LeaveCriticalSection(&m_playersCS);
    }

    s.write((uint32)playersSnapshot.size());
    for (auto& p : playersSnapshot)
    {
        if (!p.pawnEntity) continue;
        s.write(p.id);
        s.write(p.pawnEntity->m_transform.GetPosition());
        s.write(p.pawnEntity->m_transform.GetQuat());
    }

    std::vector<std::pair<uint32_t, Entity*>> netEntitiesSnapshot;
    {
        EnterCriticalSection(&m_netEntitiesCS);

        netEntitiesSnapshot.reserve(m_netEntities.size());
        for (auto& netEntity : m_netEntities)
        {
            netEntitiesSnapshot.emplace_back(netEntity.first, netEntity.second);
        }

        LeaveCriticalSection(&m_netEntitiesCS);
    }

    // �crire le nombre d'entit�s r�seau
    s.write((uint32)netEntitiesSnapshot.size());

    for (auto& netEntity : netEntitiesSnapshot)
    {
        uint32_t netId = netEntity.first;
        Entity* ent = netEntity.second;
        if (!ent) continue;

        NetMsg entityMsg = NetMsg::Unknown;
        const std::string name = ent->GetName();

        if (name.find("Bullet") != std::string::npos || ent->HasScript<ScriptProjectile>())
        {
            entityMsg = NetMsg::Projectile;
        }
        else if (name.find("Enemy") != std::string::npos || name.find("Capybara") != std::string::npos)
        {
            entityMsg = NetMsg::Enemy;
        }
        else
        {
            entityMsg = NetMsg::Unknown;
        }

        s.write(netId);
        s.write(static_cast<Bousk::uint8>(entityMsg));
        s.write(ent->m_transform.GetPosition());
        s.write(ent->m_transform.GetQuat());
    }

    std::vector<Addr> targets;
    {
        EnterCriticalSection(&m_playersCS);

        targets.reserve(m_players.size());
        for (auto& client : m_players)
        {
            targets.push_back({ client.second.ip, client.second.port, client.second.logged });
        }

        LeaveCriticalSection(&m_playersCS);
    }

    for (auto& t : targets)
    {
        if (t.logged)
        {
            int sent = m_socket->SendTo(s.buffer(), s.bufferSize(), t.ip.c_str(), t.port);
            if (sent <= 0) {
                int err = Sockets::GetError();
                std::cerr << "SendSnapshot: SendTo failed to " << t.ip << ":" << t.port << " err=" << err << "\n";
            }
        }
    }

    ++s_snapshotSeq;
}

void AppServer::UpdateWorld(float dt)
{
    EnterCriticalSection(&m_playersCS);
    bool noPlayers = m_players.empty();
    LeaveCriticalSection(&m_playersCS);

    EnterCriticalSection(&m_netEntitiesCS);
    bool noNet = m_netEntities.empty();
    LeaveCriticalSection(&m_netEntitiesCS);

    if (noNet || noPlayers) return;

    // --- Build players positions snapshot (must be available before using) ---
    std::vector<PPos> playersPos;
    {
        EnterCriticalSection(&m_playersCS);

        playersPos.reserve(m_players.size());
        for (auto& client : m_players)
        {
            const ServerPlayer& sp = client.second;
            if (!sp.logged || !sp.pawn || !sp.pawn->GetEntity())
            {
                playersPos.push_back({ client.first, XMFLOAT3{0,0,0}, false });
                continue;
            }
            playersPos.push_back({ client.first, sp.pawn->GetEntity()->m_transform.GetPosition(), true });
        }

        LeaveCriticalSection(&m_playersCS);
    }

    {
        std::vector<Entity*> netEntities;
        EnterCriticalSection(&m_netEntitiesCS);
        netEntities.reserve(m_netEntities.size());
        for (const auto& kv : m_netEntities) {
            if (kv.second) netEntities.push_back(kv.second);
        }
        LeaveCriticalSection(&m_netEntitiesCS);

        for (Entity* ent : netEntities)
        {
            if (!ent || !ent->IsActive() || ent->IsDestroyed()) continue;

            if (ent->GetName().find("Bullet") != std::string::npos || ent->GetScript<ScriptProjectile>() != nullptr)
                continue;

            bool isEnemy = false;
            if (ScriptStats* scripstats = ent->GetScript<ScriptStats>()) {
                if (scripstats->GetEnemyClass() != EnemyType::NONE) 
                    isEnemy = true;
            }

            const std::string name = ent->GetName();
            if (!isEnemy) {
                if (name.find("Enemy") != std::string::npos || name.find("Capybara") != std::string::npos)
                    isEnemy = true;
            }
            if (!isEnemy) continue;

            XMFLOAT3 entPos = ent->m_transform.GetPosition();
            bool found = false;
            XMFLOAT3 nearest{ 0.f, 0.f, 0.f };
            float bestSq = FLT_MAX;

            for (auto& pinfo : playersPos)
            {
                if (!pinfo.valid) continue;
                float dx = pinfo.pos.x - entPos.x;
                float dz = pinfo.pos.z - entPos.z;
                float dsq = dx * dx + dz * dz;

                if (dsq < bestSq)
                {
                    bestSq = dsq;
                    nearest = pinfo.pos;
                    found = true;
                }
            }

            if (!found) continue;

            float dx = nearest.x - entPos.x;
            float dz = nearest.z - entPos.z;
            float lenSq = dx * dx + dz * dz;

            if (lenSq <= 1e-6f) continue;

            float invLen = 1.0f / sqrtf(lenSq);
            float nx = dx * invLen;
            float nz = dz * invLen;

            float yaw = atan2f(nx, nz);

            XMFLOAT4 qf;
            XMVECTOR q = XMQuaternionRotationRollPitchYaw(0.0f, yaw, 0.0f);
            XMStoreFloat4(&qf, q);

            ent->m_transform.SetQuat(qf);
        }
    }

    // Lose condition: if all players are dead, broadcast end run
    if (!s_endRunBroadcasted && IsAllPlayerDead())
    {
        std::cerr << "[AppServer] All players dead -> broadcasting SwitchScene(Lobby) + UIEndRun=true\n";

        Bousk::SerializerNetwork::SerializerNetwork s;
        s.write(static_cast<Bousk::uint8>(NetMsg::SwitchScene));
        s.write(static_cast<Bousk::uint8>(NetMsg::Lobby));
        s.write(static_cast<bool>(true));

        std::vector<Addr> targets;
        EnterCriticalSection(&m_playersCS);

        targets.reserve(m_players.size());
        for (auto& client : m_players)
        {
            targets.push_back({ client.second.ip, client.second.port, client.second.logged });
        }

        LeaveCriticalSection(&m_playersCS);

        // broadcast
        for (auto& t : targets)
        {
            if (!t.logged) continue;
            int sent = m_socket->SendTo(s.buffer(), s.bufferSize(), t.ip.c_str(), t.port);
            if (sent <= 0) {
                int err = Sockets::GetError();
                std::cerr << "UpdateWorld: SwitchScene broadcast SendTo failed to " << t.ip << ":" << t.port << " err=" << err << "\n";
            }
        }

        EnterCriticalSection(&m_playersCS);
        // Reset player positions 
        for (auto& client : m_players)
        {
            ServerPlayer& sp = client.second;
            if (!sp.pawn || !sp.pawn->GetEntity()) continue;

            sp.pawn->GetEntity()->m_transform.SetPosition(-30.f, 200.f, 40.f);

            sp.pawn->GetEntity()->GetComponent<ComponentRigidBody>()->SetGroundPos(70.f);
            sp.pawn->GetEntity()->GetComponent<ComponentRigidBody>()->SetVelocity(XMFLOAT3{ 0.f, 0.f, 0.f });

        }
        LeaveCriticalSection(&m_playersCS);

        s_endRunBroadcasted = true;
    }
}

void AppServer::BroadcastEnemySpawn(NetMsg scene, uint32_t netId, EnemyType type, const XMFLOAT3& pos, const XMFLOAT4& quat)
{
    Bousk::SerializerNetwork::SerializerNetwork s;
    s.write(static_cast<Bousk::uint8>(scene));
    s.write(static_cast<Bousk::uint8>(NetMsg::Enemy));
    s.write(netId);
    s.write(static_cast<Bousk::uint8>(type));
    s.write(pos);
    s.write(quat);

    std::vector<Addr> targets;
    EnterCriticalSection(&m_playersCS);

    targets.reserve(m_players.size());

    for (auto& client : m_players)
    {
        targets.push_back({ client.second.ip, client.second.port, client.second.logged });
    }

    LeaveCriticalSection(&m_playersCS);

    for (auto& t : targets)
    {
        if (t.logged)
        {
            int sent = m_socket->SendTo(s.buffer(), s.bufferSize(), t.ip.c_str(), t.port);

            if (sent <= 0) {
                int err = Sockets::GetError();
                std::cerr << "BroadcastEnemySpawn: SendTo failed to " << t.ip << ":" << t.port << " err=" << err << "\n";
            }
        }
    }

    ++s_snapshotSeq;
}

void AppServer::BroadcastProjectileSpawn(NetMsg scene, uint32_t netId, BulletType bulletType, const XMFLOAT3& pos, const XMFLOAT4& quat)
{
    Bousk::SerializerNetwork::SerializerNetwork s;
    s.write(static_cast<Bousk::uint8>(scene));
    s.write(static_cast<Bousk::uint8>(NetMsg::Projectile));
    s.write(netId);
    s.write(static_cast<Bousk::uint8>(bulletType));
    s.write(pos);
    s.write(quat);

    std::vector<Addr> targets;
    EnterCriticalSection(&m_playersCS);

    targets.reserve(m_players.size());

    for (auto& client : m_players)
    {
        targets.push_back({ client.second.ip, client.second.port, client.second.logged });
    }

    LeaveCriticalSection(&m_playersCS);

    for (auto& t : targets)
    {
        if (t.logged)
        {
            int sent = m_socket->SendTo(s.buffer(), s.bufferSize(), t.ip.c_str(), t.port);

            if (sent <= 0) {
                int err = Sockets::GetError();
                std::cerr << "BroadcastProjectileSpawn: SendTo failed to " << t.ip << ":" << t.port << " err=" << err << "\n";
            }
        }
    }

    ++s_snapshotSeq;
}

void AppServer::BroadcastItem(NetMsg scene, ItemType itemType, const XMFLOAT3& pos) {

    Bousk::SerializerNetwork::SerializerNetwork s;
    s.write(static_cast<Bousk::uint8>(scene));
    s.write(static_cast<Bousk::uint8>(NetMsg::Item));
    s.write(static_cast<Bousk::uint8>(itemType));
    s.write(pos);

    std::vector<Addr> targets;
    EnterCriticalSection(&m_playersCS);

    targets.reserve(m_players.size());
    for (auto& client : m_players)
    {
        targets.push_back({ client.second.ip, client.second.port, client.second.logged });
    }

    LeaveCriticalSection(&m_playersCS);

    for (auto& t : targets)
    {
        if (t.logged)
        {
            int sent = m_socket->SendTo(s.buffer(), s.bufferSize(), t.ip.c_str(), t.port);
            if (sent <= 0) {
                int err = Sockets::GetError();
                std::cerr << "BroadcastItem: SendTo failed to " << t.ip << ":" << t.port << " err=" << err << "\n";
            }
        }
    }

    ++s_snapshotSeq;
}

void AppServer::BroadcastGenerationMap(NetMsg scene, const std::vector<RoomNetData>& rooms)
{
    if (!m_socket) return;

    Bousk::SerializerNetwork::SerializerNetwork s;

    s.write(static_cast<Bousk::uint8>(scene));
    s.write(static_cast<Bousk::uint8>(NetMsg::GenerationMap));
    s.write(static_cast<Bousk::uint32>(rooms.size()));

    for (const auto& r : rooms)
    {
        s.write(r.pos);

        for (int i = 0; i < 4; ++i)
            s.write(static_cast<bool>(r.doorOpened[i]));
        for (int i = 0; i < 4; ++i)
            s.write(static_cast<Bousk::uint8>(r.doorEventMsg[i]));
    }

    // snapshot adresses
    std::vector<Addr> targets;
    EnterCriticalSection(&m_playersCS);

    targets.reserve(m_players.size());
    for (auto& client : m_players)
    {
        targets.push_back({ client.second.ip, client.second.port, client.second.logged });
    }

    LeaveCriticalSection(&m_playersCS);

    for (auto& t : targets)
    {
        if (t.logged)
        {
            int sent = m_socket->SendTo(s.buffer(), s.bufferSize(), t.ip.c_str(), t.port);
            if (sent <= 0) {
                int err = Sockets::GetError();
                std::cerr << "BroadcastGenerationMap: SendTo failed to " << t.ip << ":" << t.port << " err=" << err << "\n";
            }
        }
    }
    ++s_snapshotSeq;
}

void AppServer::eBroadcastDestroyNetEntity(uint32_t netId)
{
    if (!m_socket) return;

    Bousk::SerializerNetwork::SerializerNetwork s;
    s.write(static_cast<Bousk::uint8>(NetMsg::Biome1)); // IMPORTANT
    s.write(static_cast<Bousk::uint8>(NetMsg::DestroyEntity));
    s.write(static_cast<Bousk::uint32>(netId));

    std::vector<Addr> targets;
    EnterCriticalSection(&m_playersCS);

    for (auto& client : m_players)
        targets.push_back({ client.second.ip, client.second.port, client.second.logged });

    LeaveCriticalSection(&m_playersCS);

    for (auto& t : targets)
        if (t.logged)
            m_socket->SendTo(s.buffer(), s.bufferSize(), t.ip.c_str(), t.port);
}

std::vector<Entity*> AppServer::GetPlayerEntities()
{
    std::vector<Entity*> playerEntities;
    EnterCriticalSection(&m_playersCS);

    for (const auto& [id, player] : m_players)
    {
        if (player.logged && player.pawn && player.pawn->GetEntity())
        {
            playerEntities.push_back(player.pawn->GetEntity());
        }
    }

    LeaveCriticalSection(&m_playersCS);
    return playerEntities;
}

bool AppServer::IsAllPlayerAlive() const
{
    bool allAlive = true;
    EnterCriticalSection(const_cast<CRITICAL_SECTION*>(&m_playersCS));
    for (const auto& [id, player] : m_players)
    {
        if (player.logged && player.pawn && player.pawn->GetEntity())
        {
            ScriptStats* stats = player.pawn->GetEntity()->GetScript<ScriptStats>();
            if (stats && stats->GetStats().IsDead() == true)
            {
                allAlive = false;
                break;
            }
        }
    }
    LeaveCriticalSection(const_cast<CRITICAL_SECTION*>(&m_playersCS));
	return allAlive;
}

bool AppServer::IsAllPlayerDead() const
{
    bool allDead = true;
    int countedPlayers = 0;

    EnterCriticalSection(const_cast<CRITICAL_SECTION*>(&m_playersCS));

    for (const auto& [id, player] : m_players)
    {
        if (!player.logged || !player.pawn || !player.pawn->GetEntity())
            continue;

        ++countedPlayers;

        ScriptStats* stats = player.pawn->GetEntity()->GetScript<ScriptStats>();
        if (!stats)
        {
            allDead = false;
            break;
        }

		if (stats->GetStats().IsDead() == false)
        {
            allDead = false;
            break;
        }
    }

    LeaveCriticalSection(const_cast<CRITICAL_SECTION*>(&m_playersCS));

    if (countedPlayers == 0) return false;

    return allDead;
}

void AppServer::BroadcastRoomCleared(NetMsg scene, const XMFLOAT3& center)
{
    if (!m_socket) return;

    Bousk::SerializerNetwork::SerializerNetwork s;
    s.write(static_cast<Bousk::uint8>(scene));
    s.write(static_cast<Bousk::uint8>(NetMsg::RoomEvent));
    s.write(std::string("RoomCleared"));

    std::vector<Addr> targets;
    EnterCriticalSection(&m_playersCS);

    for (auto& client : m_players)
        targets.push_back({ client.second.ip, client.second.port, client.second.logged });

    LeaveCriticalSection(&m_playersCS);

    for (auto& t : targets)
        if (t.logged)
            m_socket->SendTo(s.buffer(), s.bufferSize(), t.ip.c_str(), t.port);
}
