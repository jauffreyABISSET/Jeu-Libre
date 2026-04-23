#pragma once
#include "Script.h"

class ScriptRoomEvent : public Script
{
	float m_distanceToPlayer = 0;
	float m_triggerEventRange = 0;
	XMFLOAT3 m_playerPos = { 0,0,0 };

public: 
	ScriptRoomEvent() = default;
	~ScriptRoomEvent() = default;

	void Init() override;
	void Update(float dt) override;

	std::unique_ptr<Script> Clone() const override;

	void SetDistanceToTrigger(float range);
};

