#pragma once

#include "Component.h"
#include <unordered_map>
#include <memory>

class ComponentBoxCollider;
class Entity;

class ComponentBoxColliderDebug : public Component
{
public:
    ComponentBoxColliderDebug(Entity* e = nullptr);
    ~ComponentBoxColliderDebug() override;

    void Init() override;
    void Update(float dt) override;

    std::unique_ptr<Component> Clone() const override;
    ComponentType* GetTag() override;

    void Serialize(nlohmann::json& j) const override;
    void Deserialize(const nlohmann::json& j) override;

private:
    std::unordered_map<const ComponentBoxCollider*, Entity*> m_debugMap;
};