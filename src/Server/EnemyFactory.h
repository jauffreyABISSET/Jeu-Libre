#pragma once

class Scene;
class Entity;

class EnemyFactory
{
public:
	EnemyFactory() = default;
	~EnemyFactory() = default;

    static Entity* SpawnCapybara(Scene* scene, const XMFLOAT3& pos);
    static Entity* SpawnEnemyShooter(Scene* scene, const XMFLOAT3& pos);
    static Entity* SpawnEnemyRailForward(Scene* scene, const XMFLOAT3& pos);
    static Entity* SpawnEnemyRailBackward(Scene* scene, const XMFLOAT3& pos);
};