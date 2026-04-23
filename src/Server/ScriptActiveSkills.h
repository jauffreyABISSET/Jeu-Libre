#pragma once
#include "Script.h"

class ScriptActiveSkills : public Script
{
	int m_maxActiveSkillLevel = 1;

	std::vector<Entity*> m_activeProjectiles;
	std::vector<Entity*> m_lightningBolts;

public:
	ScriptActiveSkills() = default;
	~ScriptActiveSkills() override = default;

	void Init() override;
	void Update(float dt) override;

	void HandleInputs(const std::vector<PlayerState>& states, const std::vector<PlayerState>& prevStates);

	void CastMageSkill(int nbSkill);

	void SkillIgnis();
	void SkillLightningBolt();
	void SkillHollowPurple();

	void UpgradeActiveSkill();

	std::unique_ptr<Script> Clone() const override;
};