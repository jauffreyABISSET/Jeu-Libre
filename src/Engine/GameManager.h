#pragma once
#include <windows.h>
#include "EntityManager.h"

#include "SceneManager.h"
#include "AppManager.h"
#include "StateMachine.h"
#include "Render/LightManager.h"

class Window;
class RenderSystem;
class EntityManager;
class SceneManager;
class AppManager;
class LightManager;
class StateMachine;
class ParticleManager;

class GameManager final
{
    static GameManager* s_pInstance;

    Window* m_pWindow = nullptr;
    RenderSystem* m_pRenderSystem = nullptr;

    EntityManager* m_pEntityManager = nullptr;
    SceneManager* m_pSceneManager = nullptr;
    AppManager* m_pAppManager = nullptr;
	LightManager* m_pLightManager = nullptr;
	ParticleManager* m_pParticleManager = nullptr;

    bool m_isRunning = false;

	GameTimer m_deltaTime;

    std::unordered_map<Entity*, std::unique_ptr<StateMachine>> m_stateMachineList;

    float m_interpolationAlpha = 0.0f;

private:
    GameManager();
    ~GameManager();
public:
    static GameManager* GetInstance();

	void Init(HINSTANCE hinstance, bool createWindow = true, int width = 1280, int height = 720);
    void Run();
    void Destroy();

    StateMachine* CreateStateMachine(Entity* p_owner);

    Window* GetWindow();
	RenderSystem& GetRenderSystem();
    AppManager& GetAppManager();
    EntityManager& GetEntityManager();
    SceneManager& GetSceneManager();
	LightManager& GetLightManager();
    GameTimer& GetDeltaTime();

    void SetWindow(Window* window);
    void SetAppManager(AppManager* appManager);

    float GetInterpolationAlpha() const { return m_interpolationAlpha; }
};