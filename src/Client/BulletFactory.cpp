#include "pch.h"
#include "BulletFactory.h"

static std::pair<std::string, std::string> BuildBulletObjForBullet(BulletType bulletType)
{
    const std::string base = "../../res/OBJ/Bullets/";
    switch (bulletType)
    {
    case BulletType::BULLETCROOSBOW:         return { "BulletCrosBow", base + "Archer/BulletCrosBow.obj" };
    case BulletType::BULLETLONGBOW:          return { "BulletLongBow", base + "Archer/BulletLongBow.obj" };
    case BulletType::BULLETFASTBOW:          return { "BulletFastBow", base + "Archer/BulletFastBow.obj" };
    case BulletType::BULLETTEMPESTBOW:       return { "BulletTempestBow", base + "Archer/BulletTempestBow.obj" };
    case BulletType::BULLETSPECTRALBOW:      return { "BulletSpectralBow", base + "Archer/BulletSpectralBow.obj" };

    case BulletType::BULLETLONGSWORD:        return { "BulletLongSword", base + "Warrior/BulletLongSword.obj" };
    case BulletType::BULLETBERSERKERSWORD:   return { "BulletBerserkerSword", base + "Warrior/BulletBerserkerSword.obj" };
    case BulletType::BULLETIMPERIALSWORD:    return { "BulletImperialSword", base + "Warrior/BulletImperialSword.obj" };
    case BulletType::BULLETDOOBLEDSWORD:     return { "BulletDoobleSword", base + "Warrior/BulletDoobleSword.obj" };
    case BulletType::BULLETEARTHQUAKESWORD:  return { "BulletEarthquakeSword", base + "Warrior/BulletEarthquakeSword.obj" };

    case BulletType::BULLETSACREDGRIMOIRE:   return { "BulletSacredGrimoire", base + "Healer/BulletSacredGrimoire.obj" };
    case BulletType::BULLETLIGHTNINGGRIMOIRE:return { "BulletLightningGrimoire", base + "Healer/BulletLightningGrimoire.obj" };
    case BulletType::BULLETLIFEGRIMOIRE:     return { "BulletLifeGrimoire", base + "Healer/BulletLifeGrimoire.obj" };
    case BulletType::BULLETSPIRITUALGRIMOIRE:return { "BulletSpiritualGrimoire", base + "Healer/BulletSpiritualGrimoire.obj" };
    case BulletType::BULLETRESURECTIONGRIMOIRE: return { "BulletResurectionGrimoire", base + "Healer/BulletResurectionGrimoire.obj" };

    case BulletType::BULLETHEAVYHAMMER:      return { "BulletHeavyHammer", base + "Tank/BulletHeavyHammer.obj" };
    case BulletType::BULLETWARHAMMER:        return { "BulletWarHammer", base + "Tank/BulletWarHammer.obj" };
    case BulletType::BULLETASSAULTHAMMER:    return { "BulletAssaultHammer", base + "Tank/BulletAssaultHammer.obj" };
    case BulletType::BULLETSACREDHAMMER:     return { "BulletSacredHammer", base + "Tank/BulletSacredHammer.obj" };
    case BulletType::BULLETTITANHAMMER:      return { "BulletTitanHammer", base + "Tank/BulletTitanHammer.obj" };

    case BulletType::BULLETMETORSTAFF:       return { "BulletMeteorStaff", base + "Mage/BulletMeteorStaff.obj" };
    case BulletType::BULLETAZURETAFF:        return { "BulletAzureStaff", base + "Mage/BulletAzureStaff.obj" };
    case BulletType::BULLETPRINCEOFDEATHSTAFF:return { "BulletPrinceOfDeath", base + "Mage/BulletPrinceOfDeath.obj" };
    case BulletType::BULLETROYALSTECTERSTAFF:return { "BulletRoyalSpecterOfCaria", base + "Mage/BulletRoyalSpecterOfCaria.obj" };
    case BulletType::BULLETLUSATSTAFF:       return { "BulletLusatStaff", base + "Mage/BulletLusatStaff.obj" };

    case BulletType::BASICBULLET:            return { "BulletBasic", base + "BasicBullet.obj" };
    default:                             return { "BulletBasic", base + "BasicBullet.obj" };
    }
}

Entity* BulletFactory::SpawnBullet(Scene* scene, BulletType bulletType, const XMFLOAT3 pos, const XMFLOAT4 quat)
{
    if (!scene) return nullptr;

    auto [objName, objPath] = BuildBulletObjForBullet(bulletType);

    auto parts = GeometryFactory::GetOBJ(objName);
    if (parts.empty())
    {
        GeometryFactory::RegisterOBJ(objName.c_str(), objPath.c_str());
    }

    Entity* e = scene->CreateOBJ(objName, objName);
    if (!e)
    {
        std::cerr << "[BulletFactory] CreateOBJ failed for " << objName << " path=" << objPath << "\n";
        return nullptr;
    }

    e->SetName(objName);
    e->m_transform.SetPosition(pos);
    e->m_transform.SetQuat(quat);

    return e;
}