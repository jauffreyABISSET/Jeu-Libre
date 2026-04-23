#pragma once
#include "PlayerClassEnum.h"
#include "EnumWeapon.h"

class Entity;

class Player
{
	Entity* m_pPlayerEntity;
	Entity* m_pWeaponSocket;

	PlayerClass m_playerClass = PlayerClass::NONE;

public:
	Player(PlayerClass);
	~Player();

	void Init();

	Entity* GetEntity();
	PlayerClass GetPlayerClass() const;

	void SetEquipedWeapon(Entity* obj, WeaponType weapon = WeaponType::NONE);
	Entity* SwitchWepon(Entity* objectif);

	void SetPlayerClass(PlayerClass classs);
};
