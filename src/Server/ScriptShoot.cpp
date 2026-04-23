#include "pch.h"
#include "ScriptShoot.h"

void ScriptShoot::Shoot(NetMsg scene)
{
    m_shootScene = scene;
    m_shooting = true;

}

void ScriptShoot::Init()
{

}

static std::pair<std::string, std::string> BuildBulletObjForBullet(BulletType b)
{
    const std::string base = "../../res/OBJ/Bullets/";
    switch (b)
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
    default:                                 return { "BulletBasic", base + "BasicBullet.obj" };
    }
}

static BulletType WeaponToBullet(WeaponType weapon)
{
    switch (weapon)
    {
    // Archer bows
    case WeaponType::CROOSBOW:   return BulletType::BULLETCROOSBOW;
    case WeaponType::LONGBOW:    return BulletType::BULLETLONGBOW;
    case WeaponType::FASTBOW:    return BulletType::BULLETFASTBOW;
    case WeaponType::TEMPESTBOW: return BulletType::BULLETTEMPESTBOW;
    case WeaponType::SPECTRALBOW:return BulletType::BULLETSPECTRALBOW;

    // Warrior swords
    case WeaponType::LONGSWORD:        return BulletType::BULLETLONGSWORD;
    case WeaponType::BERSERKERSWORD:   return BulletType::BULLETBERSERKERSWORD;
    case WeaponType::IMPERIALSWORD:    return BulletType::BULLETIMPERIALSWORD;
    case WeaponType::DOOBLEDSWORD:     return BulletType::BULLETDOOBLEDSWORD;
    case WeaponType::EARTHQUAKESWORD:  return BulletType::BULLETEARTHQUAKESWORD;

    // Healer grimoires
    case WeaponType::SACREDGRIMOIRE:   return BulletType::BULLETSACREDGRIMOIRE;
    case WeaponType::LIGHTNINGGRIMOIRE:return BulletType::BULLETLIGHTNINGGRIMOIRE;
    case WeaponType::LIFEGRIMOIRE:     return BulletType::BULLETLIFEGRIMOIRE;
    case WeaponType::SPIRITUALGRIMOIRE:return BulletType::BULLETSPIRITUALGRIMOIRE;
    case WeaponType::RESURECTIONGRIMOIRE: return BulletType::BULLETRESURECTIONGRIMOIRE;

    // Tank hammers
    case WeaponType::HEAVYHAMMER:      return BulletType::BULLETHEAVYHAMMER;
    case WeaponType::WARHAMMER:        return BulletType::BULLETWARHAMMER;
    case WeaponType::ASSAULTHAMMER:    return BulletType::BULLETASSAULTHAMMER;
    case WeaponType::SACREDHAMMER:     return BulletType::BULLETSACREDHAMMER;
    case WeaponType::TITANHAMMER:      return BulletType::BULLETTITANHAMMER;

    // Mage staffs
    case WeaponType::METORSTAFF:       return BulletType::BULLETMETORSTAFF;
    case WeaponType::AZURETAFF:        return BulletType::BULLETAZURETAFF;
    case WeaponType::PRINCEOFDEATHSTAFF:return BulletType::BULLETPRINCEOFDEATHSTAFF;
    case WeaponType::ROYALSTECTERSTAFF:return BulletType::BULLETROYALSTECTERSTAFF;
    case WeaponType::LUSATSTAFF:       return BulletType::BULLETLUSATSTAFF;

    case WeaponType::NONE:             return BulletType::BASICBULLET;
    default:                           return BulletType::BASICBULLET;
    }
}

static void SetStatsBullet(Entity* bulletEntity, ScriptStats* ownerStats)
{
    if (!bulletEntity || !ownerStats) return;
    ScriptStats* bulletStats = bulletEntity->AddScript<ScriptStats>();
    
	bulletEntity->SetName(ownerStats->GetClassTypeName() + "Bullet");
	bulletEntity->GetScript<ScriptStats>()->SetClass(ownerStats->GetBulletClass());
}

Entity* ScriptShoot::CreateBulletEntity(Scene* scene, BulletType bulletType, const XMFLOAT3 pos, const XMFLOAT4 quat)
{
    if (!scene) return nullptr;

    auto [objName, objPath] = BuildBulletObjForBullet(bulletType);

    auto parts = GeometryFactory::GetOBJ(objName);
    if (parts.empty())
    {
        GeometryFactory::RegisterOBJ(objName.c_str(), objPath.c_str());
    }

    Entity* e = scene->CreateOBJ(objName, objName);
    if (e)
    {
        e->SetName(objName);
        e->m_transform.SetPosition(pos);
        e->m_transform.SetQuat(quat);

        return e;
    }

    return nullptr;
}

void ScriptShoot::Update(float dt)
{
    if (m_shooting == true)
        SpawnBullet();

    m_shooting = false;
}

void ScriptShoot::SpawnBullet()
{
    Scene* current = nullptr;
    if (m_pEntity)
        current = m_pEntity->GetScene();

    if (!current)
        current = GameManager::GetInstance()->GetSceneManager().GetCurrentScene();

    if (!current) {
        std::cerr << "[ScriptShoot] SpawnBullet: no scene available for shooter entityID="
                  << (m_pEntity ? m_pEntity->GetID() : -1) << "\n";
        m_shooting = false;
        return;
    }

	BulletType bulletType = BulletType::BASICBULLET;
    if (m_pEntity->HasScript<ScriptStats>())
    {
        ScriptStats* stats = m_pEntity->GetScript<ScriptStats>();
        WeaponType weapon = stats->GetEquipedWeapon();
        bulletType = WeaponToBullet(weapon);
    }

    XMFLOAT3 pos = m_pEntity->m_transform.GetPositionForward(m_forwardOffset);
    XMFLOAT4 dir = m_pEntity->m_transform.GetQuat();

    Scene* shooterScene = m_pEntity ? m_pEntity->GetScene() : nullptr;
    Scene* currentScene = current;
    std::cerr << "[SpawnBullet] shooterID=" << (m_pEntity ? m_pEntity->GetID() : -1)
              << " shooterScene=" << static_cast<const void*>(shooterScene)
              << " currentScene=" << static_cast<const void*>(currentScene) << "\n";

    Entity* createdEnt = CreateBulletEntity(current, bulletType, pos, dir);

    if (createdEnt) {
        std::cerr << "[SpawnBullet] createdEnt id=" << createdEnt->GetID()
                  << " name=" << createdEnt->GetName()
                  << " entScene=" << static_cast<const void*>(createdEnt->GetScene()) << "\n";
        if (m_pEntity && m_pEntity->HasScript<ScriptStats>())
        {
            ScriptStats* ownerStats = m_pEntity->GetScript<ScriptStats>();
            if (ownerStats)
            {
				SetStatsBullet(createdEnt, ownerStats);
            }
        }

        if (AppServer::Get())
        {
            uint32_t netId = AppServer::Get()->RegisterNetEntity(createdEnt);

            AppServer::Get()->BroadcastProjectileSpawn(
                m_shootScene,
                netId,
                bulletType,
                pos,
                dir
            );

            createdEnt->AddScript(std::make_unique<ScriptProjectile>());
            createdEnt->GetScript<ScriptProjectile>()->SetNetId(netId);
            
        }
    }

     {
        Scene* scene = current;
        std::cerr << "[DEBUG] createdEnt id=" << createdEnt->GetID() << " name=" << createdEnt->GetName()
                  << " scenePtr=" << scene << "\n";

        auto ents = scene->GetEntitiesOfThisScene();
        for (Entity* e : ents) {
            if (!e) continue;
            if (e->GetName().find("Capybara") != std::string::npos ||
                e->GetName().rfind("Enemy", 0) == 0) 
            {
				bool hasBox = e->HasComponent<ComponentBoxCollider>();
				bool hasCollider = e->HasComponent<ComponentCollider>();
                std::cerr << "[DEBUG] Enemy candidate id=" << e->GetID() << " name=" << e->GetName()
                          << " scenePtr=" << e->GetScene()
                          << " hasBox=" << (hasBox)
                          << " hasCollider=" << (hasCollider)
                          << " hasStats=" << (e->HasScript<ScriptStats>() ? "yes":"no") << "\n";
            }
        }
    }

   m_shooting = false;
}

void ScriptShoot::OnCollisionEnter(Entity* other)
{
    (void)other;
}

std::unique_ptr<Script> ScriptShoot::Clone() const
{
    return std::make_unique<ScriptShoot>(*this);
}