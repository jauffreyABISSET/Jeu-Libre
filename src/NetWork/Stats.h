#pragma once

struct BasicStats {
	float basicHeath = 0;
	float basicAttack = 0;
	float basicMoveSpeed = 0;
	float basicAttackSpeed = 0;
	float basicResistance = 0;
	float basicCriticalChance = 0;
	float basicCriticalDamage = 100;
	float basicRegen = 0;
	float basicCooldown = 1;
	float level = 1;
	float experience = 0;
};

struct BoostStats {
	float boostHealth = 1;
	float boostAttack = 1;
	float boostMoveSpeed = 1;
	float boostAttackSpeed = 1;
	float boostResistance = 1;
	float boostRegen = 1;
	float boostCriticalChance = 0;
	float boostCriticalDamage = 0;
	float boostCooldown = 1;
	float boostGlobal = 1;
};

struct CurrentRunStats {
	float totalRunTime = 0.f;
	float totalXp = 0.f;
	int totalEnemiesKilled = 0;
	int difficulty = 0;
};

struct UniqueEffect {
	bool poison = false;
	bool burn = false;
	bool freeze = false;
	bool critical = false;
	bool bounceAttack = false;
	bool pushAttack = false;
	bool deathExplosion = false;
	bool CloneAttack = false;
	bool drainHealth = false;
};

struct BulletStats
{
	float boostAttackMultiplier = 1.0f;
	float boostAttackSpeedMultiplier = 1.0f;
	float boostCriticalChance = 0.0f;
	float boostCriticalDamageMultiplier = 1.0f;

	int piercing = 0;
	float size = 1.0f;
	float speed = 1.0f;
	float lifetime = 5.0f;
	bool homing = false;
	bool aoeOnHit = false;

	UniqueEffect uniqueEffect;
};


struct Stats {
	BasicStats basicStats;
	BoostStats boostStats;
	BulletStats bulletStats;
	UniqueEffect uniqueEffect;

	int totalEnemiesKilled = 0;
	float currentHealth = 0.0f;

	// --- GETTERS ---
	float GetHealth() const {
		return currentHealth;
	}

	float GetMaxHealth() const {
		return basicStats.basicHeath * boostStats.boostHealth;
	}

	float GetAttack() const {
		bool isCritical = Random::GetInt(0, 100) < static_cast<int>(GetCriticalChance());

		if (isCritical) {
			return GetCriticalDamage() * basicStats.basicAttack * boostStats.boostAttack;
		}

		return basicStats.basicAttack * boostStats.boostAttack;
	}

	float GetMoveSpeed() const {
		return basicStats.basicMoveSpeed * boostStats.boostMoveSpeed;
	}

	float GetAttackSpeed() const {
		return basicStats.basicAttackSpeed * boostStats.boostAttackSpeed;
	}

	float GetCriticalChance() const {
		return basicStats.basicCriticalChance + boostStats.boostCriticalChance;
	}

	float GetCriticalDamage() const {
		return basicStats.basicCriticalDamage * boostStats.boostCriticalDamage;
	}

	float GetResistance() const {
		return basicStats.basicResistance * boostStats.boostResistance;
	}

	float GetRegen() const {
		return basicStats.basicRegen * boostStats.boostRegen;
	}

	float GetCooldown() const {
		return basicStats.basicCooldown * boostStats.boostCooldown;
	}

	float GetLevel() const {
		return basicStats.level;
	}

	float GetExperience() const {
		return basicStats.experience;
	}

	int GetTotalEnemiesKilled() const {
		return totalEnemiesKilled;
	}

	float GetBoostHealth() const {
		return boostStats.boostHealth;
	}

	float GetBoostAttack() const {
		return boostStats.boostAttack;
	}

	float GetBoostMoveSpeed() const {
		return boostStats.boostMoveSpeed;
	}

	float GetBoostAttackSpeed() const {
		return boostStats.boostAttackSpeed;
	}

	float GetBoostResistance() const {
		return boostStats.boostResistance;
	}

	float GetBoostRegen() const {
		return boostStats.boostRegen;
	}

	float GetBoostCriticalChance() const {
		return boostStats.boostCriticalChance;
	}

	float GetBoostCriticalDamage() const {
		return boostStats.boostCriticalDamage;
	}

	float GetBoostCooldown() const {
		return boostStats.boostCooldown;
	}

	float GetBoostGlobal() const {
		return boostStats.boostGlobal;
	}

	void SetCurrentHealth(float hp) {
		float maxHp = GetMaxHealth();
		if (hp < 0.f) hp = 0.f;
		if (hp > maxHp) hp = maxHp;
		currentHealth = hp;
	}

	void TakeDamage(float amount, bool useResistance = true) {
		if (amount <= 0.f) return;
		float effective = amount;
		if (useResistance) {
			float resistancePct = GetResistance();

			if (resistancePct < 0.f) resistancePct = 0.f;
			if (resistancePct > 99.0f) resistancePct = 99.0f;

			effective = amount * (1.0f - resistancePct / 100.0f);
			if (effective < 0.f) effective = 0.f;
		}
		currentHealth -= effective;
		if (currentHealth < 0.f) currentHealth = 0.f;
	}

	void Heal(float amount) {
		float healAmount = (amount > 0.f) ? amount : (GetMaxHealth() * 0.10f);
		currentHealth += healAmount;
		float maxHp = GetMaxHealth();
		if (currentHealth > maxHp) currentHealth = maxHp;
	}

	void HealStatic(float amount) {
		currentHealth += amount;
		float maxHp = GetMaxHealth();
		if (currentHealth > maxHp) currentHealth = maxHp;
	}

	void ResetCurrentHealthToMax() {
		currentHealth = GetMaxHealth();
	}

	bool IsDead() const {
		return currentHealth <= 0.f;
	}

	//ADDERS
	void AddHealthBoost(float amountPct) {
		boostStats.boostHealth += (amountPct / 100.0f);
	}
	void AddAttackBoost(float amountPct) {
		boostStats.boostAttack += (amountPct / 100.0f);
	}
	void AddAttackSpeedBoost(float amountPct) {
		boostStats.boostAttackSpeed += (amountPct / 100.0f);
	}
	void AddMovementSpeedBoost(float amountPct) {
		boostStats.boostMoveSpeed += (amountPct / 100.0f);
	}
	void AddCriticalChanceBoost(float amount) {
		boostStats.boostCriticalChance += amount;
	}
	void AddCriticalDamageBoost(float amountPct) {
		boostStats.boostCriticalDamage += (amountPct / 100.0f);
	}
	void AddRegenBoost(float amountPct) {
		boostStats.boostRegen += (amountPct / 100.0f);
	}
	void AddREsistanceBoost(float amountPct) {
		boostStats.boostResistance += (amountPct / 100.0f);
	}
	void AddCooldownBoost(float amountPct) {
		float delta = (amountPct / 100.0f);
		boostStats.boostCooldown *= (1.0f - delta);
	}
	void AddExperience(float amount) {
		basicStats.experience += amount;
	}

	void AddGlobalBoost(float amountPct) {
		float delta = (amountPct / 100.0f);
		boostStats.boostHealth += delta;
		boostStats.boostAttack += delta;
		boostStats.boostMoveSpeed += delta;
		boostStats.boostAttackSpeed += delta;
		boostStats.boostResistance += delta;
		boostStats.boostCriticalChance += delta;
		boostStats.boostRegen += delta;
		boostStats.boostCooldown *= (1.0f - delta);
		boostStats.boostGlobal += delta;
	}

	//REMOVERS
	void RemoveHealthBoost(float amountPct) {
		boostStats.boostHealth -= (amountPct / 100.0f);
	}
	void RemoveAttackBoost(float amountPct) {
		boostStats.boostAttack -= amountPct;
	}
	void RemoveAttackSpeedBoost(float amountPct) {
		boostStats.boostAttackSpeed -= (amountPct / 100.0f);
	}
	void RemoveMovementSpeedBoost(float amountPct) {
		boostStats.boostMoveSpeed -= (amountPct / 100.0f);
	}
	void RemoveCriticalChanceBoost(float amountPct) {
		boostStats.boostCriticalChance -= (amountPct / 100.0f);
	}
	void RemoveCriticalDamageBoost(float amountPct) {
		boostStats.boostCriticalDamage -= (amountPct / 100.0f);
	}
	void RemoveRegenBoost(float amountPct) {
		boostStats.boostRegen -= (amountPct / 100.0f);
	}
	void RemoveREsistanceBoost(float amountPct) {
		boostStats.boostResistance -= (amountPct / 100.0f);
	}
	void RemoveCooldownBoost(float amountPct) {
		float delta = (amountPct / 100.0f);
		float factor = (1.0f - delta);
		if (factor > 0.0f) {
			boostStats.boostCooldown /= factor;
		}
	}
	void RemoveExperience(float amountPct) {
		basicStats.experience -= (amountPct / 100.0f);
	}

	//SETTERS
	void SetHealthBoost(float amount) {
		boostStats.boostHealth = amount;
	}
	void SetAttackBoost(float amount) {
		boostStats.boostAttack = amount;
	}
	void SetAttackSpeedBoost(float amount) {
		boostStats.boostAttackSpeed = amount;
	}
	void SetMovementSpeedBoost(float amount) {
		boostStats.boostMoveSpeed = amount;
	}
	void SetCriticalChanceBoost(float amount) {
		boostStats.boostCriticalChance = amount;
	}
	void SetCriticalDamageBoost(float amount) {
		boostStats.boostCriticalDamage = amount;
	}
	void SetRegenBoost(float amount) {
		boostStats.boostRegen = amount;
	}
	void SetREsistanceBoost(float amount) {
		boostStats.boostResistance = amount;
	}
	void SetCooldownBoost(float amount) {
		boostStats.boostCooldown = amount;
	}
	void SetExperience(float amount) {
		basicStats.experience = amount;
	}

	void SetGlobalBoost(float amount) {
		boostStats.boostGlobal = amount;
		boostStats.boostHealth = amount;
		boostStats.boostAttack = amount;
		boostStats.boostMoveSpeed = amount;
		boostStats.boostAttackSpeed = amount;
		boostStats.boostResistance = amount;
		boostStats.boostCriticalChance = amount;
		boostStats.boostRegen = amount;
		boostStats.boostCooldown = amount;
	}

	//RESETTERS
	void ResetHealthBoost() {
		boostStats.boostHealth = 1;
	}
	void ResetAttackBoost() {
		boostStats.boostAttack = 1;
	}
	void ResetAttackSpeedBoost() {
		boostStats.boostAttackSpeed = 1;
	}
	void ResetMovementSpeedBoost() {
		boostStats.boostMoveSpeed = 1;
	}
	void ResetRegenBoost() {
		boostStats.boostRegen = 1;
	}
	void ResetCriticalChanceBoost() {
		boostStats.boostCriticalChance = 0;
	}
	void ResetCriticalDamageBoost() {
		boostStats.boostCriticalDamage = 0;
	}
	void ResetResistanceBoost() {
		boostStats.boostResistance = 1;
	}
	void ResetCooldownBoost() {
		boostStats.boostCooldown = 1;
	}
	void ResetExperience() {
		basicStats.experience = 0;
	}
	
	void ResetBoosts() {
		boostStats.boostHealth = 1;
		boostStats.boostAttack = 1;
		boostStats.boostMoveSpeed = 1;
		boostStats.boostAttackSpeed = 1;
		boostStats.boostResistance = 1;
		boostStats.boostRegen = 1;
		boostStats.boostCriticalChance = 0;
		boostStats.boostCriticalDamage = 0;
		boostStats.boostCooldown = 1;
		boostStats.boostGlobal = 1;
	}

	void ApplyEndRunBonus(const CurrentRunStats& runStats) {
		AddExperience(runStats.totalXp * 1 + (runStats.difficulty * 0.25));
		totalEnemiesKilled += runStats.totalEnemiesKilled;
	}
};

struct ARCHER
{
	Stats stats;
	ARCHER() {
		stats.basicStats.basicHeath = 50.f;
		stats.basicStats.basicAttack = 5.f;
		stats.basicStats.basicMoveSpeed = 10.f;
		stats.basicStats.basicAttackSpeed = 10.f;
		stats.basicStats.basicResistance = 0.f;
		stats.basicStats.basicRegen = 10.f;
	}
};

struct WARRIOR
{
	Stats stats;
	WARRIOR() {
		stats.basicStats.basicHeath = 100.f;
		stats.basicStats.basicAttack = 10.f;
		stats.basicStats.basicMoveSpeed = 7.5f;
		stats.basicStats.basicAttackSpeed = 5.f;
		stats.basicStats.basicResistance = 15.f;
		stats.basicStats.basicRegen = 15.f;
	}
};

struct HEALER
{
	Stats stats;
	HEALER() {
		stats.basicStats.basicHeath = 60.f;
		stats.basicStats.basicAttack = 5.f;
		stats.basicStats.basicMoveSpeed = 8.f;
		stats.basicStats.basicAttackSpeed = 7.f;
		stats.basicStats.basicResistance = 10.f;
		stats.basicStats.basicRegen = 30.f;
	}
};

struct TANK
{
	Stats stats;
	TANK() {
		stats.basicStats.basicHeath = 150.f;
		stats.basicStats.basicAttack = 5.f;
		stats.basicStats.basicMoveSpeed = 7.f;
		stats.basicStats.basicAttackSpeed = 5.f;
		stats.basicStats.basicResistance = 25.f;
		stats.basicStats.basicRegen = 20.f;
	}
};

struct MAGE
{
	Stats stats;
	MAGE() {
		stats.basicStats.basicHeath = 45.f;
		stats.basicStats.basicAttack = 15.f;
		stats.basicStats.basicMoveSpeed = 5.f;
		stats.basicStats.basicAttackSpeed = 5.f;
		stats.basicStats.basicResistance = 10.f;
		stats.basicStats.basicRegen = 7.5f;
	}
};

struct Capybara
{
	Stats stats;
	Capybara() {
		stats.basicStats.basicHeath = 40.f;
		stats.basicStats.basicAttack = 4.f;
		stats.basicStats.basicMoveSpeed = 6.f;
		stats.basicStats.basicAttackSpeed = 3.f;
		stats.basicStats.basicResistance = 2.f;
		stats.basicStats.basicRegen = 2.f;
	}
};

struct Monkey
{
	Stats stats;
	Monkey() {
		stats.basicStats.basicHeath = 30.f;
		stats.basicStats.basicAttack = 6.f;
		stats.basicStats.basicMoveSpeed = 12.f;
		stats.basicStats.basicAttackSpeed = 8.f;
		stats.basicStats.basicResistance = 5.f;
		stats.basicStats.basicRegen = 5.f;
	}
};

struct Snake
{
	Stats stats;
	Snake() {
		stats.basicStats.basicHeath = 25.f;
		stats.basicStats.basicAttack = 8.f;
		stats.basicStats.basicMoveSpeed = 14.f;
		stats.basicStats.basicAttackSpeed = 12.f;
		stats.basicStats.basicResistance = 0.f;
		stats.basicStats.basicRegen = 3.f;
	}
};

struct Condor
{
	Stats stats;
	Condor() {
		stats.basicStats.basicHeath = 35.f;
		stats.basicStats.basicAttack = 10.f;
		stats.basicStats.basicMoveSpeed = 15.f;
		stats.basicStats.basicAttackSpeed = 10.f;
		stats.basicStats.basicResistance = 5.f;
		stats.basicStats.basicRegen = 1.f;
	}
};

struct Goat
{
	Stats stats;
	Goat() {
		stats.basicStats.basicHeath = 45.f;
		stats.basicStats.basicAttack = 7.f;
		stats.basicStats.basicMoveSpeed = 9.f;
		stats.basicStats.basicAttackSpeed = 6.f;
		stats.basicStats.basicResistance = 10.f;
		stats.basicStats.basicRegen = 4.f;
	}
};

struct Bear
{
	Stats stats;
	Bear() {
		stats.basicStats.basicHeath = 180.f;
		stats.basicStats.basicAttack = 20.f;
		stats.basicStats.basicMoveSpeed = 5.f;
		stats.basicStats.basicAttackSpeed = 3.f;
		stats.basicStats.basicResistance = 20.f;
		stats.basicStats.basicRegen = 10.f;
	}
};

struct Skeleton
{
	Stats stats;
	Skeleton() {
		stats.basicStats.basicHeath = 80.f;
		stats.basicStats.basicAttack = 12.f;
		stats.basicStats.basicMoveSpeed = 6.f;
		stats.basicStats.basicAttackSpeed = 6.f;
		stats.basicStats.basicResistance = 5.f;
		stats.basicStats.basicRegen = 0.f;
	}
};

struct LivingStatue
{
	Stats stats;
	LivingStatue() {
		stats.basicStats.basicHeath = 250.f;
		stats.basicStats.basicAttack = 15.f;
		stats.basicStats.basicMoveSpeed = 3.f;
		stats.basicStats.basicAttackSpeed = 2.f;
		stats.basicStats.basicResistance = 40.f;
		stats.basicStats.basicRegen = 5.f;
	}
};

struct Gost
{
	Stats stats;
	Gost() {
		stats.basicStats.basicHeath = 30.f;
		stats.basicStats.basicAttack = 15.f;
		stats.basicStats.basicMoveSpeed = 12.f;
		stats.basicStats.basicAttackSpeed = 8.f;
		stats.basicStats.basicResistance = 10.f;
		stats.basicStats.basicRegen = 0.f;
	}
};

struct Inventory {
	int potionAmount = 0;
};

enum class Boost {
	SPEEDMOVEMENT1 = 0,
	SPEEDMOVEMENT2 = 1,
	SPEEDMOVEMENT3 = 2,

	FIRERATE1 = 3,
	FIRERATE2 = 4,
	FIRERATE3 = 5,

	DAMAGEBOOST1 = 6,
	DAMAGEBOOST2 = 7,
	DAMAGEBOOST3 = 8,

	HEALTHBOOST1 = 9,
	HEALTHBOOST2 = 10,
	HEALTHBOOST3 = 11,

	SKILLCOOLDOWN1 = 12,
	SKILLCOOLDOWN2 = 13,
	SKILLCOOLDOWN3 = 14,

	CRITCHANCE1 = 15,
	CRITCHANCE2 = 16,
	CRITCHANCE3 = 17,

	CRITDAMAGE1 = 18,
	CRITDAMAGE2 = 19,
	CRITDAMAGE3 = 20,

	UNIQUE_POISON = 21,
	UNIQUE_BURN = 22,
	UNIQUE_FREEZE = 23,
	UNIQUE_CRITICAL = 24,
	UNIQUE_BOUNCEATTACK = 25,
	UNIQUE_PUSHATTACK = 26,
	UNIQUE_DEATHEX = 27,
	UNIQUE_CLONEATTACK = 28,
	UNIQUE_DRAINHEALTH = 29,
};

enum class UniqueBoost {
	Poison = static_cast<int>(Boost::UNIQUE_POISON),
	Burn = static_cast<int>(Boost::UNIQUE_BURN),
	Freeze = static_cast<int>(Boost::UNIQUE_FREEZE),
	Critical = static_cast<int>(Boost::UNIQUE_CRITICAL),
	BounceAttack = static_cast<int>(Boost::UNIQUE_BOUNCEATTACK),
	PushAttack = static_cast<int>(Boost::UNIQUE_PUSHATTACK),
	DeathExplosion = static_cast<int>(Boost::UNIQUE_DEATHEX),
	CloneAttack = static_cast<int>(Boost::UNIQUE_CLONEATTACK),
	DrainHealth = static_cast<int>(Boost::UNIQUE_DRAINHEALTH),
};

struct AllEffects {
	UniqueEffect uniqueEffect;
	std::vector<Boost> boosts;
};
