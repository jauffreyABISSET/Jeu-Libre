#pragma once
#include "Component.h"
#include "ComponentParticleEmiter.h"

class ComponentParticleZone : public Component
{
public:
    ComponentParticleZone(Entity* e = nullptr);
    ~ComponentParticleZone() override = default;

    void Init() override;
    void Update(float dt) override;

    std::unique_ptr<Component> Clone() const override;
    ComponentType* GetTag() override;

    void Serialize(nlohmann::json& j) const override;
    void Deserialize(const nlohmann::json& j) override;

    void SetPlayer(Entity* player);
    void SetPlayerRange(float range);
    void SetAffectGlobal(bool v);

private:
    float Distance(const XMFLOAT3& a, const XMFLOAT3& b) const;
    float ComputeFade(float dist, float range) const;

private:
    ComponentParticleEmiter* m_emitter = nullptr;
    Entity* m_player = nullptr;
    float m_playerRange = 80.0f;
    bool m_affectGlobal = true;
    float m_baseRate = 0.0f;
    float m_baseSize = 0.0f;
    float m_minParticleSize = 0.5f; // taille minimale quand loin du joueur
public:
    void SetMinParticleSize(float minSize) { m_minParticleSize = minSize; }
};