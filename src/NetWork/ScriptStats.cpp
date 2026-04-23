#include "pch.h"
#include "ScriptStats.h"

void ScriptStats::Init()
{
    
}

void ScriptStats::Update(float dt)
{

}

std::unique_ptr<Script> ScriptStats::Clone() const
{
    return std::make_unique<ScriptStats>();
}

void ScriptStats::CreateStatsPlayer()
{
    switch (m_playerClass) {
    case PlayerClass::NONE:
        m_className = "None";
        break;
    case PlayerClass::ARCHER:
        m_stats = ARCHER().stats;
        m_className = "Archer";
        break;
    case PlayerClass::WARRIOR:
        m_stats = WARRIOR().stats;
        m_className = "Warrior";
        break;
    case PlayerClass::HEALER:
        m_stats = HEALER().stats;
        m_className = "Healer";
        break;
    case PlayerClass::TANK:
        m_stats = TANK().stats;
        m_className = "Tank";
        break;
    case PlayerClass::MAGE:
        m_stats = MAGE().stats;
        m_className = "Mage";
        break;
    default:
        break;
    }
    m_stats.ResetCurrentHealthToMax();
}

void ScriptStats::CreateStatsEnemy()
{
    switch (m_enemyClass)
    {
    case EnemyType::CAPYBARA:
		m_className = "Capybara";
		m_stats = Capybara().stats;
        break;
    case EnemyType::MONKEY:
		m_className = "Monkey";
		m_stats = Monkey().stats;
        break;
    case EnemyType::SNAKE:
		m_className = "Snake";
		m_stats = Snake().stats;
        break;
    case EnemyType::CONDOR:
		m_className = "Condor";
		m_stats = Condor().stats;
        break;
    case EnemyType::GOAT:
		m_className = "Goat";
		m_stats = Goat().stats;
        break;
    case EnemyType::BEAR:
		m_className = "Bear";
        m_stats = Bear().stats;
        break;
    case EnemyType::SKELETON:
		m_className = "Skeleton";
		m_stats = Skeleton().stats;
        break;
    case EnemyType::LIVINGSTATUE:
		m_className = "Living Statue";
		m_stats = LivingStatue().stats;
        break;
    case EnemyType::GHOST:
		m_className = "Ghost";
		m_stats = Gost().stats;
        break;
    default:
        break;
    }
}

void ScriptStats::CreateStatsBullet()
{
    switch (m_bulletClass)
    {
    case BulletType::BASICBULLET:
        m_className = "Basic Bullet";
		m_stats.bulletStats = BasicBulletConfig().bulletStats;
        break;
	case BulletType::BULLETLONGBOW:
		m_className = "Longbow Bullet";
		m_stats.bulletStats = BulletLongbowConfig().bulletStats;
		break;
	case BulletType::BULLETCROOSBOW:
		m_className = "Crossbow Bullet";
		m_stats.bulletStats = BulletCrossbowConfig().bulletStats;
		break;
	case BulletType::BULLETFASTBOW:
		m_className = "Fastbow Bullet";
		m_stats.bulletStats = BulletFastbowConfig().bulletStats;
		break;
	case BulletType::BULLETTEMPESTBOW:
		m_className = "Tempestbow Bullet";
		m_stats.bulletStats = BulletTempestbowConfig().bulletStats;
		break;
	case BulletType::BULLETSPECTRALBOW:
		m_className = "Spectralbow Bullet";
		m_stats.bulletStats = BulletSpectralbowConfig().bulletStats;
		break;
	case BulletType::BULLETLONGSWORD:
		m_className = "Longsword Bullet";
		m_stats.bulletStats = BulletLongswordConfig().bulletStats;
		break;
	case BulletType::BULLETBERSERKERSWORD:
		m_className = "Berserker Sword Bullet";
		m_stats.bulletStats = BulletBerserkerSwordConfig().bulletStats;
		break;
	case BulletType::BULLETIMPERIALSWORD:
		m_className = "Imperial Sword Bullet";
		m_stats.bulletStats = BulletImperialSwordConfig().bulletStats;
		break;
	case BulletType::BULLETDOOBLEDSWORD:
		m_className = "Doobled Sword Bullet";
		m_stats.bulletStats = BulletDoobledSwordConfig().bulletStats;
		break;
	case BulletType::BULLETEARTHQUAKESWORD:
		m_className = "Earthquake Sword Bullet";
		m_stats.bulletStats = BulletEarthquakeSwordConfig().bulletStats;
		break;
	case BulletType::BULLETSACREDGRIMOIRE:
		m_className = "Sacred Grimoire Bullet";
		m_stats.bulletStats = BulletSacredGrimoireConfig().bulletStats;
		break;
	case BulletType::BULLETLIGHTNINGGRIMOIRE:
		m_className = "Lightning Grimoire Bullet";
		m_stats.bulletStats = BulletLightningGrimoireConfig().bulletStats;
		break;
	case BulletType::BULLETLIFEGRIMOIRE:
		m_className = "Life Grimoire Bullet";
		m_stats.bulletStats = BulletLifeGrimoireConfig().bulletStats;
		break;
	case BulletType::BULLETSPIRITUALGRIMOIRE:
		m_className = "Spiritual Grimoire Bullet";
		m_stats.bulletStats = BulletSpiritualGrimoireConfig().bulletStats;
		break;
	case BulletType::BULLETRESURECTIONGRIMOIRE:
		m_className = "Resurection Grimoire Bullet";
		m_stats.bulletStats = BulletResurectionGrimoireConfig().bulletStats;
		break;
	case BulletType::BULLETHEAVYHAMMER:
		m_className = "Heavy Hammer Bullet";
		m_stats.bulletStats = BulletHeavyHammerConfig().bulletStats;
		break;
	case BulletType::BULLETWARHAMMER:
		m_className = "War Hammer Bullet";
		m_stats.bulletStats = BulletWarHammerConfig().bulletStats;
		break;
	case BulletType::BULLETASSAULTHAMMER:
		m_className = "Assault Hammer Bullet";
		m_stats.bulletStats = BulletAssaultHammerConfig().bulletStats;
		break;
	case BulletType::BULLETSACREDHAMMER:
		m_className = "Sacred Hammer Bullet";
		m_stats.bulletStats = BulletSacredHammerConfig().bulletStats;
		break;
	case BulletType::BULLETTITANHAMMER:
		m_className = "Titan Hammer Bullet";
		m_stats.bulletStats = BulletTitanHammerConfig().bulletStats;
		break;
	case BulletType::BULLETMETORSTAFF:
		m_className = "Meteor Staff Bullet";
		m_stats.bulletStats = BulletMeteorStaffConfig().bulletStats;
		break;
	case BulletType::BULLETAZURETAFF:
		m_className = "Azure Staff Bullet";
		m_stats.bulletStats = BulletAzureStaffConfig().bulletStats;
		break;
	case BulletType::BULLETPRINCEOFDEATHSTAFF:
		m_className = "Prince Of Death Staff Bullet";
		m_stats.bulletStats = BulletPrinceOfDeathStaffConfig().bulletStats;
		break;
	case BulletType::BULLETROYALSTECTERSTAFF:
		m_className = "Royal Specter Of Caria Staff Bullet";
		m_stats.bulletStats = BulletRoyalSpecterConfig().bulletStats;
		break;
	case BulletType::BULLETLUSATSTAFF:
		m_className = "Lusat Staff Bullet";
		m_stats.bulletStats = BulletLusatStaffConfig().bulletStats;
		break;

    default:
        break;
    }
}

void ScriptStats::SetClass(PlayerClass type)
{
    m_playerClass = type;
    CreateStatsPlayer();
}

void ScriptStats::SetClass(EnemyType type)
{
    m_enemyClass = type;
    CreateStatsEnemy();
}

void ScriptStats::SetClass(BulletType type)
{
	m_bulletClass = type;
    CreateStatsBullet();
}

void ScriptStats::SetEquipedWeaponType(WeaponType weapon)
{
    m_weaponClass = weapon;
}

PlayerClass ScriptStats::GetPlayerClass()
{
    return m_playerClass;
}

EnemyType ScriptStats::GetEnemyClass()
{
    return m_enemyClass;
}

Stats& ScriptStats::GetStats()
{
    return m_stats;
}

WeaponType ScriptStats::GetEquipedWeapon() const
{
    return m_weaponClass;
}

PlayerClass ScriptStats::GetPlayerClass() const
{
    return m_playerClass;
}

BulletType ScriptStats::GetBulletClass() const
{
	return m_bulletClass;
}

EnemyType ScriptStats::GetEnemyClass() const
{
	return m_enemyClass;
}

std::string ScriptStats::GetClassTypeName() const
{
	return m_className;
}

