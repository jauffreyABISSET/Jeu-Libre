#pragma once
#include "Script.h"

class ScriptProjectile : public Script
{
public:
    ScriptProjectile() = default;
    ~ScriptProjectile() override = default;

    void Init() override;
    void Update(float dt) override;
    void OnCollisionEnter(Entity* other) override;

    void SetNetId(uint32_t id) { m_netId = id; }

    std::unique_ptr<Script> Clone() const override { return std::make_unique<ScriptProjectile>(*this); }

private:
    float m_timer = 0.0f;
    float m_ignoreDelay = 0.25f;
    float m_ignoreTimer = 0.0f;

    bool m_colliderAdded = false;
    BulletStats* m_stats;

    uint32_t m_netId = 0;
};

