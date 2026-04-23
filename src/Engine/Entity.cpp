#include "pch.h"
#include "Entity.h"

Entity::Entity(int id)
{
	m_id = id;

	m_created = true;

	m_name = " ";
}

Entity::~Entity()
{
	for (size_t i = 0; i < m_components.size(); ++i) {
		m_components[i].reset();
	}
	for (size_t i = 0; i < m_scripts.size(); ++i) {
		m_scripts[i].reset();
	}
	this->m_components.clear();
	this->m_scripts.clear();

	this->m_active = false;
}

void Entity::Destroy()
{
	m_destroyed = true;
}

void Entity::AddComponent(std::unique_ptr<Component> comp)
{
	if (!comp)
		return;

	comp->SetEntity(this);

	Component* raw = comp.get();
	m_components.push_back(std::move(comp));

	if (raw)
		raw->Init();
}


void Entity::AddScript(std::unique_ptr<Script> script)
{
	if (!script)
		return;

	script->SetEntity(this);

	Script* raw = script.get();
	m_scripts.push_back(std::move(script));

	if (raw) {
		raw->Init();
	}
}

Component* Entity::AddComponentByName(const std::string& typeName)
{
	Component* comp = nullptr;
	if (typeName == "MeshRenderer") {
		comp = new ComponentMeshRenderer(this);
	}

	if (typeName == "SphereCollider") {
		comp = new ComponentSphereCollider(this);
	}

	if (typeName == "RigidBody") {
		comp = new ComponentRigidBody(this);
	}

	if (typeName == "Gravity") {
		comp = new ComponentGravity(this);
	}

	if (typeName == "BoxCollider") {
		comp = new ComponentBoxCollider(this);
	}

	if (typeName == "Light") {
		comp = new ComponentLight(this);
	}

	if (typeName == "EnemyIA") {
		comp = new ComponentLight(this);
	}

	if (comp == nullptr) {
		std::cerr << "Component type '" << typeName << "' not recognized." << std::endl;
		return nullptr;
	}

	if (comp) {
		m_components.emplace_back(comp);
	}
	return comp;
}

void Entity::AddScriptByName(const std::string& typeName)
{
	Script* prototype = nullptr;
	for (const auto& s : m_scripts)
	{
		if (s && s->GetName() == typeName)
		{
			prototype = s.get();
			break;
		}
	}

	if (!prototype)
	{
		std::cerr << "Script type '" << typeName << "' not recognized." << std::endl;
		return;
	}

	auto newScript = prototype->Clone();
	if (!newScript) return;

	newScript->SetEntity(this);
	newScript->Init();
	m_scripts.push_back(std::move(newScript));
}

bool Entity::HasTexture() const
{
	if (this->HasComponent<ComponentMeshRenderer>()) {
		return this->GetComponent<ComponentMeshRenderer>()->GetTexture() != nullptr;
	}
	return false;
}

const std::string Entity::GetTextureName() const
{
	if (HasTexture())
		return this->GetComponent<ComponentMeshRenderer>()->GetTexture()->GetName();
}

void Entity::InitComponents()
{
    for (size_t i = 0; i < m_components.size(); ++i) {
        if (m_components[i]) m_components[i]->Init();
    }
}

void Entity::UpdateComponents(float dt)
{
    for (size_t i = 0; i < m_components.size(); ++i) {
        if (m_components[i]) m_components[i]->Update(dt);
    }
}

void Entity::FixedUpdateComponents(float dt)
{
	for (size_t i = 0; i < m_components.size(); ++i) {
		if (m_components[i]) m_components[i]->FixedUpdate(dt);
	}
}

void Entity::InitScript()
{
    for (size_t i = 0; i < m_scripts.size(); ++i) {
        if (m_scripts[i]) m_scripts[i]->Init();
    }
}

void Entity::UpdateScripts(float dt)
{
    for (size_t i = 0; i < m_scripts.size(); ++i) {
        if (m_scripts[i]) m_scripts[i]->Update(dt);
    }
}

void Entity::FixedUpdateScripts(float dt)
{
	for (size_t i = 0; i < m_scripts.size(); ++i) {
		if (m_scripts[i]) m_scripts[i]->FixedUpdate(dt);
	}
}

void Entity::SetActive(bool active)
{
	m_active = active;
}

bool Entity::IsActive() const
{
	return m_active;
}

void Entity::SetDestroyed(bool destroyed)
{
	m_destroyed = destroyed;
}

Geometry* Entity::GetMesh() const
{
	if (this->HasComponent<ComponentMeshRenderer>()) {
		return this->GetComponent<ComponentMeshRenderer>()->GetGeometry();
	}
	return nullptr;
	
}

bool Entity::IsDestroyed() const
{
	return m_destroyed;
}

void Entity::SetName(std::string name)
{
	m_name = name;
}

std::string Entity::GetName() const
{
	return m_name;
}

bool Entity::HasName() const
{
	return !m_name.empty();
}

int Entity::GetID() const
{
	return m_id;
}

const std::vector<std::unique_ptr<Component>>& Entity::GetComponents() const
{
	return m_components;
}

bool Entity::HasScript() const
{
	return !m_scripts.empty();
}

bool Entity::HasComponent() const
{
	return !m_components.empty();
}

const std::vector<std::unique_ptr<Script>>& Entity::GetScripts() const
{
	return m_scripts;
}

const Prefab& Entity::GetRegisteredPrefabs(std::string prefabName) const
{
	EntityManager& em = GameManager::GetInstance()->GetEntityManager();
	const auto& prefabs = em.GetPrefabs();
	auto it = prefabs.find(prefabName);

	if (it != prefabs.end() && !it->second.empty()) {
		return it->second.front();
	}

	return it->second.front();
}

void Entity::Serialize(nlohmann::json& j) const
{
	j["name"] = m_name;
	j["active"] = m_active;

	j["position"] = {
		m_transform.GetPosition().x,
		m_transform.GetPosition().y,
		m_transform.GetPosition().z
	};

	XMFLOAT4 q = m_transform.GetLocalRotationQuaternion();
	j["rotation"] = { q.x, q.y, q.z, q.w };

	j["scale"] = {
		m_transform.GetScale().x,
		m_transform.GetScale().y,
		m_transform.GetScale().z
	};

	j["components"] = nlohmann::json::array();
	j["scripts"] = nlohmann::json::array();

	for (const auto& c : m_components)
	{
		Json jc;
		jc["type"] = std::to_string(typeid(*c).hash_code());
		c->Serialize(jc);
		j["components"].push_back(jc);
	}

	for (const auto& s : m_scripts)
	{
		Json js;
		js["type"] = std::to_string(typeid(*s).hash_code());
		s->Serialize(js);
		j["scripts"].push_back(js);
	}

	j["children"] = nlohmann::json::array(); 
	for (const auto& child : m_children)
	{
		Json jc;
		child->Serialize(jc);
		j["children"].push_back(jc);
	}

	j["parent"] = m_parent ? m_parent->GetID() : -1;
}

void Entity::SetParent(Entity* parent, bool preserveWorldPosition)
{
    if (m_parent == parent) return;

    XMFLOAT3 childWorldPos = m_transform.GetPosition();
    XMFLOAT4 childWorldQuat = m_transform.GetQuat();

    m_parent = parent;

    if (!parent)
    {
        m_transform.SetParentTransform(nullptr);
        m_transform.SetParentRotation(XMFLOAT4{ 0.f, 0.f, 0.f, 1.f });
        m_transform.SetPosition(childWorldPos);
        m_transform.SetLocalRotation(childWorldQuat);
        return;
    }

    XMFLOAT3 parentWorldPos = parent->m_transform.GetPosition();
    XMFLOAT4 parentWorldQuat = parent->m_transform.GetQuat();
    XMFLOAT3 parentWorldScale = parent->m_transform.GetWorldScale();

    m_transform.SetParentTransform(&parent->m_transform);

    m_transform.SetPosition(parentWorldPos);

    XMVECTOR parentPosV = XMLoadFloat3(&parentWorldPos);
    XMVECTOR childPosV = XMLoadFloat3(&childWorldPos);
    XMVECTOR offWorld = XMVectorSubtract(childPosV, parentPosV);
    XMVECTOR invParentQ = XMQuaternionInverse(XMLoadFloat4(&parentWorldQuat));

    XMVECTOR localOffsetV;
    if (preserveWorldPosition)
    {
        const float eps = 1e-6f;
        XMFLOAT3 safeScale{
            fabs(parentWorldScale.x) < eps ? eps : parentWorldScale.x,
            fabs(parentWorldScale.y) < eps ? eps : parentWorldScale.y,
            fabs(parentWorldScale.z) < eps ? eps : parentWorldScale.z
        };
        XMVECTOR safeScaleV = XMLoadFloat3(&safeScale);

        XMVECTOR offWorldUnscaled = XMVectorDivide(offWorld, safeScaleV);
        localOffsetV = XMVector3Rotate(offWorldUnscaled, invParentQ);
    }
    else
    {
        localOffsetV = XMVector3Rotate(offWorld, invParentQ);
    }

    XMFLOAT3 localOffset; XMStoreFloat3(&localOffset, localOffsetV);
    m_transform.SetOffset(localOffset);

    XMVECTOR childQv = XMLoadFloat4(&childWorldQuat);
    XMVECTOR localQv = XMQuaternionNormalize(XMQuaternionMultiply(invParentQ, childQv));
    XMFLOAT4 localQ; XMStoreFloat4(&localQ, localQv);
    m_transform.SetLocalRotation(localQ);

    m_transform.SetParentRotation(parentWorldQuat);
}

void Entity::AddChild(Entity* child, bool preserveWorldPosition)
{
    if (!child) return;
    child->SetParent(this, preserveWorldPosition);
    m_children.push_back(child);
}

std::vector<Entity*> Entity::GetChildren() const
{
	return m_children;
}

Entity* Entity::GetChildByName(const std::string& name) const
{
	for (Entity* child : m_children)
	{
		if (child && child->GetName() == name)
			return child;
	}
	return nullptr;
}

bool Entity::HasChild() const
{
	return !m_children.empty();
}

std::unique_ptr<Entity> Entity::Clone() const
{
    auto clone = std::make_unique<Entity>();
    clone->m_transform = m_transform;

    clone->m_name = m_name;
    clone->m_active = m_active;

    for (const auto& comp : m_components)
    {
        if (comp)
            clone->AddComponent(comp->Clone());
    }


    for (const auto& script : m_scripts)
    {
        if (script)
        {
            auto clonedScript = script->Clone();
            if (clonedScript)
            {
                clonedScript->SetEntity(clone.get());
                clonedScript->Init();
                clone->AddScript(std::move(clonedScript));
            }
        }
    }

    return clone;
}

Scene* Entity::GetScene() const
{
	return  GameManager::GetInstance()->GetSceneManager().GetSceneOfEntity(this);
}

Entity* Entity::GetParent() const
{
    return m_parent;
}

bool Entity::HasParent() const
{
    return m_parent != nullptr;
}

void Entity::RemoveChild(Entity* e)
{
	if (!e) return;
	auto it = std::find(m_children.begin(), m_children.end(), e);
	if (it != m_children.end())
	{
		(*it)->SetParent(nullptr);
		m_children.erase(it);
	}
}

void Entity::RemoveChildren()
{
	for (Entity* child : m_children)
	{
		child->SetParent(nullptr);
	}
	m_children.clear();
}

void Entity::RemoveParent()
{
	if (m_parent)
	{
		m_parent->RemoveChild(this);
		m_parent = nullptr;
	}
}
