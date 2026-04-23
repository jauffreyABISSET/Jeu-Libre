#pragma once

#include "Transform.h"
#include "Scene.h"
#include "Component.h"
#include "Script.h"

class Component;
class Script;
class Prefab;

class Entity
{
public:
    Transform m_transform;

	Entity* m_parent = nullptr;
	std::vector<Entity*> m_children;

public:
    Entity(int id);
	Entity() = default;
    ~Entity();

    void InitComponents();
    void UpdateComponents(float dt);
    void FixedUpdateComponents(float dt);

    void InitScript();
    void UpdateScripts(float dt);
	void FixedUpdateScripts(float dt);

    void Destroy();

	int GetID() const;
    std::string GetName() const;
    bool HasName() const;
    void SetName(std::string name);

	void SetParent(Entity* parent, bool preserveWorldPosition = true);
	Entity* GetParent() const;
	bool HasParent() const;

	void AddChild(Entity* child, bool preserveWorldPosition = true);
	std::vector<Entity*> GetChildren() const;
	Entity* GetChildByName(const std::string& name) const;
    bool HasChild() const;
	void RemoveChild(Entity* child);
    void RemoveChildren();
	void RemoveParent();

    bool HasScript() const;
	bool HasComponent() const;
    const std::vector<std::unique_ptr<Component>>& GetComponents() const;
    const std::vector<std::unique_ptr<Script>>& GetScripts() const;

    bool IsActive() const;
    void SetActive(bool active);

    bool IsDestroyed() const;
    void SetDestroyed(bool destroyed);
	Geometry* GetMesh() const;

    const Prefab& GetRegisteredPrefabs(std::string prefabName) const;

    void Serialize(nlohmann::json& j) const;

    void AddComponent(std::unique_ptr<Component> comp);
	void AddScript(std::unique_ptr<Script> script);

    Component* AddComponentByName(const std::string& typeName);
	void AddScriptByName(const std::string& typeName);

    bool HasTexture() const;
	const std::string GetTextureName() const;

    template <typename COMPONENT> bool HasComponent() const;
    template <typename COMPONENT> const COMPONENT* GetComponent() const;
    template <typename COMPONENT> COMPONENT* GetComponent();
    template <typename COMPONENT> COMPONENT* AddComponent();
    template <typename COMPONENT> void RemoveComponent();

	template <typename SCRIPT> bool HasScript() const;
	template <typename SCRIPT> const SCRIPT* GetScript() const;
	template <typename SCRIPT> SCRIPT* GetScript();
	template <typename SCRIPT> SCRIPT* AddScript();
	template <typename SCRIPT> void RemoveScript();

	std::unique_ptr<Entity> Clone() const;

	Scene* GetScene() const;
private:
    bool m_created = false;
    bool m_destroyed = false;

    bool m_active = true;

    int m_id;
    std::string m_name = "default";

    std::vector<std::unique_ptr<Component>> m_components{};
    std::vector<std::unique_ptr<Script>> m_scripts{};

    friend class Transform;
};

#include "Entity.inl"