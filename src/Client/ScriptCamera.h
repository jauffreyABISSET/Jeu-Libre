#pragma once
#include "Script.h"
#include <Camera.h>

class ScriptCamera : public Script
{
    Camera* m_pCamera = nullptr;

    bool m_showCursor = false;
    bool m_cursorLocked = true;

    XMFLOAT3 m_offset = XMFLOAT3(0.f, 0.f, 0.f);
    XMFLOAT3 m_prevPos = XMFLOAT3(0.f, 0.f, 0.f);
    XMFLOAT3 m_currPos = XMFLOAT3(0.f, 0.f, 0.f);
public:
    ScriptCamera() = default;
    ~ScriptCamera() = default;

    void Init() override;
    void Update(float dt) override;
    void FixedUpdate(float dt) override;

    void SetOffset(const XMFLOAT3& offset) { m_offset = offset; }
    void SnapToPosition(const DirectX::XMFLOAT3& pos);

    std::unique_ptr<Script> Clone() const override { return std::make_unique<ScriptCamera>(*this); }
};