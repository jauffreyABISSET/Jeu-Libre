#pragma once
#include "ComponentLight.h"

class ComponentLightZone : public Component
{
public:
    ComponentLightZone(Entity* e = nullptr);
    ~ComponentLightZone() override = default;

    void Init() override;
    void Update(float dt) override;

    std::unique_ptr<Component> Clone() const override;
    ComponentType* GetTag() override;

    void Serialize(nlohmann::json& j) const override;
    void Deserialize(const nlohmann::json& j) override;
    void SetAffectGlobalLighting(bool v);
    void SetPlayer(Entity* player);
    void SetPlayerRange(float range);

    void SetObjectRange(float range);

private:
    float Distance(const XMFLOAT3& a, const XMFLOAT3& b);
    float ComputeFade(float dist, float range);

private:
    ComponentLight* m_light = nullptr;
    Entity* m_player = nullptr;

    float m_playerRange = 80.f;
    float m_objectRange = 40.f;

    float m_baseIntensity = 1.f;

    bool m_affectGlobalLighting = true;
};