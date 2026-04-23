#include "pch.h"
#include "EntityManager.h"
#include "Prefab.h"
#include "Entity.h"
#include <algorithm>

EntityManager::EntityManager()
{
    m_nbId = 0;
}

EntityManager::~EntityManager()
{
    // unique_ptr will delete entities automatically
    m_entities.clear();
    m_entityPtrs.clear();
}

void EntityManager::DestroyEntity(Entity* e)
{
    if (!e) return;
    for (auto it = m_entities.begin(); it != m_entities.end(); ++it) {
        if (it->get() == e) {
            auto vpIt = std::find(m_entityPtrs.begin(), m_entityPtrs.end(), e);
            if (vpIt != m_entityPtrs.end())
                m_entityPtrs.erase(vpIt);

            m_entities.erase(it);
            return;
        }
    }
}

Entity* EntityManager::CreateEntity()
{
    auto e = std::make_unique<Entity>(m_nbId);
    Entity* raw = e.get();
    m_entities.push_back(std::move(e));
    m_entityPtrs.push_back(raw);
    ++m_nbId;

    return raw;
}

Entity* EntityManager::CreatePrefab(Prefab& prefab, XMFLOAT3 pos, XMFLOAT4 quat)
{
    Entity* e = CreateEntity();
    prefab.ApplyTo(*e, true, &pos, &quat);
    return e;
}

Entity* EntityManager::CreatePrefab(const std::string& prefabName, XMFLOAT3 pos, XMFLOAT4 quat)
{
    auto it = m_prefabs.find(prefabName);
    if (it == m_prefabs.end() || it->second.empty())
        return nullptr;

    return CreatePrefab(it->second.front(), pos, quat);
}

const std::unordered_map<std::string, std::vector<Prefab>>& EntityManager::GetPrefabs() const
{
    return m_prefabs;
}

void EntityManager::RegisterPrefab(const std::string& name, std::vector<Prefab> prefabs)
{
    m_prefabs.insert_or_assign(name, std::move(prefabs));
}

void EntityManager::RegisterPrefab(const std::string& name, Prefab prefab)
{
    auto& list = m_prefabs[name];
    list.push_back(std::move(prefab));
}

void EntityManager::UnregisterPrefab(const std::string& name)
{
    m_prefabs.erase(name);
}

const std::vector<Entity*>& EntityManager::GetEntities() const 
{
    return m_entityPtrs;
}

const std::string EntityManager::GetEntityNameByID(int id) const
{
    for (const auto& ePtr : m_entities) {
        if (ePtr && ePtr->GetID() == id) {
            return ePtr->GetName();
        }
    }
    return "";
}

const Entity* EntityManager::GetEntityByName(const std::string& name) const
{
    for (const auto& ePtr : m_entities) {
        if (ePtr && name == ePtr->GetName()) {
            return ePtr.get();
        }
    }
    return nullptr;
}

Entity* EntityManager::GetEntityByName(const std::string& name)
{
    for (const auto& ePtr : m_entities) {
        if (ePtr && name == ePtr->GetName()) {
            return ePtr.get();
        }
    }
    return nullptr;
}

const Entity* EntityManager::GetEntityByID(int id) const
{
    for (const auto& ePtr : m_entities) {
        if (ePtr && ePtr->GetID() == id) {
            return ePtr.get();
        }
    }
    return nullptr;
}

void EntityManager::DestroyAll()
{
    // clear both containers; unique_ptr will delete
    m_entities.clear();
    m_entityPtrs.clear();
}
