#pragma once
#include "Scene.h"

struct CostButton
{
	Entity* button = nullptr;
	int landing = 0;
	int layer = 0;
	int cost = 1;
	bool unlocked = false;
};

class UISkillTree : public Scene 
{
	GameManager* m_gm = nullptr;
	EntityManager* m_em = nullptr;
	SceneManager* m_sm = nullptr;
	LightManager* m_lm = nullptr;

	std::vector<Entity*> m_buttons;
	Entity* m_description;
	Entity* m_cost;

	float m_hiddenTopY;
	float m_hiddenBottomY;
	const float m_scrollDelta = 10.f;

	ScriptStats* m_stats;
	PlayerClass m_playerClass;

	int m_PointsToSpend = 0;
	int m_pointsSpent = 0;

	std::vector<CostButton> m_costButtons;
	std::vector<std::string> m_labelNames;
	Entity* m_pointsText = nullptr;
	Entity* m_classLabel = nullptr;

public:
	UISkillTree() = default;
	~UISkillTree() = default;

	void Init() override;
	void Update(const GameTimer& gt) override;
	void Draw(const GameTimer& gt) override;

	void NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort) override;
	void NetworkSendPacket(UDPSocket* socket) override;

	std::string GetName() const override { return "UISkillTree"; }

	void ApplyStatsToPlayer(int idx, Entity* button);
	void SetDescription(int idx, Entity* button);
	void CloseMenu();
	void RefreshButtonStates();
	void RefreshForClass(PlayerClass cls);
};

