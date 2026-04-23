#pragma once
#include "Script.h"

class ScriptDoorAnimation : public Script
{
	Entity* m_trigger = nullptr;
	Entity* m_parent = nullptr;
	Entity* m_doorObjectif = nullptr;
	bool once = false;
	bool playing = false;

	XMFLOAT3 m_lastOPsNoRecord{ 0,0,0 };
public:
	ScriptDoorAnimation() = default;
	~ScriptDoorAnimation() override = default;
	void PlayAnimation();
	void Init() override;
	void Update(const float dt) override;
};

