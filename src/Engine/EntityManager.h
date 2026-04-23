#pragma once

#include <memory>
#include <vector>
#include <unordered_map>
#include <string>

class Entity;
class Prefab;

class EntityManager final
{
    std::vector<std::unique_ptr<Entity>> m_entities;
    std::vector<Entity*> m_entityPtrs;

    std::unordered_map<std::string, std::vector<Prefab>> m_prefabs;

    int m_nbId;

public:
    EntityManager();
    ~EntityManager();

    Entity* CreateEntity();
    void DestroyEntity(Entity* e);
    void DestroyAll();

    const std::vector<Entity*>& GetEntities() const;
    const std::unordered_map<std::string, std::vector<Prefab>>& GetPrefabs() const;
    const std::string GetEntityNameByID(int id) const;
    Entity* GetEntityByName(const std::string& name);
    const Entity* GetEntityByName(const std::string& name) const;
    const Entity* GetEntityByID(int id) const;

    template <typename COMPONENT>
    const std::vector<Entity*>GetEntitiesWithComponent() const;

    Entity* CreatePrefab(Prefab& prefab, XMFLOAT3 pos = { 0,0,0 }, XMFLOAT4 quat = { 0,0,0,1 });
    Entity* CreatePrefab(const std::string& prefabName, XMFLOAT3 pos, XMFLOAT4 quat = { 0,0,0,1 });

    void RegisterPrefab(const std::string& name, Prefab prefab);
    void RegisterPrefab(const std::string& name, std::vector<Prefab> prefabs);

    void UnregisterPrefab(const std::string& name);
};

