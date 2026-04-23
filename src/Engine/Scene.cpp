#include "pch.h"
#include "Scene.h"
#include "Engine/GameManager.h"
#include "Engine/EntityManager.h"

void Scene::SetStateEntities(bool active)
{
    for (Entity* e : m_entities)
        if (e) e->SetActive(active);
}

void Scene::RegisterEntity(Entity* e)
{
    if (!e) return;

    auto it = std::find(m_entities.begin(), m_entities.end(), e);

    if (it == m_entities.end())
        m_entities.push_back(e);
}

void Scene::RegisterPrefab(const std::string& name, const Prefab* prefab)
{
    m_prefabs.insert_or_assign(name, prefab);
}

void Scene::RegisterPrefabGroup(const std::string& name, const std::vector<const Prefab*>& prefabs)
{
    m_prefabGroups.insert_or_assign(name, prefabs);
}

void Scene::UnregisterEntity(Entity* e)
{
    if (!e) return;
    auto it = std::find(m_entities.begin(), m_entities.end(), e);

    if (it != m_entities.end())
        m_entities.erase(it);
}

Entity* Scene::CreateEntity()
{
    Entity* e = GameManager::GetInstance()->GetEntityManager().CreateEntity();
    RegisterEntity(e);
    return e;
}

void Scene::DestroyEntity(Entity* e)
{
    if (!e) return;
    UnregisterEntity(e);
    if (!e->IsDestroyed()) {
        e->SetDestroyed(true);
        m_entitiesToDestroy.push_back(e);
    }
}

void Scene::MarkEntityToDestroy(Entity* e)
{
    if (!e) return;
    UnregisterEntity(e);
    if (!e->IsDestroyed()) {
        e->SetDestroyed(true);
        m_entitiesToDestroy.push_back(e);
    }
}

Entity* Scene::CreatePrefab(const std::string& prefabName, XMFLOAT3 pos, XMFLOAT4 quat)
{
	auto created = CreatePrefabs(prefabName, pos, quat);
    return created.empty() ? nullptr : created.front();
}

Entity* Scene::CreateOBJ(const std::string name, const std::string textureName, const std::string ingnorePart)
{
	GeometryFactory* gf = GameManager::GetInstance()->GetRenderSystem().GetGeometryFactory();
	SceneManager& sm = GameManager::GetInstance()->GetSceneManager();

    const std::vector<MultiPart>& registeredObjs = gf->GetOBJ(name);
    if (registeredObjs.empty())
        return nullptr;

    std::vector<const MultiPart*> partsToCreate;
    partsToCreate.reserve(registeredObjs.size());

    auto startsWith = [](const std::string& s, const std::string& prefix) {
        if (prefix.empty()) return false;
        return s.rfind(prefix, 0) == 0;
    };

    for (const auto& part : registeredObjs) {
        if (!ingnorePart.empty() && startsWith(part.geom->GetName(), ingnorePart))
            continue;
        partsToCreate.push_back(&part);
    }

    if (partsToCreate.empty())
    {
        return nullptr;
    }

    XMFLOAT3 centroid{ 0.f, 0.f, 0.f };
    for (const auto* part : partsToCreate) {
        centroid.x += part->localOffset.x;
        centroid.y += part->localOffset.y;
        centroid.z += part->localOffset.z;
    }
    float invCount = 1.0f / static_cast<float>(partsToCreate.size());
    centroid.x *= invCount;
    centroid.y *= invCount;
    centroid.z *= invCount;

    Entity* parent = CreateEntity();
    parent->SetName(name);
    parent->SetActive(true);
    parent->m_transform.SetPosition(centroid);

    for (const auto* part : partsToCreate) {
        Entity* e = CreateEntity();
        e->SetName(part->geom->GetName());

        auto* mr = e->AddComponent<ComponentMeshRenderer>();
        if (mr) {
            mr->SetGeometry(part->geom);
            Material* mat = new Material();
            mat->SetColor(Color::White);
            mr->SetMaterial(mat);

            if (!textureName.empty()) {

                if (Texture::GetTexture(textureName)) 
                {
                    mr->SetTexture(textureName);
                } 
                else 
                {
                    std::string msg = "Scene::CreateOBJ - texture not yet registered: " + textureName + "\n";
                    OutputDebugStringA(msg.c_str());
                    mr->SetTexture(textureName);
                }
            }
        }

        e->m_transform.SetOffset(part->localOffset);
        e->m_transform.SetLocalRotation(part->localRotation);
        e->m_transform.SetLocalScale(XMFLOAT3(1.f, 1.f, 1.f));

        parent->AddChild(e, false);

        e->SetActive(true);
        RegisterEntity(e);
    }

    return parent;
}

std::vector<Entity*> Scene::CreatePrefabs(const std::string& prefabName, XMFLOAT3 pos, XMFLOAT4 quat, bool returnAll)
{
    std::vector<Entity*> createdEntities;
    EntityManager& em = GameManager::GetInstance()->GetEntityManager();

    const auto& registeredMap = em.GetPrefabs();
    auto it = registeredMap.find(prefabName);
    if (it == registeredMap.end() || it->second.empty())
        return createdEntities;

    if (it->second.size() == 1) {

        const Prefab& p = it->second.front();

        if (!p.GetChildren().empty())
        {
            Entity* parent = em.CreateEntity();
            if (!parent) return createdEntities;

            p.ApplyTo(*parent, true, &pos, &quat);

            p.ApplyComponents(*parent);
            parent->InitComponents();
            parent->SetName(prefabName);
            parent->SetActive(true);
            RegisterEntity(parent);

            createdEntities.push_back(parent);

            // Register and initialize children without overwriting their world positions
            std::vector<Entity*> existingChildren = parent->GetChildren();
            if (!existingChildren.empty()) 
            {
                for (Entity* childEntity : existingChildren) 
                {
                    if (!childEntity) continue;

                    childEntity->SetName(prefabName);
                    p.ApplyComponents(*childEntity);

                    childEntity->InitComponents();
                    childEntity->SetActive(true);

                    RegisterEntity(childEntity);
                    createdEntities.push_back(childEntity);
                }
            }
            else {
                // Si ApplyTo n'a pas créé d'enfants (cas exceptionnel), créer les prefabs des enfants correctement
                for (const Prefab& child : p.GetChildren()) {
                    Entity* e = em.CreateEntity();
                    if (e) {
                        child.ApplyTo(*e, true, &pos, &quat);
                        child.ApplyComponents(*e);
                        e->InitComponents();
                        e->SetName(prefabName);
                        e->SetParent(parent);
                        parent->AddChild(e);
                        e->SetActive(true);
                        RegisterEntity(e);
                        createdEntities.push_back(e);
                    }
                }
            }

            return createdEntities;
        }
        else {
            // Single prefab with no children: create entity and apply with given world pos/quat
            Entity* e = em.CreateEntity();
            if (e) {
                p.ApplyTo(*e, true, &pos, &quat);
                p.ApplyComponents(*e);
                e->InitComponents();
                e->SetName(prefabName);
                e->SetActive(true);
                RegisterEntity(e);
                createdEntities.push_back(e);
            }
            return createdEntities;
        }
    }

    // Multiple prefab variants: create each using ApplyTo so prescribed pos/quat are used
    for (const Prefab& p : it->second) {
        Entity* e = em.CreateEntity();
        if (e) {
            p.ApplyTo(*e, true, &pos, &quat);
            p.ApplyComponents(*e);
            e->InitComponents();
            e->SetName(prefabName);
            e->SetActive(true);
            RegisterEntity(e);
            createdEntities.push_back(e);
        }
    }

    std::vector<const Prefab*> prefabPtrs;
    prefabPtrs.reserve(it->second.size());

    for (const Prefab& p : it->second)
        prefabPtrs.push_back(&p);

    RegisterPrefabGroup(prefabName, prefabPtrs);

    return createdEntities;
}

Entity* Scene::CreatePrefab(Prefab& prefab, XMFLOAT3 pos, XMFLOAT4 quat)
{
    RegisterPrefab(prefab.GetName(), &prefab);

    EntityManager& em = GameManager::GetInstance()->GetEntityManager();
    Entity* created = em.CreatePrefab(prefab);

    RegisterEntity(created);

    return created;
}

std::vector<Entity*> Scene::CreatePrefabGroup(const std::string& groupName)
{
    return std::vector<Entity*>();
}

std::vector<Entity*> Scene::GetEntitiesOfThisScene()
{
    return m_entities;
}

std::unordered_map<std::string, const Prefab*> Scene::GetPrefabsOfThisScene() const
{
    return m_prefabs;
}

const Prefab* Scene::GetPrefab(const std::string& name) const
{
    auto it = m_prefabs.find(name);
    if (it != m_prefabs.end())
        return it->second;

    auto itg = m_prefabGroups.find(name);
    if (itg != m_prefabGroups.end() && !itg->second.empty())
        return itg->second.front();

    return nullptr;
}

Prefab* Scene::GetPrefab(const std::string& name)
{
    const Prefab* p = static_cast<const Scene*>(this)->GetPrefab(name);
    return const_cast<Prefab*>(p);
}

bool Scene::prefabExist(const std::string& name) const
{
    for (const auto& kv : m_prefabs) {
        if (kv.first == name) {
            return true;
        }
    }
    return false;
}

void Scene::CleanupDestroyedEntities()
{
    if (m_entitiesToDestroy.empty()) return;
    for (Entity* e : m_entitiesToDestroy)
    {
        if (!e) continue;
        std::cerr << "[Scene] Cleaning destroyed entity id=" << e->GetID() << " name=" << e->GetName() << "\n";
        GameManager::GetInstance()->GetEntityManager().DestroyEntity(e);
    }
    m_entitiesToDestroy.clear();
}