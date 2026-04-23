#include "pch.h"
#include "AppClient.h"
#include "NetWork/NetBridge.h"

AppClient* AppClient::s_instance = nullptr;

static std::mutex s_recvQueueMutex;
static std::deque<std::vector<uint8_t>> s_recvQueue;
static std::deque<std::pair<std::string, u_short>> s_recvMeta;

AppClient::AppClient()
{
    InitializeCriticalSection(&m_pendingInputsCS);

    s_instance = this;
}

AppClient* AppClient::GetAppClient()
{
    if (AppManager::GetApp())
    {
        if (auto app = dynamic_cast<AppClient*>(AppManager::GetApp()))
        {
            return app;
        }
    }

    return s_instance;
}

AppClient::~AppClient()
{
    if (s_instance == this) s_instance = nullptr;

    DestroyDebugConsole();
    DeleteCriticalSection(&m_pendingInputsCS);
}

void AppClient::Init()
{
    Sockets::Start();

    m_socket = new UDPSocket();
    m_socket->SetNonBlocking(true);

    m_gm = GameManager::GetInstance();
    m_em = &m_gm->GetEntityManager();
    m_sm = &m_gm->GetSceneManager();

    m_sm->AddScene<LogInScene>();
    m_sm->AddScene<Lobby>();
    m_sm->AddScene<Biome3>();
    m_sm->AddScene<Biome1>();
    m_sm->AddScene<UIStartRun>();
    m_sm->AddScene<UISkillTree>();
    m_sm->AddScene<UIPlayerInfo>();
    m_sm->AddScene<UISelectClass>();
    m_sm->AddScene<UISelectReward>();
    m_sm->AddScene<UIEndRun>();

    RegisterTextures();
    OBJRegister();
    CreatePrefabs();

    StartReceiveThread();

    CreateDebugConsole("Client");

    m_initialized = true;
}

void AppClient::Update(const GameTimer& gt)
{
    if (GetKey(Keyboard::ESCAPE))
        PostQuitMessage(0);

    float dt = gt.DeltaTime();

    std::deque<std::vector<uint8_t>> localBufs;
    std::deque<std::pair<std::string, u_short>> localMeta;
    {
        std::lock_guard<std::mutex> lk(s_recvQueueMutex);
        localBufs.swap(s_recvQueue);
        localMeta.swap(s_recvMeta);
    }

    for (size_t i = 0; i < localBufs.size(); ++i)
    {
        if (localBufs[i].empty()) continue;

        Bousk::SerializerNetwork::DeserializerNetwork d(localBufs[i].data(), localBufs[i].size());
        Bousk::uint8 rawType = 0;

        if (!d.read(rawType)) continue;

        NetMsg type = static_cast<NetMsg>(rawType);

        if (type == NetMsg::Snapshot)
        {
            ProcessSnapshot(localBufs[i].data(), localBufs[i].size());
            continue;
        }

        if (type == NetMsg::SwitchScene)
        {
            Bousk::uint8 sceneTypeRaw = 0;
            if (!d.read(sceneTypeRaw)) continue;
            NetMsg sceneMsg = static_cast<NetMsg>(sceneTypeRaw);

            bool uiEndRun = false;
            // Read the optional uiEndRun flag only when the server sends a Lobby switch
            if (sceneMsg == NetMsg::Lobby) {
                if (!d.read(uiEndRun)) {
                    // if read fails, default to false
                    uiEndRun = false;
                }
            }

            std::cerr << "[AppClient] Received SwitchScene -> " << static_cast<int>(sceneTypeRaw) << " uiEndRun=" << uiEndRun << "\n";


            if (sceneMsg == NetMsg::Lobby) {
                m_sm->SwitchScene<Lobby>();
                m_sm->SetSceneActive<UIEndRun>(uiEndRun);

                bool anyUIOpen = m_sm->IsSceneActive<UIEndRun>();

                ShowMouseCursor(anyUIOpen);
                LockMouseCursor(!anyUIOpen);
            }
            else if (sceneMsg == NetMsg::Biome1)
                m_sm->SwitchScene<Biome1>();
            

            // PLayer switching scene
            Player* lp = GetLocalPlayer();
            if (lp && lp->GetEntity() && m_sm)
            {
                Scene* prev = m_sm->GetSceneOfEntity(lp->GetEntity());
                Scene* target = nullptr;
                if (sceneMsg == NetMsg::Lobby) target = m_sm->GetScene<Lobby>();
                else if (sceneMsg == NetMsg::Biome1) target = m_sm->GetScene<Biome1>();

                if (target && prev && prev != target)
                {
                    prev->UnregisterEntity(lp->GetEntity());
                    target->RegisterEntity(lp->GetEntity());
                    lp->GetEntity()->SetActive(true);
                }
            }

			// Call SwitchScene Once In Scene
            Scene* target = nullptr;
            if (m_sm)
            {
                if (sceneMsg == NetMsg::Lobby) target = m_sm->GetScene<Lobby>();
                else if (sceneMsg == NetMsg::Biome1) target = m_sm->GetScene<Biome1>();
            }

            if (target)
            {
                m_sm->DispatchNetworkPacket(localBufs[i].data(), localBufs[i].size(), 0, static_cast<int>(localMeta[i].second), target);
            }

            continue;
        }

        if (type == NetMsg::Biome3)
        {
            Scene* biome3 = m_sm->GetScene<Biome3>();
            if (biome3)
                m_sm->DispatchNetworkPacket(localBufs[i].data(), localBufs[i].size(), 0, static_cast<int>(localMeta[i].second), biome3);
            else
                m_sm->DispatchNetworkPacket(localBufs[i].data(), localBufs[i].size(), 0, static_cast<int>(localMeta[i].second));
            continue;
        }

        if (type == NetMsg::Biome1)
        {
            Scene* biome1 = m_sm->GetScene<Biome1>();
            if (biome1)
                m_sm->DispatchNetworkPacket(localBufs[i].data(), localBufs[i].size(), 0, static_cast<int>(localMeta[i].second), biome1);
            else
                m_sm->DispatchNetworkPacket(localBufs[i].data(), localBufs[i].size(), 0, static_cast<int>(localMeta[i].second));
            continue;
        }

        if (type == NetMsg::Login)
        {
            Scene* loginScene = m_sm->GetScene<LogInScene>();
            if (loginScene)
                m_sm->DispatchNetworkPacket(localBufs[i].data(), localBufs[i].size(), 0, static_cast<int>(localMeta[i].second), loginScene);
            else
                m_sm->DispatchNetworkPacket(localBufs[i].data(), localBufs[i].size(), 0, static_cast<int>(localMeta[i].second));
            continue;
        }

        if (type == NetMsg::Lobby)
        {
            Scene* lobbyScene = m_sm->GetScene<Lobby>();
            if (lobbyScene)
                m_sm->DispatchNetworkPacket(localBufs[i].data(), localBufs[i].size(), 0, static_cast<int>(localMeta[i].second), lobbyScene);
            else
                m_sm->DispatchNetworkPacket(localBufs[i].data(), localBufs[i].size(), 0, static_cast<int>(localMeta[i].second));
            continue;
        }

        if (m_sm) {
            m_sm->DispatchNetworkPacket(localBufs[i].data(), localBufs[i].size(), 0, static_cast<int>(localMeta[i].second));
        }
    }

    if (m_sm) {
        m_sm->NetworkTick(dt, m_socket);
    }
}

void AppClient::StartReceiveThread()
{
    HANDLE hThread = CreateThread(nullptr, 0, &AppClient::ReceiveThread, this, 0, nullptr);

    if (!hThread) {
        std::cerr << "Failed to create thread. Error: " << GetLastError() << "\n";
    }
    else {
        CloseHandle(hThread);
    }
}

DWORD WINAPI AppClient::ReceiveThread(LPVOID lpParameter)
{
    AppClient* pThis = static_cast<AppClient*>(lpParameter);
    if (!pThis) return 0;

    auto lastTime = std::chrono::steady_clock::now();

    CreateDebugConsole("Client ReceiveThread");

    while (true)
    {
        auto now = std::chrono::steady_clock::now();

        std::chrono::duration<float> elapsed = now - lastTime;

        float dt = elapsed.count();

        if (dt <= 0.f) dt = 0.001f;
        if (dt > 0.1f) dt = 0.1f;
        lastTime = now;

        pThis->ReceivePackets();

        if (pThis->m_socket)
        {
            std::vector<PendingInput> toSend;
            {
                EnterCriticalSection(&pThis->m_pendingInputsCS);

                if (!pThis->m_pendingInputs.empty())
                    toSend.swap(pThis->m_pendingInputs);

                LeaveCriticalSection(&pThis->m_pendingInputsCS);
            }

            for (const auto& p : toSend)
            {
                std::vector<Bousk::uint8> stateBytes;
                stateBytes.reserve(p.state.size());
                for (const auto& st : p.state)
                    stateBytes.push_back(static_cast<Bousk::uint8>(st));

                Bousk::SerializerNetwork::SerializerNetwork s;
                s.write(static_cast<Bousk::uint8>(NetMsg::Input));
                s.write(static_cast<uint32_t>(pThis->m_id));
                s.write(p.seq);
                s.write(std::string(stateBytes.begin(), stateBytes.end()));
                s.write(p.quat);

                int sent = pThis->m_socket->SendTo(s.buffer(), s.bufferSize(), IP_SERVER, PORT_SERVER);
                if (sent <= 0)
                    std::cerr << "AppClient::ReceiveThread - SendTo failed, WSAGetLastError=" << WSAGetLastError() << "\n";
            }
        }

        if (pThis->m_sm) {
            pThis->m_sm->NetworkTick(dt, pThis->m_socket);
        }

        Sleep(1);
    }
    return 0;
}

void AppClient::ReceivePackets()
{
    uint8 buffer[1024];
    std::string ip;
    u_short port;

    if (!m_socket) return;

    int received = m_socket->ReceiveFrom(buffer, sizeof(buffer), ip, port);
    if (received <= 0) return;

    //on fait �a pour update avec le frameRate du Client et non du Reseau
    // copy du packet
    std::vector<uint8_t> copy(buffer, buffer + received);
    {
        std::lock_guard<std::mutex> lk(s_recvQueueMutex);
        s_recvQueue.push_back(std::move(copy));
        s_recvMeta.emplace_back(ip, port);
    }
}

void AppClient::SendInputs(std::vector<PlayerState> state, const XMFLOAT4 camQuat)
{
    if (!m_socket) return;
    if (m_localPlayer == nullptr) return;

    auto now = std::chrono::steady_clock::now();
    const std::chrono::milliseconds minInterval(20);

    bool timeElapsed = (now - m_lastSend) >= minInterval;

    bool send = false;
    if (state != m_lastState) send = true;
    if (timeElapsed) send = true;

    if (!send) return;

    PendingInput p;
    p.seq = ++m_nextInputSeq;
    for (PlayerState s : state)
    {
        if (s > PlayerState::AttackSpecial3) continue;
	}
    p.state = state;
    p.quat = camQuat;

    EnterCriticalSection(&m_pendingInputsCS);
    m_pendingInputs.push_back(p);
    LeaveCriticalSection(&m_pendingInputsCS);

    m_lastState = state;
    m_lastSend = now;
}

void AppClient::SetOnlineInfos(int id, UDPSocket* socket)
{
    std::cerr << "AppClient::SetOnlineInfos called -> id=" << id << " socket=" << (void*)socket << "\n";
    m_id.store(id);
    m_socket = socket;
}

void AppClient::SendNetMsg(NetMsg type, const std::string& payload, uint32_t id)
{
    if (!m_socket) {
        std::cerr << "AppClient::SendNetMsg - abort: m_socket == nullptr; type=" << static_cast<int>(type)
                  << " payload_len=" << payload.size() << " id=" << id << "\n";
        return;
    }

    Bousk::SerializerNetwork::SerializerNetwork s;
    s.write(static_cast<Bousk::uint8>(type));
    s.write(payload);
    if (id != 0) s.write(id);

    int sent = m_socket->SendTo(s.buffer(), s.bufferSize(), IP_SERVER, PORT_SERVER);
}

void AppClient::SendNetMsg(NetMsg type1, NetMsg type2, const std::string& payload, uint32_t id)
{
    Bousk::SerializerNetwork::SerializerNetwork s;

    s.write(static_cast<Bousk::uint8>(type1));
    s.write(static_cast<Bousk::uint8>(type2));
    s.write(payload);

    if (id != 0) s.write(id);

    int sent = m_socket->SendTo(s.buffer(), s.bufferSize(), IP_SERVER, PORT_SERVER);
}

void AppClient::SendStats()
{
    Player* localPlayer = m_localPlayer;
    if (!localPlayer) return;
    ScriptStats* scriptStats = GetLocalPlayer()->GetEntity()->GetScript<ScriptStats>();
	Stats* stats = &scriptStats->GetStats();
    Bousk::SerializerNetwork::SerializerNetwork s;

    if (scriptStats == nullptr) return;

    s.write(static_cast<Bousk::uint8>(NetMsg::StatsUpdate));
    s.write(m_id.load());
    s.write(static_cast<Bousk::uint8>(scriptStats->GetPlayerClass()));
    s.write(stats->GetBoostAttack());
    s.write(stats->GetBoostAttackSpeed());
    s.write(stats->GetBoostCooldown());
    s.write(stats->GetBoostCriticalChance());
    s.write(stats->GetBoostCriticalDamage());
    s.write(stats->GetBoostHealth());
    s.write(stats->GetBoostMoveSpeed());
    s.write(stats->GetBoostRegen());

    int sent = m_socket->SendTo(s.buffer(), s.bufferSize(), IP_SERVER, PORT_SERVER);
}

// Implémentation ajoutée : envoie un SerializerNetwork pré-construit via le socket UDP vers le serveur.
void AppClient::SendSerialized(const Bousk::SerializerNetwork::SerializerNetwork& s)
{
    if (!m_socket) {
        std::cerr << "AppClient::SendSerialized - abort: m_socket == nullptr\n";
        return;
    }

    const auto buf = s.buffer();
    const auto bufSize = s.bufferSize();

    if (bufSize == 0) {
        std::cerr << "AppClient::SendSerialized - warning: buffer empty\n";
        return;
    }

    int sent = m_socket->SendTo(buf, bufSize, IP_SERVER, PORT_SERVER);
    if (sent <= 0) {
        std::cerr << "AppClient::SendSerialized - SendTo failed, WSAGetLastError=" << WSAGetLastError() << "\n";
    }
}

void AppClient::ProcessSnapshot(const Bousk::uint8* data, size_t size)
{
    auto t0 = std::chrono::high_resolution_clock::now();

    if (!data || size == 0) return;

    Bousk::SerializerNetwork::DeserializerNetwork d(data, size);

    Bousk::uint8 rawType = 0;
    if (!d.read(rawType)) return;

    NetMsg type = static_cast<NetMsg>(rawType);
    if (type != NetMsg::Snapshot) return;

    uint32_t seq = 0;
    if (!d.read(seq)) return;
    uint32_t count = 0;
    if (!d.read(count)) return;

    std::cerr << "ProcessSnapshot: seq=" << seq << " count=" << count << " (start)\n";

    // thresholds / params
    const float rotSnapThresholdDeg = SNAPTHRESHOLDROTATION;
    const float rotInterpLocal = 0.30f;
    const float rotInterpRemote = 0.35f;
    const float RAD2DEG = 180.0f / XM_PI;

    uint32_t clientId = static_cast<uint32_t>(GetID());
    Player* localPlayer = m_localPlayer;

    Scene* currentScene = (m_sm ? m_sm->GetCurrentScene() : nullptr);

    bool foundClientInSnapshot = false;

    // --- players block (existing) ---
    for (uint32_t i = 0; i < count; ++i)
    {
        uint32_t id = 0;
        float px = 0.f, py = 0.f, pz = 0.f;
        XMFLOAT4 serverQuat = XMFLOAT4(0.f, 0.f, 0.f, 1.f);

        if (!d.read(id)) break;
        if (!d.read(px)) break;
        if (!d.read(py)) break;
        if (!d.read(pz)) break;
        if (!d.read(serverQuat)) break;

        if (id == clientId) {
            foundClientInSnapshot = true;
            if (localPlayer && localPlayer->GetEntity())
            {
                Entity* e = localPlayer->GetEntity();

                XMFLOAT3 cur = e->m_transform.GetPosition();
                float dx = px - cur.x;
                float dy = py - cur.y;
                float dz = pz - cur.z;
                float dist2 = dx * dx + dy * dy + dz * dz;

                const float snapThreshold = SNAPTHRESHOLDPOSITION;
                if (dist2 > snapThreshold * snapThreshold)
                {
                    e->m_transform.SetPosition(px, py, pz);
                }
                else
                {
                    XMFLOAT3 newPos{ cur.x + dx * 0.2f, cur.y + dy * 0.2f, cur.z + dz * 0.2f };
                    e->m_transform.SetPosition(newPos);
                }

                XMFLOAT4 localQuatF = e->m_transform.GetQuat();
                XMVECTOR qLocal = XMLoadFloat4(&localQuatF);
                XMVECTOR qServer = XMLoadFloat4(&serverQuat);

                float dot = XMVectorGetX(XMVector4Dot(qLocal, qServer));
                if (dot < 0.0f)
                {
                    qServer = XMVectorNegate(qServer);
                    dot = -dot;
                }
                dot = std::clamp(dot, -1.0f, 1.0f);

                float angleRad = 2.0f * acosf(dot);
                float angleDeg = angleRad * RAD2DEG;

                if (angleDeg > rotSnapThresholdDeg)
                {
                    e->m_transform.SetQuat(serverQuat);
                }
                else
                {
                    XMVECTOR qNew = XMQuaternionSlerp(qLocal, qServer, rotInterpLocal);
                    XMFLOAT4 qNewF; XMStoreFloat4(&qNewF, qNew);
                    e->m_transform.SetQuat(qNewF);
                }
            }
            continue;
        }

        // Remote players: update entity in current scene
        if (!currentScene) continue;

        for (Entity* ent : currentScene->GetEntitiesOfThisScene())
        {
            if (!ent) continue;
            if (ent->GetName() == "Player_" + std::to_string(id))
            {
                ent->m_transform.SetPosition(px, py, pz);

                XMFLOAT4 curQuatF = ent->m_transform.GetQuat();
                XMVECTOR qCur = XMLoadFloat4(&curQuatF);
                XMVECTOR qSrv = XMLoadFloat4(&serverQuat);

                float dot = XMVectorGetX(XMVector4Dot(qCur, qSrv));
                if (dot < 0.0f) { qSrv = XMVectorNegate(qSrv); dot = -dot; }
                dot = std::clamp(dot, -1.0f, 1.0f);

                float angleRad = 2.0f * acosf(dot);
                float angleDeg = angleRad * RAD2DEG;

                if (angleDeg > rotSnapThresholdDeg)
                {
                    ent->m_transform.SetQuat(serverQuat);
                }
                else
                {
                    XMVECTOR qNew = XMQuaternionSlerp(qCur, qSrv, rotInterpRemote);
                    XMFLOAT4 qNewF; XMStoreFloat4(&qNewF, qNew);
                    ent->m_transform.SetQuat(qNewF);
                }

                break;
            }
        }
    }

    // --- network entities block ---
    uint32_t netCount = 0;
    if (d.read(netCount))
    {
        auto activeScenes = m_sm ? m_sm->GetActiveScenes() : std::vector<Scene*>();

        for (uint32_t i = 0; i < netCount; ++i)
        {
            uint32_t netId = 0;
            Bousk::uint8 entityRawType = 0;
            float px = 0.f, py = 0.f, pz = 0.f;
            XMFLOAT4 serverQuat = XMFLOAT4(0.f,0.f,0.f,1.f);

            if (!d.read(netId)) break;
            if (!d.read(entityRawType)) break;
            if (!d.read(px) || !d.read(py) || !d.read(pz)) break;
            if (!d.read(serverQuat)) break;

            bool applied = false;

            NetMsg entityMsg = static_cast<NetMsg>(entityRawType);

            std::string expectedName;
            if (entityMsg == NetMsg::Projectile)
                expectedName = "Bullet_" + std::to_string(netId);
            else if (entityMsg == NetMsg::Enemy)
                expectedName = "Enemy_" + std::to_string(netId);

            if (!expectedName.empty())
            {
                for (Scene* s : activeScenes)
                {
                    if (!s) continue;
                    for (Entity* ent : s->GetEntitiesOfThisScene())
                    {
                        if (!ent) continue;
                        if (ent->GetName() == expectedName)
                        {
                            ent->m_transform.SetPosition(px, py, pz);
                            ent->m_transform.SetQuat(serverQuat);
                            applied = true;
                            break;
                        }
                    }
                    if (applied) break;
                }
            }
          
            if (!applied)
            {
                std::cerr << "[ProcessSnapshot] netEntity " << netId
                          << " (netMsgType=" << static_cast<int>(entityRawType) << ") not found in active scenes (pos=" << px << "," << py << "," << pz << ")\n";
            }
        }
    }

    if (!foundClientInSnapshot) {
        std::cerr << "ProcessSnapshot: clientId=" << clientId << " NOT found in snapshot seq=" << seq << "\n";
    }

    auto t1 = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration_cast<std::chrono::duration<double, std::milli>>(t1 - t0).count();
    std::cerr << "ProcessSnapshot: seq=" << seq << " done in " << ms << " ms\n";
}

void AppClient::CreatePrefabs()
{
    CreatePrefabPlayer();
    CreatePrefabStreetLamp();
    CreatePrefabSpotLight();
    CreatePrefabStaff();
    CreatePrefabBullet();
    CreatePrefabRoomTest();
    CreatePrefabMageIgnis();
    CreatePrefabMageLightning();
    CreatePrefabMageHollowPurple();
}

void AppClient::CreatePrefabPlayer()
{

}

void AppClient::CreatePrefabStreetLamp()
{
    Material* material = new Material();
    material->SetColor(Color::Black);

    Entity* pillar = m_em->CreateEntity();
    pillar->SetName("StreetLamp_Pillar");
    pillar->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateCylinder());
    pillar->GetComponent<ComponentMeshRenderer>()->SetMaterial(material);
    pillar->m_transform.SetOffset(XMFLOAT3(0.f, 0.f, 0.f));
    pillar->m_transform.SetScale(XMFLOAT3(0.5f, 5.f, 0.5f));

    material->SetColor(Color::White);

    Entity* topLight = m_em->CreateEntity();
    topLight->SetName("StreetLamp_TopLight");
    topLight->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateSphere());
    topLight->GetComponent<ComponentMeshRenderer>()->SetMaterial(material);
    topLight->AddComponent<ComponentLight>();
    topLight->m_transform.SetOffset(XMFLOAT3(0.f, 2.5f, 0.f));
    topLight->m_transform.SetScale(XMFLOAT3(2.f, 2.f, 2.f));

    auto pointLight = topLight->GetComponent<ComponentLight>();
    pointLight->SetType(LightType::POINT);
    pointLight->SetColor(Color::White);
    topLight->m_transform.SetPosition(topLight->m_transform.GetLastWorldPosition().x, topLight->m_transform.GetLastWorldPosition().y, topLight->m_transform.GetLastWorldPosition().z);

    Entity* streetLampGroupEntity = m_em->CreateEntity();
    streetLampGroupEntity->SetName("StreetLamp_Group");
    streetLampGroupEntity->AddChild(pillar);
    streetLampGroupEntity->AddChild(topLight);

    m_em->RegisterPrefab("StreetLamp", std::move(Prefab::FromEntity(*streetLampGroupEntity)));

    m_em->DestroyEntity(pillar);
    m_em->DestroyEntity(topLight);
}

void AppClient::CreatePrefabStreetLight()
{
    Entity* Light = m_em->CreateEntity();
    Light->AddComponent<ComponentMeshRenderer>();
    Light->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateSphere());
    Light->AddComponent<ComponentLight>();
    Light->m_transform.SetOffset(XMFLOAT3(0.f, 1.f, -5.f));
    Light->m_transform.SetScale(XMFLOAT3(0.1f, 0.1f, 0.1f));

    auto pointLight = Light->GetComponent<ComponentLight>();
    pointLight->SetType(LightType::POINT);
    pointLight->SetColor(Color::White);
    pointLight->SetIntensity(0.8);
    pointLight->SetRange(50.f);

    m_em->RegisterPrefab("StreetLight", std::move(Prefab::FromEntity(*Light)));

    m_em->DestroyEntity(Light);
}

void AppClient::CreatePrefabSpotLight()
{
    Material* mat = new Material();
    mat->SetColor(Color::DarkBlue);

    Entity* spotLight = m_em->CreateEntity();
    spotLight->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateSphere());
    spotLight->GetComponent<ComponentMeshRenderer>()->SetMaterial(mat);
    spotLight->m_transform.SetOffset(XMFLOAT3(0.f, 1.f, -5.f));
    spotLight->m_transform.SetScale(XMFLOAT3(2.f, 2.f, 2.f));

    auto* lightComp = spotLight->AddComponent<ComponentLight>();
    lightComp->SetType(LightType::SPOT);
    lightComp->SetColor(Color::Pink);
    lightComp->SetIntensity(0.8f);
    lightComp->SetRange(50.f);
    lightComp->SetStrength(2.f);
    lightComp->UseEntityForward(false);
    lightComp->SetDirection(0.f, 0.f, 1.f);
    lightComp->SetAngle(20.f);
    lightComp->SetPenumbra(30.f);

    spotLight->SetActive(false);

    m_em->RegisterPrefab("Projector", std::move(Prefab::FromEntity(*spotLight)));

    m_em->DestroyEntity(spotLight);
}

void AppClient::CreatePrefabBullet()
{
    Material* material = new Material();

    material->SetColor(Color::Yellow);

    Entity* bullet = m_em->CreateEntity();
    bullet->m_transform.SetScale(0.2f);

    bullet->AddComponent<ComponentSphereCollider>();
    //bullet->AddComponent<ComponentLight>()->SetType(LightType::POINT);
    bullet->AddComponent<ComponentCollider>();
    bullet->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateSphere());
    bullet->GetComponent<ComponentMeshRenderer>()->SetMaterial(material);

    m_em->RegisterPrefab("Bullet", std::move(Prefab::FromEntity(*bullet)));

    m_em->DestroyEntity(bullet);
}

void AppClient::CreatePrefabEnemy()
{

}

void AppClient::CreatePrefabRoomTest()
{
    float baseScale = 20.f;
    // -------- FLOOR --------

    Entity* floor = m_em->CreateEntity();
    floor->m_transform.SetScale(baseScale, 1.f, baseScale);

    floor->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateCube());
    floor->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(Color::DarkGreen);
    floor->AddComponent<ComponentBoxCollider>();

    // -------- Wall1 --------

    Entity* wall1 = m_em->CreateEntity();
    wall1->SetName("Wall");
    wall1->m_transform.SetOffset(0.0f, 5.f, baseScale);
    wall1->m_transform.SetRotationDegrees(90.f, 0.f, 0.f);
    wall1->m_transform.SetScale(baseScale, 1.f, baseScale * 0.5);

    wall1->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreatePlane());
    wall1->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(Color::GhostWhite);
    wall1->AddComponent<ComponentBoxCollider>();

    // -------- Wall2 --------

    Entity* wall2 = m_em->CreateEntity();
    wall2->SetName("Wall");
    wall2->m_transform.SetOffset(0.0f, 5.f, -baseScale);
    wall2->m_transform.SetRotationDegrees(90.f, 0.f, 0.f);
    wall2->m_transform.SetScale(baseScale, 1.f, baseScale * 0.5);

    wall2->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreatePlane());
    wall2->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(Color::GhostWhite);
    wall2->AddComponent<ComponentBoxCollider>();

    // -------- Wall3 --------

    Entity* wall3 = m_em->CreateEntity();
    wall3->SetName("Wall");
    wall3->m_transform.SetOffset(baseScale, 5.f, 0.0f);
    wall3->m_transform.SetRotationDegrees(90.f, 90.f, 0.f);
    wall3->m_transform.SetScale(baseScale, 1.f, baseScale * 0.5);

    wall3->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreatePlane());
    wall3->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(Color::GhostWhite);
    wall3->AddComponent<ComponentBoxCollider>();

    // -------- Wall4 --------

    Entity* wall4 = m_em->CreateEntity();
    wall4->SetName("Wall");
    wall4->m_transform.SetOffset(-baseScale, 5.f, 0.0f);
    wall4->m_transform.SetRotationDegrees(90.f, 90.f, 0.f);
    wall4->m_transform.SetScale(baseScale, 1.f, baseScale * 0.5);

    wall4->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreatePlane());
    wall4->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(Color::GhostWhite);
    wall4->AddComponent<ComponentBoxCollider>();

    // -------- Ceiling --------

    Entity* ceiling = m_em->CreateEntity();
    ceiling->SetName("Wall");
    ceiling->m_transform.SetScale(baseScale, 1.f, baseScale);
    ceiling->m_transform.SetOffset(0.0f, baseScale, 0.0f);

    ceiling->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateCube());
    ceiling->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(Color::GhostWhite);
    ceiling->AddComponent<ComponentBoxCollider>();

    // -------- Room Group --------

    Entity* room = m_em->CreateEntity();
    room->AddChild(floor);
    room->AddChild(wall1);
    room->AddChild(wall2);
    room->AddChild(wall3);
    room->AddChild(wall4);
    room->AddChild(ceiling);

    room->AddScript<ScriptRoomEvent>()->SetDistanceToTrigger(5);

    m_em->RegisterPrefab("Room1", std::move(Prefab::FromEntity(*room)));
    m_em->DestroyEntity(floor);
    m_em->DestroyEntity(wall1);
    m_em->DestroyEntity(wall2);
    m_em->DestroyEntity(wall3);
    m_em->DestroyEntity(wall4);
    m_em->DestroyEntity(ceiling);
    m_em->DestroyEntity(room);
}

void AppClient::CreatePrefabStaff()
{
    Material* mat = new Material();
    mat->SetColor(Color::Brown);

    Entity* staff = m_em->CreateEntity();
    staff->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateCylinder());
    staff->GetComponent<ComponentMeshRenderer>()->SetMaterial(mat);

    staff->m_transform.SetScale(XMFLOAT3(0.1f, 0.8f, 0.1f));


    mat->SetColor(Color::BlueViolet);

    Entity* cristal = m_em->CreateEntity();
    cristal->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateSphere());
    cristal->GetComponent<ComponentMeshRenderer>()->SetMaterial(mat);

    cristal->m_transform.SetOffset(0.f, 0.4f, 0.f);
    cristal->m_transform.SetScale(0.2f);

    Entity* staffGroup = m_em->CreateEntity();
    staffGroup->AddChild(staff);
    staffGroup->AddChild(cristal);

    m_em->RegisterPrefab("MageStaff", std::move(Prefab::FromEntity(*staffGroup)));

    m_em->DestroyEntity(staff);
    m_em->DestroyEntity(cristal);
}

void AppClient::CreatePrefabMageIgnis()
{
    Material* coreMat = new Material();
    coreMat->SetColor(Color::Coral);

    Entity* ignis = m_em->CreateEntity();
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

    m_em->RegisterPrefab("Mage_Ignis", std::move(Prefab::FromEntity(*ignis)));
    m_em->DestroyEntity(ignis);
}

void AppClient::CreatePrefabMageLightning()
{
    Material* coreMat = new Material();
    coreMat->SetColor(Color::White);

    Entity* core = m_em->CreateEntity();
    core->AddComponent<ComponentMeshRenderer>()
        ->SetGeometry(GeometryFactory::CreateCylinder());
    core->GetComponent<ComponentMeshRenderer>()->SetMaterial(coreMat);
    core->m_transform.SetScale(XMFLOAT3(0.2f, 3.0f, 0.2f));

    Material* glowMat = new Material();
    glowMat->SetColor(Color::SkyeBlue);

    Entity* glow = m_em->CreateEntity();
    glow->AddComponent<ComponentMeshRenderer>()
        ->SetGeometry(GeometryFactory::CreateCylinder());
    glow->GetComponent<ComponentMeshRenderer>()->SetMaterial(glowMat);
    glow->m_transform.SetScale(XMFLOAT3(0.4f, 2.2f, 0.4f));

    Entity* impact = m_em->CreateEntity();

    auto* impactParticles = impact->AddComponent<ComponentParticleEmiter>();
    impactParticles->SetAllParameters(
        400.f,
        0.3f,
        5.f,
        10.f,
        360.f,
        Color::SkyeBlue,
        XMFLOAT3(0, 1, 0)
    );

    impact->m_transform.SetOffset(XMFLOAT3(0.f, -2.f, 0.f));

    Entity* lightning = m_em->CreateEntity();
    lightning->SetName("Mage_LightningBolt");

    lightning->AddComponent<ComponentSphereCollider>();
    lightning->AddComponent<ComponentCollider>();

    auto* particles = lightning->AddComponent<ComponentParticleEmiter>();
    particles->SetAllParameters(
        300.f,
        0.15f,
        2.f,
        25.f,
        5.f,
        Color::White,
        XMFLOAT3(0, -1, 0)
    );

    lightning->AddChild(core);
    lightning->AddChild(glow);
    lightning->AddChild(impact);
    m_em->RegisterPrefab("Mage_LightningBolt", std::move(Prefab::FromEntity(*lightning)));

    m_em->DestroyEntity(core);
    m_em->DestroyEntity(glow);
    m_em->DestroyEntity(impact);
    m_em->DestroyEntity(lightning);
}

void AppClient::CreatePrefabMageHollowPurple()
{
    Material* mat = new Material();
    mat->SetColor(Color::Magenta);

    Entity* purple = m_em->CreateEntity();
    purple->SetName("Mage_HollowPurple");

    purple->AddComponent<ComponentSphereCollider>();
    purple->AddComponent<ComponentCollider>();

    purple->AddComponent<ComponentMeshRenderer>()
        ->SetGeometry(GeometryFactory::CreateSphere());

    purple->GetComponent<ComponentMeshRenderer>()->SetMaterial(mat);

    purple->m_transform.SetScale(1.5f);

    auto* particles = purple->AddComponent<ComponentParticleEmiter>();

    particles->SetAllParameters(
        400.f,
        1.0f,
        10.f,
        3.f,
        120.f,
        Color::BlueViolet,
        XMFLOAT3(0, 0, 1)
    );

    m_em->RegisterPrefab("Mage_HollowPurple", std::move(Prefab::FromEntity(*purple)));
    m_em->DestroyEntity(purple);
}

void AppClient::RegisterTextures()
{
    TextureRegister();
    SpriteRegister();
    FontRegister();
}

void AppClient::OBJRegister()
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

    loader.Add("WarriorCharacter", "../../res/OBJ/Warrior/Warrior.obj");
    loader.Add("BasicBullet", "../../res/OBJ/Bullets/BasicBullet.obj");

    loader.PreloadAll();
}

void AppClient::TextureRegister()
{
	// Environment
    Texture::RegisterTexture("Mountain",                    "../../res/Textures/Environment/Mountain.png");
    Texture::RegisterTexture("Houses",                      "../../res/Textures/Environment/Houses.png");
    Texture::RegisterTexture("Well",                        "../../res/Textures/Environment/Well.png");
    Texture::RegisterTexture("Trees",                       "../../res/Textures/Environment/Trees.png");
    Texture::RegisterTexture("Portal",                      "../../res/Textures/Environment/Portal.png");
    Texture::RegisterTexture("StatueSelectClass",           "../../res/Textures/Environment/StatueSelectClass.png");
    Texture::RegisterTexture("Moon",                        "../../res/Textures/Environment/Moon.png");
    Texture::RegisterTexture("Wood",                        "../../res/Textures/Environment/TextureForet.png");

    // Archer Weapons                                                         
	Texture::RegisterTexture("CrosBow",                     "../../res/Textures/Archer/CrosBow.jpg");
	Texture::RegisterTexture("FastBow",                     "../../res/Textures/Archer/FastBow.jpg");
	Texture::RegisterTexture("Longbow",                     "../../res/Textures/Archer/Longbow.jpg");
	Texture::RegisterTexture("SpectralBow",                 "../../res/Textures/Archer/SpectralBow.png");
	Texture::RegisterTexture("TempestBow",                  "../../res/Textures/Archer/TempestBow.png");
                                                                              
	// Mage Weapons                                                           
    Texture::RegisterTexture("AzurStaff",                   "../../res/Textures/Mage/AzurStaff.png");
    Texture::RegisterTexture("LusatsGlintstoneStaff",       "../../res/Textures/Mage/LusatsGlintstoneStaff.png");
    Texture::RegisterTexture("MeteorStaff",                 "../../res/Textures/Mage/MeteorStaff.png");
    Texture::RegisterTexture("PrinceOfDeath",               "../../res/Textures/Mage/PrinceOfDeath.png");
    Texture::RegisterTexture("RoyalSpecterOfCaria",         "../../res/Textures/Mage/RoyalSpecterOfCaria.png");
                                                                              
	// Warrior Weapons                                                        
    Texture::RegisterTexture("BerserkerSword",              "../../res/Textures/Warrior/BerserkerSword.png");
    Texture::RegisterTexture("DoobleSword",                 "../../res/Textures/Warrior/DoobleSword.png");
    Texture::RegisterTexture("EarthquakeSword",             "../../res/Textures/Warrior/EarthquakeSword.png");
    Texture::RegisterTexture("ImperialSword",               "../../res/Textures/Warrior/ImperialSword.png");
    Texture::RegisterTexture("LongSword",                   "../../res/Textures/Warrior/LongSword.png");

	//Character
	Texture::RegisterTexture("WarriorCharacter", "../../res/Textures/Warrior/Warrior.png");

	//Enemy
    Texture::RegisterTexture("Capybara", "../../res/Textures/Enemies/Capybara.png");
                                                                              
	// Healer Weapons                                                         
    Texture::RegisterTexture("LifeGrimoire",                "../../res/Textures/Healer/LifeGrimoire.png");
    Texture::RegisterTexture("LightGrimoire",               "../../res/Textures/Healer/LightGrimoire.png");
    Texture::RegisterTexture("ResurectionGrimoire",         "../../res/Textures/Healer/ResurectionGrimoire.png");
    Texture::RegisterTexture("SacredGrimoire",              "../../res/Textures/Healer/SacredGrimoire.png");
    Texture::RegisterTexture("SpritualGrimoire",            "../../res/Textures/Healer/SpritualGrimoire.png");
                                                                              
	// Tank Weapons                                                           
    Texture::RegisterTexture("AssaultHammer",               "../../res/Textures/Tank/AssaultHammer.png");
    Texture::RegisterTexture("HeavyHammer",                 "../../res/Textures/Tank/HeavyHammer.png");
    Texture::RegisterTexture("SacredHammer",                "../../res/Textures/Tank/SacredHammer.png");
    Texture::RegisterTexture("TitanHammer",                 "../../res/Textures/Tank/TitanHammer.png");
    Texture::RegisterTexture("WarHammer",                   "../../res/Textures/Tank/WarHammer.png");

	//Items
    Texture::RegisterTexture("HealthPotion",               "../../res/Textures/Items/HealthPotion.png");
	Texture::RegisterTexture("Chest",                      "../../res/Textures/Items/Chest.png");
}

void AppClient::FontRegister()
{
    FontManager::RegisterFont("Pixel",                      "../../res/Font/Font_PixeArt.png", 8, 15, 300, 160);
}

void AppClient::SpriteRegister()
{
    SpriteManager::RegisterSprite("BackGroundMainMenu",     "../../res/Sprite/UI/BackGroundMenu.png", 124, 67);
    SpriteManager::RegisterSprite("MainMenuButton",         "../../res/Sprite/UI/menu - medium.png", 74, 38);
    SpriteManager::RegisterSprite("CheckBoxUnCheked",       "../../res/Sprite/UI/check_box_unchecked.png", 13, 12);
    SpriteManager::RegisterSprite("CheckBoxCheked",         "../../res/Sprite/UI/check_box_checked.png", 13, 12);
    SpriteManager::RegisterSprite("ButtonOff",              "../../res/Sprite/UI/button_off.png", 17, 18);
    SpriteManager::RegisterSprite("ButtonOn",               "../../res/Sprite/UI/button_on.png", 17, 17);
    SpriteManager::RegisterSprite("Setting",                "../../res/Sprite/UI/cog.png", 16, 16);
    SpriteManager::RegisterSprite("ArrowLeft",              "../../res/Sprite/UI/ArrowLeft.png", 6, 9);
    SpriteManager::RegisterSprite("ArrowRight",             "../../res/Sprite/UI/ArrowRight.png", 6, 9);
    SpriteManager::RegisterSprite("IndicatorFull",          "../../res/Sprite/UI/IndicatorFull.png", 6, 12);
    SpriteManager::RegisterSprite("IndicatorEmpty",         "../../res/Sprite/UI/IndicatorEmpty.png", 6, 12);
    SpriteManager::RegisterSprite("Cross",                  "../../res/Sprite/UI/Cross.png", 15, 15);

    SpriteManager::RegisterSprite("ScrollBar",              "../../res/Sprite/UI/scrollBarH.png", 77, 5);
    SpriteManager::RegisterSprite("PinkButton",             "../../res/Sprite/UI/buttonPinkOn.png", 16, 17);

    SpriteManager::RegisterSprite("ButtonMenuOff",          "../../res/Sprite/UI/Buttons/UI_Flat_Button02a_4.png", 32 , 32 );
    SpriteManager::RegisterSprite("ButtonMenuHover",        "../../res/Sprite/UI/Buttons/UI_Flat_Button02a_3.png", 32 , 32 );
    SpriteManager::RegisterSprite("ButtonMenuOn",           "../../res/Sprite/UI/Buttons/UI_Flat_Button02a_1.png", 32 , 32 );

    SpriteManager::RegisterSprite("cursorEffect",           "../../res/Sprite/Cursor/000_080/main_cursor.png", 1800, 1400, 9, 6);

    SpriteManager::RegisterSprite("Character_Run",          "../../res/Sprite/Character/PNGExports/Run.png", 640, 48, 1, 8);
    SpriteManager::RegisterSprite("Character_MeleAtake",    "../../res/Sprite/Character/PNGExports/LungingStab.png", 1200, 48, 1, 15);
    SpriteManager::RegisterSprite("Character_TakeDamage",   "../../res/Sprite/Character/PNGExports/TakeHit.png", 80, 48);
    SpriteManager::RegisterSprite("Character_Die",          "../../res/Sprite/Character/PNGExports/Die.png", 320, 48);

    SpriteManager::RegisterSprite("Character_Warrior_Weapon_Animation_Attack_Base", "../../res/Sprite/Item/WeaponAnimation.png", 1200, 134, 1, 12, 100, 100);
    SpriteManager::RegisterSprite("HUI_health_bar",         "../../res/Sprite/HUI/health_bar.png", 736, 64, 1, 46);
}