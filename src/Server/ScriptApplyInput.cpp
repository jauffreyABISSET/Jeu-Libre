#include "pch.h"
#include "ScriptApplyInput.h"
#include <algorithm>

static bool HasState(const std::vector<PlayerState>& vec, PlayerState s)
{
    return std::find(vec.begin(), vec.end(), s) != vec.end();
}

static bool ValidateStates(const std::vector<PlayerState>& v)
{
    for (size_t i = 0; i < v.size(); ++i)
    {
        int iv = static_cast<int>(v[i]);
        if (iv < 0 || iv > static_cast<int>(PlayerState::Hiden))
        {
            std::cerr << "[scriptApplyInput] ValidateStates: invalid value at index " << i << " = " << iv << "\n";
            return false;
        }
    }
    return true;
}

void scriptApplyInput::Init()
{
    m_statePtr.store(std::make_shared<std::vector<PlayerState>>());
    m_prevStates.clear();
}

void scriptApplyInput::FixedUpdate(float dt)
{
    if (!m_pEntity) {
        std::cerr << "[scriptApplyInput] FixedUpdate skipped: m_pEntity == nullptr\n";
        return;
    }
    if (!m_pEntity->IsActive()) {
        return;
    }

    if (m_pEntity->HasScript<ScriptStats>())
    {
		Stats& playerStats = m_pEntity->GetScript<ScriptStats>()->GetStats();
        m_speed = playerStats.GetMoveSpeed();
    }
    if (m_speed == 0)
        m_speed = 5.f;

    // --- INPUT THREAD SAFE ---
    auto curPtr = std::atomic_load(&m_statePtr);
    std::vector<PlayerState> curStates;
    if (curPtr) curStates = *curPtr;

    // --- GROUND CHECK ---
    auto* rigidBody = m_pEntity->GetComponent<ComponentRigidBody>();
    if (rigidBody) 
        m_isGrounded = rigidBody->IsGrounded();
    else 
        m_isGrounded = false;
    

    if (m_isGrounded)
        m_coyoteTimer = m_coyoteTime;
    else
        m_coyoteTimer -= dt;

    // --- JUMP BUFFER ---
    if (HasState(curStates, PlayerState::Jump))
        m_jumpBufferTimer = m_jumpBufferTime;
    else
        m_jumpBufferTimer -= dt;

    // --- JUMP ---
    if (m_jumpBufferTimer > 0.f && m_coyoteTimer > 0.f)
    {
        m_verticalVelocity = m_jumpForce;
        m_jumpBufferTimer = 0.f;
        m_coyoteTimer = 0.f;
    }

    // --- GRAVITY ---
    m_verticalVelocity += m_gravity * dt;

    if (m_isGrounded && m_verticalVelocity < 0.f)
        m_verticalVelocity = -1.f;

    // --- APPLY VERTICAL ---
    {
        XMFLOAT3 pos = m_pEntity->m_transform.GetPosition();
        pos.y += m_verticalVelocity * dt;
        m_pEntity->m_transform.SetPosition(pos);
    }

    // --- MOVE ---
    float control = m_isGrounded ? 1.f : m_airControl;

    if (HasState(curStates, PlayerState::GoForward))
        m_pEntity->m_transform.GoForward(m_speed * control, dt);

    if (HasState(curStates, PlayerState::GoBackward))
        m_pEntity->m_transform.GoBackward(m_speed * control, dt);

    if (HasState(curStates, PlayerState::GoLeft))
        m_pEntity->m_transform.GoLeft(m_speed * control, dt);

    if (HasState(curStates, PlayerState::GoRight))
        m_pEntity->m_transform.GoRight(m_speed * control, dt);

    if (HasState(curStates, PlayerState::Sprint))
        m_pEntity->m_transform.GoForward(m_speed * 1.5f * control, dt);

    // --- DASH ---
    if (HasState(curStates, PlayerState::Dash) && !HasState(m_prevStates, PlayerState::Dash))
    {
        XMFLOAT3 target = m_pEntity->m_transform.GetPositionForward(300.f);
        m_pEntity->m_transform.SlowDow(target,0.3, dt);
    }

    // --- ATTACKS ---
    if (HasState(curStates, PlayerState::AttackBasic) && !HasState(m_prevStates, PlayerState::AttackBasic))
    {
        if (auto* s = m_pEntity->GetScript<ScriptShoot>()) s->Shoot(NetMsg::Biome3);
    }

    if (HasState(curStates, PlayerState::AttackSpecial1) && !HasState(m_prevStates, PlayerState::AttackSpecial1))
    {
        if (auto* s = m_pEntity->GetScript<ScriptShoot>()) s->Shoot(NetMsg::Biome3);
    }

    if (HasState(curStates, PlayerState::AttackSpecial2) && !HasState(m_prevStates, PlayerState::AttackSpecial2))
    {
        if (auto* s = m_pEntity->GetScript<ScriptShoot>()) s->Shoot(NetMsg::Biome3);
    }

    if (HasState(curStates, PlayerState::AttackSpecial3) && !HasState(m_prevStates, PlayerState::AttackSpecial3))
    {
        if (auto* s = m_pEntity->GetScript<ScriptShoot>()) s->Shoot(NetMsg::Biome3);
    }

    if (HasState(curStates, PlayerState::Alive))
    {
		if (auto* s = m_pEntity->GetScript<ScriptStats>()) s->GetStats().SetCurrentHealth(0.f);
	}

    // --- HIDE ---
    if (HasState(curStates, PlayerState::Hiden))
    {
        m_pEntity->SetActive(false);
    }

    // --- ROTATION ---
    m_pEntity->m_transform.SetQuat(m_quat.load());

    // --- SKILLS ---
    if (auto* skills = m_pEntity->GetScript<ScriptActiveSkills>())
    {
        skills->HandleInputs(curStates, m_prevStates);
    }

    // --- SAVE PREV INPUT ---
    if (!ValidateStates(curStates)) {
        std::cerr << "[scriptApplyInput] curStates invalid BEFORE swap. size=" << curStates.size()
                  << " capacity=" << curStates.capacity() << "\n";
    }
    if (!ValidateStates(m_prevStates)) {
        std::cerr << "[scriptApplyInput] m_prevStates invalid BEFORE swap. size=" << m_prevStates.size()
                  << " capacity=" << m_prevStates.capacity() << "\n";
    }

    m_prevStates = std::move(curStates);
}

// Sigle
void scriptApplyInput::ApplyInput(PlayerState state, XMFLOAT4 quat)
{
    auto vec = std::make_shared<std::vector<PlayerState>>();
    if (state != PlayerState::Idle) vec->push_back(state);
    std::atomic_store(&m_statePtr, vec);
    m_quat.store(quat);
}

// Multiple
void scriptApplyInput::ApplyInput(const std::vector<PlayerState>& states, XMFLOAT4 quat)
{
    auto vec = std::make_shared<std::vector<PlayerState>>(states);
    std::atomic_store(&m_statePtr, vec);
    m_quat.store(quat);
}