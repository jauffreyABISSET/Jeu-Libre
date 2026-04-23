#pragma once

#include "Engine/Scene.h"
#include <string>
#include <unordered_map>
#include <chrono>

class Lobby : public Scene {

    std::unordered_map<uint32_t, ServerPlayer*> m_players;
    std::unordered_map<uint32_t, std::chrono::steady_clock::time_point> m_lastInputTime;

public:
    Lobby() = default;
    ~Lobby() override = default;

    void Init() override;
    void Update(const GameTimer& gt) override;
    void Draw(const GameTimer& gt) override;

    void AddPlayerReference(ServerPlayer* player);

    void NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort) override;
    void NetworkSendPacket(UDPSocket* socket) override;

    std::string GetName() const override { return "HeadlessScene"; }
};