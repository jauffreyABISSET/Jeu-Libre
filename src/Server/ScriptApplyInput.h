#pragma once
#include "Script.h"

class scriptApplyInput : public Script
{
public:
    void Init() override;
    void FixedUpdate(float dt) override;

    void ApplyInput(PlayerState state, XMFLOAT4 quat);
    void ApplyInput(const std::vector<PlayerState>& states, XMFLOAT4 quat);

private:
    float m_verticalVelocity = 0.f;
    float m_gravity = -12.f;
    float m_jumpForce = 8.f;
    float m_speed = 0;

    bool m_isGrounded = false;

    float m_coyoteTime = 0.1f;
    float m_coyoteTimer = 0.f;

    float m_jumpBufferTime = 0.1f;
    float m_jumpBufferTimer = 0.f;

    float m_airControl = 0.5f;

    std::atomic<std::shared_ptr<std::vector<PlayerState>>> m_statePtr;
    std::atomic<XMFLOAT4> m_quat{ XMFLOAT4(0,0,0,1) };

    std::vector<PlayerState> m_prevStates;
};