#pragma once
#include "Engine/Scene.h"
#include <mutex>

class Biome3 : public Scene
{

    std::unordered_map<uint32_t, std::chrono::steady_clock::time_point> m_lastInputTime;
	Entity* m_map = nullptr;

public:
    Biome3() = default;
    ~Biome3() override = default;

    void Init() override;
    void Update(const GameTimer& gt) override;
    void Draw(const GameTimer& gt) override;

    void AddPlayerReference(ServerPlayer* player);

    void NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort) override;
    void NetworkSendPacket(UDPSocket* socket) override;

	void StartGeneration();
    std::string GetName() const override { return "Biome3"; }

    std::unordered_map<uint32_t, ServerPlayer*> m_players;

private:
    std::mutex m_spawnMutex;
    std::vector<XMFLOAT3> m_pendingSpawns;
};

