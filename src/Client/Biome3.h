#pragma once

#include "Scene.h"

struct NetEntityCmd
{
    uint32_t netId = 0;
    EnemyType type = EnemyType::NONE;
	BulletType bulletType = BulletType::NONE;
    XMFLOAT3 pos{ 0.f, 0.f, 0.f };
    XMFLOAT4 quat{ 0.f, 0.f, 0.f, 1.f };
    bool spawn = false;
};

class Biome3 : public Scene
{
public:
    Biome3() = default;
    ~Biome3() override = default;

    void Init() override;
    void Update(const GameTimer& gt) override;
    void Draw(const GameTimer& gt) override;

    void NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort) override;
    void NetworkSendPacket(UDPSocket* socket) override;

    std::string GetName() const override { return "Biome3"; }

private:
    struct NetworkState
    {
        Entity* ent = nullptr;
        BulletType bulletType = BulletType::NONE;
        XMFLOAT3 prevPos{ 0.f,0.f,0.f };
        XMFLOAT3 lastPos{ 0.f,0.f,0.f };
        XMFLOAT4 lastQuat{ 0.f,0.f,0.f,1.f };
        std::chrono::steady_clock::time_point prevTime;
        std::chrono::steady_clock::time_point lastTime;
        bool initialized = false;
    };

    GameManager* m_gm = nullptr;
    EntityManager* m_em = nullptr;
    SceneManager* m_sm = nullptr;
    LightManager* m_lm = nullptr;

    Player* m_player = nullptr;

    std::unordered_map<uint32_t, Entity*> m_networkEntities;
    std::unordered_map<uint32_t, NetworkState> m_networkStates;

    std::mutex m_netCmdsMutex;
    std::unordered_map<uint32_t, NetEntityCmd> m_pendingCmds;

    std::mutex m_itemMutex;
    std::unordered_map<ItemType, XMFLOAT3> m_pendingItems;

    std::mutex m_pendingSpawnsMutex;
    std::vector<RoomNetData> m_pendingSpawns;

    bool m_pendingGPUInit = false;
};

