#pragma once
#include "pch.h"

class BulletFactory
{
public:
    static Entity* SpawnBullet(Scene* scene, BulletType bulletType, const XMFLOAT3 pos, const XMFLOAT4 quat);
};