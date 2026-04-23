#include "pch.h"
#include "Biome1.h"
#include "AppServer.h"

void Biome1::Init()
{
    AppServer* app = AppManager::GetApp()->GetAppInstance<AppServer>();

    auto& loader = NetWork::LoadOBJ::Get();

    loader.Add("BasicRoomBiome1", "../../res/OBJ/Foret/SceneForetBasic.obj");
    loader.Add("Capybara", "../../res/OBJ/Enemies/Capybara.obj");

    loader.PreloadAll();
}

void Biome1::StartGeneration()
{
    if (m_map) return;

    m_map = CreateEntity();
    ScriptBiomeGenerator* scrBiome = m_map->AddScript<ScriptBiomeGenerator>();

    scrBiome->SetGridSize(20, 20);
    scrBiome->SetTotalRooms(2);

    scrBiome->SetPathBasicForRoom("BasicRoomBiome1", "../../res/OBJ/Foret/SceneForetBasic.obj");
    scrBiome->SetPathBossForRoom("BossRoomBiome1", "../../res/OBJ/Foret/SceneForetBoss2.obj");

    const int distanceBetweenRoom = 55;
    scrBiome->GenerateBiome(distanceBetweenRoom);

    scrBiome->SendMap(NetMsg::Biome1);
}

void Biome1::Update(const GameTimer& gt)
{
    std::vector<XMFLOAT3> localSpawns;
    {
        std::lock_guard<std::mutex> lk(m_spawnMutex);
        localSpawns.swap(m_pendingSpawns);
    }

    for (const auto& pos : localSpawns)
    {
        Entity* e = EnemyFactory::SpawnCapybara(this, pos);

        uint32_t netId = AppServer::Get()->RegisterNetEntity(e);
        AppServer::Get()->BroadcastEnemySpawn(NetMsg::Biome1, netId, EnemyType::CAPYBARA, pos, e->m_transform.GetQuat());
    }
}

void Biome1::Draw(const GameTimer& gt)
{

}

void Biome1::AddPlayerReference(ServerPlayer* player)
{
    if (!player) return;
    m_players.emplace(player->id, player);
    m_lastInputTime[player->id] = std::chrono::steady_clock::now();
}

void Biome1::NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort)
{
    if (!data || size == 0) return;

    static std::unordered_map<uint32_t, uint32_t> s_lastInputSeq;

    Bousk::SerializerNetwork::DeserializerNetwork d(data, size);

    Bousk::uint8 rawType;
    if (!d.read(rawType)) {
        return;
    }

    NetMsg type = static_cast<NetMsg>(rawType);

    if (type == NetMsg::Input)
    {
        uint32 id = 0;
        uint32 seq = 0;
        std::string rawStateStr;
        XMFLOAT4 quat = XMFLOAT4(0.f, 0.f, 0.f, 1.f);

        if (!d.read(id)) return;
        if (!d.read(seq)) return;
        if (!d.read(rawStateStr)) return;
        if (!d.read(quat)) return;

        std::vector<uint8> rawState(rawStateStr.begin(), rawStateStr.end());

        auto itSeq = s_lastInputSeq.find(id);
        if (itSeq != s_lastInputSeq.end() && seq <= itSeq->second) {
            return;
        }

        s_lastInputSeq[id] = seq;

        auto itPlayer = m_players.find(id);
        if (itPlayer == m_players.end()) { return; }

        if (rawState.empty()) return;

        std::vector<PlayerState> state;
        state.reserve(rawState.size());

        for (size_t i = 0; i < rawState.size(); ++i)
        {
            Bousk::uint8 b = rawState[i];
            PlayerState ps = static_cast<PlayerState>(b);

            state.push_back(ps);
        }

        m_lastInputTime[id] = std::chrono::steady_clock::now();

        auto it = m_players.find(id);
        if (it != m_players.end())
        {
            it->second->lastInput = state;
            it->second->pawn->GetEntity()->GetScript<scriptApplyInput>()->ApplyInput(state, quat);
        }
        state.clear();
    }
}

void Biome1::NetworkSendPacket(UDPSocket* socket)
{

}
