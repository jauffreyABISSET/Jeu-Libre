#pragma once

#include "GameTimer.h"

class Entity;
class Prefab;
class UDPSocket;

class Scene {
public:
    Scene() = default;
    virtual ~Scene() = default;
    virtual void Init() = 0;
    virtual void Update(const GameTimer& gt) = 0;
    virtual void Draw(const GameTimer& gt) = 0;

    virtual void FixedUpdate(float dt) { (void)dt; }
    virtual void NetworkUpdate(float dt) { (void)dt; }
    virtual void NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort) { (void)data; (void)size; (void)senderId; (void)senderPort; }
    virtual void NetworkSendPacket(UDPSocket* socket) { (void)socket; }

    void SetStateEntities(bool active);

    Entity* CreateEntity();
    void DestroyEntity(Entity* e);

    Entity* CreatePrefab(const std::string& prefabName, XMFLOAT3 pos = { 0,0,0 }, XMFLOAT4 quat = { 0,0,0,1 });

	Entity* CreateOBJ(const std::string name, const std::string textureName = "", std::string ingnorePart = "");

    std::vector<Entity*> CreatePrefabs(const std::string& prefabName, XMFLOAT3 pos = { 0,0,0 }, XMFLOAT4 quat = { 0,0,0,1 }, bool returnAll = true);
    Entity* CreatePrefab(Prefab& prefab, XMFLOAT3 pos = { 0,0,0 }, XMFLOAT4 quat = { 0,0,0,1 });

    std::vector<Entity*> CreatePrefabGroup(const std::string& groupName);

    std::vector<Entity*> GetEntitiesOfThisScene();
    std::unordered_map<std::string, const Prefab*> GetPrefabsOfThisScene() const;

    void RegisterPrefabGroup(const std::string& name, const std::vector<const Prefab*>& prefabs);

    const Prefab* GetPrefab(const std::string& name) const;
    Prefab* GetPrefab(const std::string& name);

    bool prefabExist(const std::string& name) const;

    virtual std::string GetName() const = 0;

    void RegisterEntity(Entity* e);
    void UnregisterEntity(Entity* e);
    void MarkEntityToDestroy(Entity* e);
    void CleanupDestroyedEntities();

private:
    void RegisterPrefab(const std::string& name, const Prefab* prefab);

protected:

    std::vector<Entity*> m_entities;
    std::unordered_map<std::string, const Prefab*> m_prefabs;
    std::unordered_map<std::string, std::vector<const Prefab*>> m_prefabGroups;
    // File d'entités à détruire en fin de frame
    std::vector<Entity*> m_entitiesToDestroy;
};
