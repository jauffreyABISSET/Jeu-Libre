#pragma once
#include "Scene.h"

class UIPlayerInfo : public Scene
{
	GameManager* m_gm = nullptr;
	EntityManager* m_em = nullptr;
	SceneManager* m_sm = nullptr;
	LightManager* m_lm = nullptr;

	std::vector<Entity*> m_scrollText;
	Entity* m_classLabel = nullptr;

	float m_hiddenTopY;
	float m_hiddenBottomY;
	const float m_scrollDelta = 10.f;

	bool once = false;
public:
	UIPlayerInfo();
	~UIPlayerInfo() override = default;

	void Init() override;
	void Update(const GameTimer& gt) override;
	void Draw(const GameTimer& gt) override;

	void NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort) override;
	void NetworkSendPacket(UDPSocket* socket) override;

	void CloseMenu();

	void RefreshTexts();

	std::string GetName() const override { return "UIPlayerInfo"; }

	bool m_wasActive = false;
};

