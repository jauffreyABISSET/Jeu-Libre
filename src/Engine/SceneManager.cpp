#include "pch.h"
#include "SceneManager.h"
#include <algorithm>

SceneManager::SceneManager()
{
    m_currentScene = 0;
    m_previousScene = -1;
}

SceneManager::~SceneManager()
{
    for (Scene* s : m_scenes) {
        delete s;
    }
    m_scenes.clear();
    m_sceneInitialized.clear();
    m_sceneActive.clear();
}

void SceneManager::Init()
{
    if (m_currentScene < 0 || static_cast<size_t>(m_currentScene) >= m_scenes.size())
        return;

    if (m_sceneInitialized[m_currentScene] == false)
    {
        if (m_scenes[m_currentScene])
            m_scenes[m_currentScene]->Init();

        m_sceneInitialized[m_currentScene] = true;
        m_sceneActive[m_currentScene] = true;
    }
}

void SceneManager::Update(const GameTimer& gt)
{
    if (m_sceneActive.empty())
        return;

    ProcessPendingActions();

    float dt = gt.DeltaTime();

    if (m_sceneInitialized[m_currentScene] == false)
        Init();

    for (size_t i = 0; i < m_scenes.size(); ++i)
    {
        if (!m_sceneActive[i]) continue;

        if (m_sceneActive[i] && m_scenes[i])
            m_scenes[i]->Update(gt);

        auto entities = m_scenes[i]->GetEntitiesOfThisScene();

        for (Entity* e : entities)
        {
            if (!e || !e->IsActive()) continue;

            e->UpdateComponents(dt);
            e->UpdateScripts(dt);
        }

        if (m_scenes[i])
            m_scenes[i]->CleanupDestroyedEntities();
    }
}

void SceneManager::FixedUpdate(float dt)
{
    if (m_sceneActive.empty())
        return;

    // Exécuter ici les actions postées par d'autres threads
    ProcessPendingActions();

    for (size_t i = 0; i < m_scenes.size(); ++i)
    {
        if (!m_sceneActive[i]) continue;

        if (m_sceneActive[i] && m_scenes[i])
            m_scenes[i]->FixedUpdate(dt);

        auto entities = m_scenes[i]->GetEntitiesOfThisScene();

        for (Entity* e : entities)
        {
            if (!e || !e->IsActive()) continue;

            e->FixedUpdateScripts(dt);
            e->FixedUpdateComponents(dt);
        }

        if (m_scenes[i])
            m_scenes[i]->CleanupDestroyedEntities();
    }
}

void SceneManager::Draw(const GameTimer& gt)
{
    if (m_sceneActive.empty())
        return;

    if (m_sceneInitialized[m_currentScene] == false)
        Init();

    std::vector<Scene*> activeScenes;
    for (size_t i = 0; i < m_scenes.size(); ++i)
    {
        if (!m_sceneActive[i]) continue;
        if (m_scenes[i]) activeScenes.push_back(m_scenes[i]);
    }

    if (activeScenes.empty())
        return;

    RenderSystem& rs = RenderSystem::Get();

    for (Scene* s : activeScenes)
        rs.SetRenderSceneFilter(s);

    rs.DrawCommon();

    for (Scene* s : activeScenes)
    {
        if (s)
            s->Draw(gt);
    }

    rs.EndCommonDraw();
    rs.ClearRenderSceneFilter();
}

void SceneManager::SwitchScene(int sceneId, bool init, bool stayActive)
{
    if (sceneId < 0 || sceneId >= static_cast<int>(m_scenes.size()))
        return;

    if (!stayActive)
        SetSceneActive(m_currentScene, false);

    m_previousScene = m_currentScene;
    m_currentScene = sceneId;

    if (init)
    {
        if (!m_sceneInitialized[static_cast<size_t>(m_currentScene)])
        {
            if (m_scenes[m_currentScene])
            {
                m_scenes[m_currentScene]->Init();
                m_sceneInitialized[static_cast<size_t>(m_currentScene)] = true;
            }
        }
    }
    SetSceneActive(m_currentScene, true);
}

void SceneManager::SetSceneActive(int sceneId, bool active)
{
    if (sceneId < 0 || sceneId >= static_cast<int>(m_scenes.size()))
        return;

    m_sceneActive[sceneId] = active;

    if (active && !m_sceneInitialized[sceneId]) {
        Scene* sInit = m_scenes[sceneId];
        if (sInit) {
            sInit->Init();
            m_sceneInitialized[sceneId] = true;
        }
    }

    Scene* s = m_scenes[sceneId];
    if (s) {
        if (active)
            s->SetStateEntities(true);
        else
            s->SetStateEntities(false);
    }
}

void SceneManager::SetSceneActiveAll(bool active)
{
    for (size_t i = 0; i < m_sceneActive.size(); ++i)
        m_sceneActive[i] = active;
}

void SceneManager::SetSceneActiveCurrent(bool active)
{
    if (m_currentScene < 0 || static_cast<size_t>(m_currentScene) >= m_scenes.size())
        return;

    SetSceneActive(m_currentScene, active);
}

Scene* SceneManager::GetCurrentScene() const
{
    return m_scenes[m_currentScene];
}

Scene* SceneManager::GetSceneOfEntity(const Entity* entity) const
{
    for (Scene* scene : m_scenes)
    {
        if (!scene) continue;
        const auto& entities = scene->GetEntitiesOfThisScene();
        for (const Entity* e : entities)
        {
            if (e == entity)
                return scene;
        }
    }
    return nullptr;
}

std::vector<Scene*> SceneManager::GetScenes() const
{
    return m_scenes;
}

std::vector<Scene*> SceneManager::GetActiveScenes() const
{
    std::vector<Scene*> activeScenes;

    for (size_t i = 0; i < m_scenes.size(); ++i)
        if (m_sceneActive[i])
            activeScenes.push_back(m_scenes[i]);
    return activeScenes;
}

void SceneManager::NetworkTick(float dt, UDPSocket* socket)
{
    if (m_sceneActive.empty()) return;

    for (size_t i = 0; i < m_scenes.size(); ++i)
    {
        if (!m_sceneActive[i] || !m_scenes[i]) continue;

        m_scenes[i]->NetworkUpdate(dt);
        if (socket)
            m_scenes[i]->NetworkSendPacket(socket);
    }
}

void SceneManager::DispatchNetworkPacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort, Scene* targetScene)
{
    if (m_sceneActive.empty()) return;

    if (targetScene)
    {
        auto it = std::find(m_scenes.begin(), m_scenes.end(), targetScene);
        if (it != m_scenes.end())
        {
            size_t idx = std::distance(m_scenes.begin(), it);
            if (idx < m_sceneActive.size() && m_sceneActive[idx])
            {
                targetScene->NetworkReceivePacket(data, size, senderId, senderPort);
            }
        }
        return;
    }

    for (size_t i = 0; i < m_scenes.size(); ++i)
    {
        if (!m_sceneActive[i] || !m_scenes[i]) continue;

        m_scenes[i]->NetworkReceivePacket(data, size, senderId, senderPort);
    }
}

void SceneManager::EnqueueAction(std::function<void()> action)
{
    if (!action) return;
    std::lock_guard<std::mutex> lk(m_pendingActionsMutex);
    m_pendingActions.push_back(std::move(action));
}

void SceneManager::ProcessPendingActions()
{
    std::vector<std::function<void()>> actions;
    {
        std::lock_guard<std::mutex> lk(m_pendingActionsMutex);
        if (m_pendingActions.empty()) return;
        actions.swap(m_pendingActions);
    }

    for (auto& a : actions)
    {
        try {
            if (a) a();
        }
        catch (const std::exception& e) {
            std::cerr << "[SceneManager] Exception in pending action: " << e.what() << "\n";
        }
        catch (...) {
            std::cerr << "[SceneManager] Unknown exception in pending action\n";
        }
    }
}