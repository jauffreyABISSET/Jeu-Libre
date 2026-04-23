#pragma once

#include "GameTimer.h"
#include "Network/Type.h"
#include <mutex>

class Scene;
class UDPSocket;

class SceneManager final
{
	std::vector<Scene*> m_scenes;
	std::vector<bool> m_sceneInitialized;
	std::vector<bool> m_sceneActive;

	int m_currentScene;
	int m_previousScene;

    std::vector<std::function<void()>> m_pendingActions;
    std::mutex m_pendingActionsMutex;

    void ProcessPendingActions();

public:
	SceneManager();
	~SceneManager();

	virtual void Init();
	virtual void Update(const GameTimer& gt);
	virtual void Draw(const GameTimer& gt);

	virtual void FixedUpdate(float dt);

	void SwitchScene(int sceneId, bool init, bool stayActive);
	void SetSceneActive(int sceneId, bool active);

	void SetSceneActiveAll(bool active);
	void SetSceneActiveCurrent(bool active);

	Scene* GetCurrentScene() const;
	Scene* GetSceneOfEntity(const Entity* entity) const;

	std::vector<Scene*> GetScenes() const;
	std::vector<Scene*> GetActiveScenes() const;

	void NetworkTick(float dt, UDPSocket* socket);
	void DispatchNetworkPacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort, Scene* targetScene = nullptr);
	void EnqueueAction(std::function<void()> action);

	template<typename T> void AddScene();
	template<typename T> void SwitchScene(bool init = true, bool stayActive = false);
	template<typename T> bool IsCurrentScene();
	template<typename T> T* GetScene();
	template<typename T> bool IsSceneActive();
	template<typename T> void SetSceneActive(bool active);
};

#include "SceneManager.inl"

