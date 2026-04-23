#pragma once
#include "Scene.h"

class LogInScene : public Scene
{
	std::vector<Entity*> m_buttons;
	Entity* m_errorMessage = nullptr;

public:
	LogInScene();
	~LogInScene() = default;

	void Init() override;
	void Update(const GameTimer& gt) override;
	void Draw(const GameTimer& gt) override;

	void NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort) override;
	void NetworkSendPacket(UDPSocket* socket) override;

	void EnterUserName(Entity* e);
	void EnterPassword(Entity* e);
	void LogIn();
	void Register();
	void Exit();

	std::string GetName() const override { return "LogInScene"; }
	std::string GetPlayerName() const { return m_userName; }
private:
	// UI
	std::string m_userName;
	std::string m_password;
	int m_id = 0;
	UDPSocket* m_socket = nullptr;

	std::atomic<bool> m_tryRegister{ false };
	std::atomic<bool> m_tryLogIn{ false };
	std::atomic<bool> m_waitingResponse{ false };
	std::atomic<int> m_responseCode{ 0 };
	std::atomic<uint32_t> m_responseId{ 0 };
};