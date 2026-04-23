#pragma once
#include "Script.h"
#include "Player.h"
#include "Stats.h"
#include "BulletEnum.h"

class ScriptStats : public Script
{
    PlayerClass m_playerClass = PlayerClass::NONE;
    EnemyType m_enemyClass = EnemyType::CAPYBARA;
	BulletType m_bulletClass = BulletType::BASICBULLET;
    WeaponType m_weaponClass = WeaponType::NONE;

	Stats m_stats;
    std::string m_className;
public:
    void Init() override;
    void Update(float dt) override;

    void CreateStatsPlayer();
    void CreateStatsEnemy();
    void CreateStatsBullet();

    std::unique_ptr<Script> Clone() const override;

    PlayerClass GetPlayerClass();
    EnemyType GetEnemyClass();
    Stats& GetStats();
    WeaponType GetEquipedWeapon() const;

    void SetClass(PlayerClass type);
    void SetClass(EnemyType type);
	void SetClass(BulletType type);
    void SetEquipedWeaponType(WeaponType weapon);

	PlayerClass GetPlayerClass() const;
    EnemyType GetEnemyClass() const;
	BulletType GetBulletClass() const;

    std::string GetClassTypeName() const;
};