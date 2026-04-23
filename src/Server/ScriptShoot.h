#pragma once
#include "Script.h"

class ScriptShoot : public Script
{
	Entity* m_bullet = nullptr;
	bool m_shooting = false;
	NetMsg m_shootScene = NetMsg::Unknown;

	float m_bulletIgnoreDelay = 0.25f;
	float m_bulletIgnoreTimer = 0.f;
	bool m_bulletColliderAdded = false;
	float m_forwardOffset = 1.5f;
	uint32_t m_netId;
public:
	ScriptShoot() = default;
	~ScriptShoot() override = default;

	void Init() override;
	void Update(float dt) override;
	void SpawnBullet();

	void OnCollisionEnter(Entity* other) override;

	void Shoot(NetMsg scene);
	Entity* CreateBulletEntity(Scene* scene, BulletType bbulletType, const XMFLOAT3 pos, const XMFLOAT4 quat);

	std::unique_ptr<Script> Clone() const override;
};