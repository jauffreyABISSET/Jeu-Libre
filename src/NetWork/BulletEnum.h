#pragma once
#include "Stats.h"

enum class BulletType
{
	BULLETLONGBOW,
	BULLETCROOSBOW,
	BULLETFASTBOW,
	BULLETTEMPESTBOW,
	BULLETSPECTRALBOW,

	BULLETLONGSWORD,
	BULLETBERSERKERSWORD,
	BULLETIMPERIALSWORD,
	BULLETDOOBLEDSWORD,
	BULLETEARTHQUAKESWORD,

	BULLETSACREDGRIMOIRE ,
	BULLETLIGHTNINGGRIMOIRE ,
	BULLETLIFEGRIMOIRE,
	BULLETSPIRITUALGRIMOIRE ,
	BULLETRESURECTIONGRIMOIRE ,

	BULLETHEAVYHAMMER ,
	BULLETWARHAMMER ,
	BULLETASSAULTHAMMER ,
	BULLETSACREDHAMMER ,
	BULLETTITANHAMMER ,

	BULLETMETORSTAFF ,
	BULLETAZURETAFF ,
	BULLETPRINCEOFDEATHSTAFF ,
	BULLETROYALSTECTERSTAFF ,
	BULLETLUSATSTAFF ,

	BASICBULLET ,

	NONE,
};

struct BasicBulletConfig
{
    BulletStats bulletStats;

    BasicBulletConfig()
    {
        bulletStats.boostAttackMultiplier = 1.0f;
        bulletStats.boostAttackSpeedMultiplier = 1.0f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.piercing = 0;
        bulletStats.size = 1.0f;
        bulletStats.speed = 2.0f;
        bulletStats.lifetime = 5.0f;
    }
};

struct BulletLongbowConfig
{
    BulletStats bulletStats;

    BulletLongbowConfig()
    {
        bulletStats.boostAttackMultiplier = 1.10f;
        bulletStats.boostAttackSpeedMultiplier = 1.05f;
        bulletStats.boostCriticalChance = 5.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.25f;

        bulletStats.piercing = 1;
        bulletStats.size = 0.2f;
        bulletStats.speed = 5.0f;
        bulletStats.lifetime = 6.0f;
    }
};

struct BulletCrossbowConfig
{
    BulletStats bulletStats;

    BulletCrossbowConfig()
    {
        bulletStats.boostAttackMultiplier = 1.25f;
        bulletStats.boostAttackSpeedMultiplier = 0.95f;
        bulletStats.boostCriticalChance = 3.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.5f;

        bulletStats.piercing = 1;
        bulletStats.size = 0.35f;
        bulletStats.speed = 4.0f;
        bulletStats.lifetime = 5.5f;
    }
};

struct BulletFastbowConfig
{
    BulletStats bulletStats;

    BulletFastbowConfig()
    {
        bulletStats.boostAttackMultiplier = 0.85f;
        bulletStats.boostAttackSpeedMultiplier = 1.30f;
        bulletStats.boostCriticalChance = 2.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.piercing = 0;
        bulletStats.size = 0.18f;
        bulletStats.speed = 7.0f;
        bulletStats.lifetime = 3.5f;
    }
};

struct BulletTempestbowConfig
{
    BulletStats bulletStats;

    BulletTempestbowConfig()
    {
        bulletStats.boostAttackMultiplier = 0.90f;
        bulletStats.boostAttackSpeedMultiplier = 1.15f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.aoeOnHit = true;
        bulletStats.piercing = 0;
        bulletStats.size = 0.25f;
        bulletStats.speed = 5.0f;
        bulletStats.lifetime = 4.0f;
    }
};

struct BulletSpectralbowConfig
{
    BulletStats bulletStats;

    BulletSpectralbowConfig()
    {
        bulletStats.boostAttackMultiplier = 1.05f;
        bulletStats.boostAttackSpeedMultiplier = 1.0f;
        bulletStats.boostCriticalChance = 6.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.piercing = 2;
        bulletStats.size = 0.22f;
        bulletStats.speed = 5.5f;
        bulletStats.lifetime = 5.0f;
    }
};

struct BulletLongswordConfig
{
    BulletStats bulletStats;

    BulletLongswordConfig()
    {
        bulletStats.boostAttackMultiplier = 1.20f;
        bulletStats.boostAttackSpeedMultiplier = 0.9f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.piercing = 0;
        bulletStats.size = 0.6f;
        bulletStats.speed = 0.3f;
        bulletStats.lifetime = 0.2f;
    }
};

struct BulletBerserkerSwordConfig
{
    BulletStats bulletStats;

    BulletBerserkerSwordConfig()
    {
        bulletStats.boostAttackMultiplier = 1.40f;
        bulletStats.boostAttackSpeedMultiplier = 0.85f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.piercing = 0;
        bulletStats.size = 0.8f;
        bulletStats.speed = 0.3f;
        bulletStats.lifetime = 0.2f;
    }
};

struct BulletImperialSwordConfig
{
    BulletStats bulletStats;

    BulletImperialSwordConfig()
    {
        bulletStats.boostAttackMultiplier = 1.25f;
        bulletStats.boostAttackSpeedMultiplier = 0.9f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.piercing = 0;
        bulletStats.size = 0.7f;
        bulletStats.speed = 0.3f;
        bulletStats.lifetime = 0.2f;
    }
};

struct BulletDoobledSwordConfig
{
    BulletStats bulletStats;

    BulletDoobledSwordConfig()
    {
        bulletStats.boostAttackMultiplier = 1.15f;
        bulletStats.boostAttackSpeedMultiplier = 1.05f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.piercing = 0;
        bulletStats.size = 0.65f;
        bulletStats.speed = 0.3f;
        bulletStats.lifetime = 0.2f;
    }
};

struct BulletEarthquakeSwordConfig
{
    BulletStats bulletStats;

    BulletEarthquakeSwordConfig()
    {
        bulletStats.boostAttackMultiplier = 1.60f;
        bulletStats.boostAttackSpeedMultiplier = 0.75f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.aoeOnHit = true;
        bulletStats.piercing = 0;
        bulletStats.size = 1.2f;
        bulletStats.speed = 0.3f;
        bulletStats.lifetime = 0.2f;
    }
};

struct BulletSacredGrimoireConfig
{
    BulletStats bulletStats;

    BulletSacredGrimoireConfig()
    {
        bulletStats.boostAttackMultiplier = 1.30f;
        bulletStats.boostAttackSpeedMultiplier = 0.95f;
        bulletStats.boostCriticalChance = 8.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.piercing = 0;
        bulletStats.size = 1.0f;
        bulletStats.speed = 3.5f;
        bulletStats.lifetime = 5.5f;
    }
};

struct BulletLightningGrimoireConfig
{
    BulletStats bulletStats;

    BulletLightningGrimoireConfig()
    {
        bulletStats.boostAttackMultiplier = 1.20f;
        bulletStats.boostAttackSpeedMultiplier = 1.0f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.homing = true;
        bulletStats.piercing = 0;
        bulletStats.size = 0.9f;
        bulletStats.speed = 6.0f;
        bulletStats.lifetime = 4.5f;
    }
};

struct BulletLifeGrimoireConfig
{
    BulletStats bulletStats;

    BulletLifeGrimoireConfig()
    {
        bulletStats.boostAttackMultiplier = 0.90f;
        bulletStats.boostAttackSpeedMultiplier = 0.9f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.uniqueEffect.drainHealth = true;
        bulletStats.piercing = 0;
        bulletStats.size = 0.9f;
        bulletStats.speed = 3.0f;
        bulletStats.lifetime = 5.0f;
    }
};

struct BulletSpiritualGrimoireConfig
{
    BulletStats bulletStats;

    BulletSpiritualGrimoireConfig()
    {
        bulletStats.boostAttackMultiplier = 1.10f;
        bulletStats.boostAttackSpeedMultiplier = 1.0f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.piercing = 1;
        bulletStats.size = 0.8f;
        bulletStats.speed = 5.0f;
        bulletStats.lifetime = 4.5f;
    }
};

struct BulletResurectionGrimoireConfig
{
    BulletStats bulletStats;

    BulletResurectionGrimoireConfig()
    {
        bulletStats.boostAttackMultiplier = 0.80f;
        bulletStats.boostAttackSpeedMultiplier = 1.0f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.aoeOnHit = true;
        bulletStats.piercing = 0;
        bulletStats.size = 1.0f;
        bulletStats.speed = 2.5f;
        bulletStats.lifetime = 6.0f;
    }
};

struct BulletHeavyHammerConfig
{
    BulletStats bulletStats;

    BulletHeavyHammerConfig()
    {
        bulletStats.boostAttackMultiplier = 1.60f;
        bulletStats.boostAttackSpeedMultiplier = 0.7f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.size = 1.5f;
        bulletStats.aoeOnHit = true;
        bulletStats.piercing = 0;
        bulletStats.speed = 0.3f;
        bulletStats.lifetime = 0.2f;
    }
};

struct BulletWarHammerConfig
{
    BulletStats bulletStats;

    BulletWarHammerConfig()
    {
        bulletStats.boostAttackMultiplier = 1.45f;
        bulletStats.boostAttackSpeedMultiplier = 0.8f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.size = 1.2f;
        bulletStats.piercing = 0;
        bulletStats.speed = 0.3f;
        bulletStats.lifetime = 0.2f;
    }
};

struct BulletAssaultHammerConfig
{
    BulletStats bulletStats;

    BulletAssaultHammerConfig()
    {
        bulletStats.boostAttackMultiplier = 1.20f;
        bulletStats.boostAttackSpeedMultiplier = 0.95f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.size = 1.0f;
        bulletStats.piercing = 0;
        bulletStats.speed = 0.3f;
        bulletStats.lifetime = 0.2f;
    }
};

struct BulletSacredHammerConfig
{
    BulletStats bulletStats;

    BulletSacredHammerConfig()
    {
        bulletStats.boostAttackMultiplier = 1.30f;
        bulletStats.boostAttackSpeedMultiplier = 1.0f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.uniqueEffect.burn = true;
        bulletStats.piercing = 0;
        bulletStats.size = 1.0f;
        bulletStats.speed = 0.3f;
        bulletStats.lifetime = 0.2f;
    }
};

struct BulletTitanHammerConfig
{
    BulletStats bulletStats;

    BulletTitanHammerConfig()
    {
        bulletStats.boostAttackMultiplier = 1.80f;
        bulletStats.boostAttackSpeedMultiplier = 0.6f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.size = 1.8f;
        bulletStats.aoeOnHit = true;
        bulletStats.piercing = 0;
        bulletStats.speed = 0.3f;
        bulletStats.lifetime = 0.2f;
    }
};

struct BulletMeteorStaffConfig
{
    BulletStats bulletStats;

    BulletMeteorStaffConfig()
    {
        bulletStats.boostAttackMultiplier = 1.50f;
        bulletStats.boostAttackSpeedMultiplier = 1.0f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.aoeOnHit = true;
        bulletStats.piercing = 0;
        bulletStats.size = 1.0f;
        bulletStats.speed = 2.8f;
        bulletStats.lifetime = 5.5f;
    }
};

struct BulletAzureStaffConfig
{
    BulletStats bulletStats;

    BulletAzureStaffConfig()
    {
        bulletStats.boostAttackMultiplier = 1.20f;
        bulletStats.boostAttackSpeedMultiplier = 1.0f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.homing = true;
        bulletStats.piercing = 0;
        bulletStats.size = 0.9f;
        bulletStats.speed = 5.5f;
        bulletStats.lifetime = 4.5f;
    }
};

struct BulletPrinceOfDeathStaffConfig
{
    BulletStats bulletStats;

    BulletPrinceOfDeathStaffConfig()
    {
        bulletStats.boostAttackMultiplier = 1.60f;
        bulletStats.boostAttackSpeedMultiplier = 1.0f;
        bulletStats.boostCriticalChance = 10.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.piercing = 0;
        bulletStats.size = 1.0f;
        bulletStats.speed = 4.0f;
        bulletStats.lifetime = 5.0f;
    }
};

struct BulletRoyalSpecterConfig
{
    BulletStats bulletStats;

    BulletRoyalSpecterConfig()
    {
        bulletStats.boostAttackMultiplier = 1.40f;
        bulletStats.boostAttackSpeedMultiplier = 1.0f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.piercing = 1;
        bulletStats.size = 0.9f;
        bulletStats.speed = 4.5f;
        bulletStats.lifetime = 5.0f;
    }
};

struct BulletLusatStaffConfig
{
    BulletStats bulletStats;

    BulletLusatStaffConfig()
    {
        bulletStats.boostAttackMultiplier = 1.35f;
        bulletStats.boostAttackSpeedMultiplier = 1.0f;
        bulletStats.boostCriticalChance = 0.0f;
        bulletStats.boostCriticalDamageMultiplier = 1.0f;

        bulletStats.aoeOnHit = true;
        bulletStats.piercing = 0;
        bulletStats.size = 1.0f;
        bulletStats.speed = 3.5f;
        bulletStats.lifetime = 5.5f;
    }
};