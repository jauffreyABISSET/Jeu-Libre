#pragma once

#include <unordered_map>
#include <cstdint>
#include "NetWork/EnumNetProtocol.h"

struct PendingInput {
	uint32_t seq;
	std::vector<PlayerState> state;
	XMFLOAT4 quat;
};

class AppClient : public AppManager
{
	GameManager* m_gm;
	EntityManager* m_em;
	SceneManager* m_sm;

	std::atomic<int> m_id{ 0 };
	UDPSocket* m_socket;

	std::unordered_map<uint32_t, Player*> m_players;
	std::atomic<Player*> m_localPlayer = nullptr;

    uint32_t m_nextInputSeq = 0;
    std::vector<PendingInput> m_pendingInputs;
	CRITICAL_SECTION m_pendingInputsCS;

	std::vector<PlayerState> m_lastState = {};
    std::chrono::steady_clock::time_point m_lastSend = std::chrono::steady_clock::time_point{};

	bool m_initialized = false;
private:
	void StartReceiveThread();
	static DWORD WINAPI ReceiveThread(LPVOID lpParameter);
	void ReceivePackets();

public:
	void SetOnlineInfos(int id, UDPSocket* socket);
	void SendInputs(std::vector<PlayerState> state, XMFLOAT4 camQuat);

public:
	AppClient();
	~AppClient();

	static AppClient* GetAppClient();

	void Init() override;
	bool IsInitialized() const { return m_initialized; }
	void Update(const GameTimer& gt) override;

	UDPSocket* GetSocket() { return m_socket; }
	int GetID() const { return m_id.load(); }

	void SetLocalPlayer(Player* player) { m_localPlayer.store(player); }
	Player* GetLocalPlayer() { return m_localPlayer; }
	std::unordered_map<uint32_t, Player*>& GetPlayers() { return m_players; }
	const std::unordered_map<uint32_t, Player*>& GetPlayers() const { return m_players; }

	void CreatePrefabs();

	void CreatePrefabPlayer();
	void CreatePrefabStreetLamp();
	void CreatePrefabStreetLight();
	void CreatePrefabSpotLight();
	void CreatePrefabStaff();

	void CreatePrefabBullet();
	void CreatePrefabRoomTest();
	void CreatePrefabEnemy();

	void CreatePrefabMageIgnis();
	void CreatePrefabMageLightning();
	void CreatePrefabMageHollowPurple();

	void RegisterTextures();

	void OBJRegister();

	void TextureRegister();
	void SpriteRegister();
	void FontRegister();

	void SendNetMsg(NetMsg type, const std::string& payload, uint32_t id = 0);
	void SendNetMsg(NetMsg type1, NetMsg type2, const std::string& payload, uint32_t id = 0);
	void SendStats();
	// Envoi d'un buffer déjà sérialisé (utilisé par Biome1 pour envoyer des paquets construits via SerializerNetwork)
	void SendSerialized(const Bousk::SerializerNetwork::SerializerNetwork& s);
private:
	void ProcessSnapshot(const Bousk::uint8* data, size_t size);

private:

    static AppClient* s_instance;
public:
};

