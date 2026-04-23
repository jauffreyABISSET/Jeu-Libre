#pragma once

#include "AccountManager.h"
#include "PlayerServer.h"

struct Addr { 
	std::string ip;
	u_short port;
	bool logged;
};

struct AddrLocal {
	std::string ip; 
	u_short port;
	bool logged; 
};


struct PInfo {
	uint32_t id;
	Entity* pawnEntity;
	bool logged;
};

struct PPos {
	uint32_t id;
	XMFLOAT3 pos;
	bool valid; 
};

class AppServer : public AppManager
{
	GameManager* m_gm;
	SceneManager* m_sm;

	UDPSocket* m_socket;
	AccountManager m_accountManager;
	std::unordered_map<uint32_t, ServerPlayer> m_players;

	CRITICAL_SECTION m_playersCS;

	std::unordered_map<uint32_t, std::chrono::steady_clock::time_point> m_lastInputTime;
	std::unordered_map<uint32_t, uint32_t> m_lastInputSeq;

	uint32_t m_id = 1;
	int16_t m_listenPort = 0;

	static AppServer* s_instance;
public:
	static AppServer* Get() { return s_instance; }
	AppServer();
	~AppServer();

	void Init() override;
	void Update(const GameTimer& gt) override;
	void FixedUpdate(float dt) override;
	void PreloadOBJ();

	void StartReceiveThread();
	DWORD __stdcall ReceiveThread(LPVOID lpParameter);
	void ReceivePackets();

	void DoLogin(Bousk::SerializerNetwork::DeserializerNetwork deserializer, std::string ip, u_short port, int bytes_received);
	void SendSnapshot();
	void UpdateWorld(float dt);
	void BroadcastEnemySpawn(NetMsg scene, uint32_t netId, EnemyType type, const XMFLOAT3& pos, const XMFLOAT4& quat);
	void BroadcastItem(NetMsg scene, ItemType itemType, const XMFLOAT3& pos);
	void BroadcastGenerationMap(NetMsg scene, const std::vector<RoomNetData>& rooms);
	void BroadcastProjectileSpawn(NetMsg scene, uint32_t netId, BulletType bulletType, const XMFLOAT3& pos, const XMFLOAT4& quat);
	void eBroadcastDestroyNetEntity(uint32_t netId);

	uint32_t RegisterNetEntity(Entity* e);
	uint32_t GetNetEntityId(Entity* e) const;
	void UnregisterNetEntity(uint32_t netId);

	const std::unordered_map<uint32_t, ServerPlayer>& GetPlayers() const { return m_players; }
	std::vector<Entity*> GetPlayerEntities();

	bool IsAllPlayerAlive() const;
	bool IsAllPlayerDead() const;

	void BroadcastRoomCleared(NetMsg scene, const XMFLOAT3& center);

	UDPSocket* GetSocket() { return m_socket; }

private:
	uint32_t m_nextNetEntityId = 10000;
	std::unordered_map<uint32_t, Entity*> m_netEntities;
	mutable CRITICAL_SECTION m_netEntitiesCS;
};
