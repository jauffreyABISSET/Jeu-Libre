#include "pch.h"
#include "EnemyFactoryClient.h"

namespace EnemyFactory
{
    Entity* SpawnCapybara(Scene* scene, const XMFLOAT3 pos)
    {
		Entity* enemy = scene->CreateEntity();

		auto* mesh = scene->CreateOBJ("Capybara", "Capybara");

		enemy->AddChild(mesh);

        return enemy;
    }
}
