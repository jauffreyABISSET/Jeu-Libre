#pragma once
#include "Scene.h"

class UIStartRun : public Scene
{
	GameManager* m_gm = nullptr;
	EntityManager* m_em = nullptr;
	SceneManager* m_sm = nullptr;
	LightManager* m_lm = nullptr;

	Entity* m_infoText = nullptr;
	Entity* m_errorMessage = nullptr;

	std::vector<Entity*> m_dificultyIndicators;

	std::atomic<int> m_difficulty{ 0 };
	std::atomic<bool> m_startRun{ false };
public:
	UIStartRun() = default;
	~UIStartRun() override = default;

	void Init() override;
	void Update(const GameTimer& gt) override;
	void Draw(const GameTimer& gt) override;

	void StartRun();
	void PrintPlayerInfo();
	void SkillTree();
	void CloseMenu();

	void IncreaseDifficulty();
	void DecreaseDifficulty();
	void SetDifficulty(int difficulty);

	void NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort) override;
	void NetworkSendPacket(UDPSocket* socket) override;

	std::string GetName() const override { return "UIStartRun"; }
};

