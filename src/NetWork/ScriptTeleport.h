#pragma once
#include "pch.h"

class ScriptTeleport : public Script
{
    XMFLOAT3 m_initialPos{ 0.f, 0.f, 0.f };
    bool m_hasInitial = false;

public:
    void Init() override;
    void Update(float dt) override;
    std::unique_ptr<Script> Clone() const override;

    void SetInitialPos(const XMFLOAT3& pos) { m_initialPos = pos; m_hasInitial = true; }
};

