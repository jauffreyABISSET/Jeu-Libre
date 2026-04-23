#pragma once
#include "Script.h"

class ScriptHUI : public Script
{
private:
	float m_timer = 0.f;
	float m_displayTime = 2.f;
	bool m_isDisplaying = false;

	Entity* m_spriteMovement = nullptr;
	Entity* m_spriteAttack = nullptr;
	Entity* m_hitMarker = nullptr;
	Entity* m_deathMarker = nullptr;
	Entity* m_healthBar = nullptr;

	int m_prevPlayerHealth = 0;

public:
	ScriptHUI() = default;
	virtual ~ScriptHUI() = default;

	void Init() override;

	void Update(float dt) override;

	void Display();

	std::unique_ptr<Script> Clone() const override { return std::make_unique<ScriptHUI>(*this); }
};

