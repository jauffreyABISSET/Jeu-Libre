#pragma once

#include "Script.h"

class ScriptWeapon : public Script
{
	Geometry* m_weaponGeometry = nullptr;

public:
	void Init() override;
	void Update(float dt) override;

	void SwitchWeapon(std::string nameOBJ);

private:

};