#pragma once

namespace Itemfactory
{
	class Item final
	{
	public:
		static Entity* GetSpecificWeapon(Scene* scene, XMFLOAT3 pos, WeaponType name);
		static void SpawnHealthPotion(Scene* scene, XMFLOAT3 pos);
		static Entity* SpawnWeapon(Scene* scene, XMFLOAT3 pos, PlayerClass playerClass = PlayerClass::NONE);
		static void SpawnChest(Scene* scene, XMFLOAT3 pos);
	};
}


