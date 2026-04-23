#pragma once
#include "Scene.h"
#include <mutex>
#include <deque>
#include <vector>
#include <chrono>

class Lobby : public Scene
{
    GameManager* m_gm = nullptr;
    EntityManager* m_em = nullptr;
    SceneManager* m_sm = nullptr;
    LightManager* m_lm = nullptr;

    Player* m_player = nullptr;

    std::vector<XMFLOAT3> m_lastPosition;

    UDPSocket* m_socket;
    uint32_t m_nextInputSeq = 0;
    std::vector<PendingInput> m_pendingInputs;
	std::atomic<bool> m_switchScene{ false };

public:
	Player* GetPlayer() const { return m_player; }
	void SetSwitchScene(bool switchScene) { m_switchScene.store(switchScene); }
public:
    Lobby() = default;
    ~Lobby() override = default;

    void Init() override;
    void Update(const GameTimer& gt) override;
    void FixedUpdate(float dt) override;
    void Draw(const GameTimer& gt) override;

    void NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort) override;
	void NetworkSendPacket(UDPSocket* socket) override;

    std::string GetName() const override { return "HeadlessScene"; }
};