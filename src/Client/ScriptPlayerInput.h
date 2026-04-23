#pragma once
#include "Script.h"

class PlayerInputs : public Script
{
	XMFLOAT2 mLastMousePos = { 0.f, 0.f };

	bool m_showCursor;
	bool m_cursorLocked;

public:
	std::function<void(PlayerState, float yawDelta, float pitchDelta)> m_sendInput;

public:
	PlayerInputs() = default;
	~PlayerInputs() = default;

	void Init() override;
	void Update(float dt) override;
};