#include "pch.h"
#include "GameManager.h"
#include "AppManager.h"
#include "SceneManager.h"
#include "EntityManager.h"

#include <thread>
#include <chrono>

GameManager* GameManager::s_pInstance = nullptr;

GameManager* GameManager::GetInstance()
{
    if (s_pInstance == nullptr) {
        s_pInstance = new GameManager();
    }
    return s_pInstance;
}

GameManager::GameManager()
    : m_pEntityManager(new EntityManager())
    , m_pSceneManager(new SceneManager())
    , m_pAppManager(nullptr)
    , m_pWindow(nullptr)
    , m_isRunning(true)
    , m_pRenderSystem(nullptr)
    , m_interpolationAlpha(0.0f)
{
}

GameManager::~GameManager()
{
    if (this->m_pRenderSystem) {
        this->m_pRenderSystem = nullptr;
    }

    if (m_pAppManager) {
        m_pAppManager->Destroy();
        m_pAppManager = nullptr;
    }

    m_stateMachineList.clear();

    if (m_pEntityManager) {
        m_pEntityManager->DestroyAll();
    }

    if (m_pSceneManager) {
        delete m_pSceneManager;
        m_pSceneManager = nullptr;
    }

    if (m_pEntityManager) {
        delete m_pEntityManager;
        m_pEntityManager = nullptr;
    }

    if (m_pWindow) {
        delete m_pWindow;
        m_pWindow = nullptr;
    }

    m_isRunning = false;
}

static XMFLOAT2 GetClientCenter(HWND hwnd)
{
    RECT rc;
    GetClientRect(hwnd, &rc);
    float w = static_cast<float>(rc.right - rc.left);
    float h = static_cast<float>(rc.bottom - rc.top);
    return XMFLOAT2(w * 0.5f, h * 0.5f);
}

void GameManager::Init(HINSTANCE hinstance, bool createWindow, int width, int height)
{
    if (createWindow)
    {
        m_pWindow = new Window();
        m_pWindow->Init(hinstance, L"Summit of The Divine", width, height);
    }

    m_pAppManager = AppManager::GetApp();
    m_pLightManager = LightManager::GetLM();
	m_pParticleManager = ParticleManager::GetPM();

    if (m_pAppManager)
    {
        m_pAppManager->Initialize(m_pWindow);
    }

    m_pRenderSystem = &RenderSystem::Get();

    if (m_pSceneManager)
    {
        m_pSceneManager->Init();
    }

    if (m_pLightManager)
    {
        if (m_pRenderSystem && m_pRenderSystem->GetDevice())
            m_pLightManager->CreateBuffer(m_pRenderSystem->GetDevice());
    }

    if (m_pParticleManager)
    {
        if (m_pRenderSystem && m_pRenderSystem->GetDevice())
            m_pParticleManager->Initialize(1000000);
	}

    if(createWindow)
        m_pAppManager->OnResize();

    if (m_pWindow) {
        InputSystem::SetWindowHandle(m_pWindow->GetHandle());
    }
}

GameTimer& GameManager::GetDeltaTime() {
	return m_deltaTime;
}

void GameManager::Run()
{
    if (s_pInstance == nullptr) return;

	m_deltaTime = GameTimer();
	m_deltaTime.Reset();

    MSG msg = {};

    // Fixed timestep and network timestep configuration
	constexpr float kFixedDt = 1.0f / 60.0f;    // 60 Hz FixedUpdate
    constexpr float kNetworkDt = 1.0f / 20.0f;  // 20 Hz network

    float accumulator = 0.0f;
    float networkAccumulator = 0.0f;

    while (m_isRunning)
    {
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);

            if (msg.message == WM_QUIT)
            {
                m_isRunning = false;
                break;
            }
        }

        if (!m_isRunning)
            break;

        m_deltaTime.Tick();
        float frameDt = m_deltaTime.DeltaTime();

        if (frameDt < 0.0f) frameDt = 0.0f;
        if (frameDt > 0.25f) frameDt = 0.25f;

        accumulator += frameDt;
        networkAccumulator += frameDt;

        InputSystem::HandleInputs();

        while (accumulator >= kFixedDt)
        {
            if (m_pAppManager)
                m_pAppManager->FixedUpdate(kFixedDt);

            if (m_pSceneManager)
                m_pSceneManager->FixedUpdate(kFixedDt);

            for (auto& [entity, sm] : m_stateMachineList)
            {
                if(sm->GetOwner()->IsActive())
                {
                    sm->Update(kFixedDt);
                }
            }

            accumulator -= kFixedDt;
        }

        m_interpolationAlpha = accumulator / kFixedDt;
        if (m_interpolationAlpha < 0.0f) m_interpolationAlpha = 0.0f;
        if (m_interpolationAlpha > 1.0f) m_interpolationAlpha = 1.0f;

        while (networkAccumulator >= kNetworkDt)
        {
            if (m_pAppManager)
                m_pAppManager->NetworkUpdate(kNetworkDt);

            networkAccumulator -= kNetworkDt;
        }

        if (m_pAppManager)
        {
            m_pAppManager->Update(m_deltaTime);
        }

        if (m_pSceneManager)
        {
            m_pSceneManager->Update(m_deltaTime);

            if (!m_pWindow) continue;

            if (m_pLightManager) {
                m_pLightManager->UpdateLightCB();
            }

            m_pSceneManager->Draw(m_deltaTime);
        }
    }
}

void GameManager::Destroy()
{
    delete s_pInstance;
    s_pInstance = nullptr;
}

Window* GameManager::GetWindow()
{
    return m_pWindow;
}

RenderSystem& GameManager::GetRenderSystem()
{
	return *m_pRenderSystem;
}

AppManager& GameManager::GetAppManager()
{
    return *m_pAppManager;
}

EntityManager& GameManager::GetEntityManager()
{
    return *m_pEntityManager;
}

LightManager& GameManager::GetLightManager()
{
	return *m_pLightManager;
}

SceneManager& GameManager::GetSceneManager()
{
    return *m_pSceneManager;
}

StateMachine* GameManager::CreateStateMachine(Entity* owner)
{
    if (m_stateMachineList.contains(owner))
        return m_stateMachineList[owner].get();

    auto sm = std::make_unique<StateMachine>(owner);
    StateMachine* ptr = sm.get();

    m_stateMachineList[owner] = std::move(sm);

    return ptr;
}

void GameManager::SetWindow(Window* window)
{
    m_pWindow = window;
}

void GameManager::SetAppManager(AppManager* appManager)
{
    m_pAppManager = appManager;
}

void ComponentMeshRenderer::SetVisible(bool visible)
{
    m_visible = visible;
}

bool ComponentMeshRenderer::IsVisible() const
{
    return m_visible;
}