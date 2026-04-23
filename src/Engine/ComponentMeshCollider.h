#pragma once

#include "Component.h"

class ComponentMeshCollider : public Component
{
public:
    ComponentMeshCollider(Entity* e);
    ~ComponentMeshCollider();

    void Init() override;
    void Update(float dt) override;

    void Serialize(nlohmann::json& j) const override;
    void Deserialize(const nlohmann::json& j) override;
    std::unique_ptr<Component> Clone() const override;

    ComponentType* GetTag() override;

    void BuildBoxColliders(float boxSize);
    void ClearGeneratedBoxes();

    std::vector<XMFLOAT3> m_vertices;
    std::vector<Entity*> m_generatedBoxes;
};