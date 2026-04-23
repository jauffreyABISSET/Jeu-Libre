#include "pch.h"
#include "Item.h"

namespace Itemfactory
{
    static void EnsureOBJRegistered(const std::string& name, const std::string& path)
    {
        auto parts = GeometryFactory::GetOBJ(name);
        if (parts.empty()) {
            GeometryFactory::RegisterOBJ(name, path);
        }
    }

    static std::string GetOBJPathForWeapon(WeaponType w)
    {
        switch (w)
        {
        case WeaponType::LONGBOW:
        case WeaponType::CROOSBOW:
        case WeaponType::FASTBOW:
        case WeaponType::TEMPESTBOW:
        case WeaponType::SPECTRALBOW:
            return "../../res/OBJ/Archer/";
        case WeaponType::LONGSWORD:
        case WeaponType::BERSERKERSWORD:
        case WeaponType::IMPERIALSWORD:
        case WeaponType::DOOBLEDSWORD:
        case WeaponType::EARTHQUAKESWORD:
            return "../../res/OBJ/Warrior/";
        case WeaponType::SACREDGRIMOIRE:
        case WeaponType::LIGHTNINGGRIMOIRE:
        case WeaponType::LIFEGRIMOIRE:
        case WeaponType::SPIRITUALGRIMOIRE:
        case WeaponType::RESURECTIONGRIMOIRE:
            return "../../res/OBJ/Healer/";
        case WeaponType::HEAVYHAMMER:
        case WeaponType::WARHAMMER:
        case WeaponType::ASSAULTHAMMER:
        case WeaponType::SACREDHAMMER:
        case WeaponType::TITANHAMMER:
            return "../../res/OBJ/Tank/";
        case WeaponType::METORSTAFF:
        case WeaponType::AZURETAFF:
        case WeaponType::PRINCEOFDEATHSTAFF:
        case WeaponType::ROYALSTECTERSTAFF:
        case WeaponType::LUSATSTAFF:
            return "../../res/OBJ/Mage/";
        default:
            return "../../res/OBJ/";
        }
    }

    Entity* Item::GetSpecificWeapon(Scene* scene, XMFLOAT3 pos, WeaponType name)
    {
        std::string objName;
        std::string textureName;
        switch (name)
        {
        case WeaponType::LONGBOW:
            objName = "LongBow";
            textureName = "LongBow";
            break;
        case WeaponType::CROOSBOW:
            objName = "CrosBow";
            textureName = "CrosBow";
            break;
        case WeaponType::FASTBOW:
            objName = "FastBow";
            textureName = "FastBow";
            break;
        case WeaponType::TEMPESTBOW:
            objName = "TempestBow";
            textureName = "TempestBow";
            break;
        case WeaponType::SPECTRALBOW:
            objName = "SpectralBow";
            textureName = "SpectralBow";
            break;
        case WeaponType::LONGSWORD:
            objName = "LongSword";
            textureName = "LongSword";
            break;
        case WeaponType::BERSERKERSWORD:
            objName = "BerserkerSword";
            textureName = "BerserkerSword";
            break;
        case WeaponType::IMPERIALSWORD:
            objName = "ImperialSword";
            textureName = "ImperialSword";
            break;
        case WeaponType::DOOBLEDSWORD:
            objName = "DoobleSword";
            textureName = "DoobleSword";
            break;
        case WeaponType::EARTHQUAKESWORD:
            objName = "EarthquakeSword";
            textureName = "EarthquakeSword";
            break;
        case WeaponType::SACREDGRIMOIRE:
            objName = "SacredGrimoire";
            textureName = "SacredGrimoire";
            break;
        case WeaponType::LIGHTNINGGRIMOIRE:
            objName = "LightningGrimoire";
            textureName = "LightningGrimoire";
            break;
        case WeaponType::LIFEGRIMOIRE:
            objName = "LifeGrimoire";
            textureName = "LifeGrimoire";
            break;
        case WeaponType::SPIRITUALGRIMOIRE:
            objName = "SpiritualGrimoire";
            textureName = "SpiritualGrimoire";
            break;
        case WeaponType::RESURECTIONGRIMOIRE:
            objName = "ResurectionGrimoire";
            textureName = "ResurectionGrimoire";
            break;
        case WeaponType::HEAVYHAMMER:
            objName = "HeavyHammer";
            textureName = "HeavyHammer";
            break;
        case WeaponType::WARHAMMER:
            objName = "WarHammer";
            textureName = "WarHammer";
            break;
        case WeaponType::ASSAULTHAMMER:
            objName = "AssaultHammer";
            textureName = "AssaultHammer";
            break;
        case WeaponType::SACREDHAMMER:
            objName = "SacredHammer";
            textureName = "SacredHammer";
            break;
        case WeaponType::TITANHAMMER:
            objName = "TitanHammer";
            textureName = "TitanHammer";
            break;
        case WeaponType::METORSTAFF:
            objName = "MeteorStaff";
            textureName = "MeteorStaff";
            break;
        case WeaponType::AZURETAFF:
            objName = "AzureStaff";
            textureName = "AzureStaff";
            break;
        case WeaponType::PRINCEOFDEATHSTAFF:
            objName = "PrinceOfDeath";
            textureName = "PrinceOfDeath";
            break;
        case WeaponType::ROYALSTECTERSTAFF:
            objName = "RoyalSpecterOfCaria";
            textureName = "RoyalSpecterOfCaria";
            break;
        case WeaponType::LUSATSTAFF:
            objName = "LusatStaff";
            textureName = "LusatStaff";
            break;
        case WeaponType::NONE:
            std::cerr << "Weapon::NONE does not correspond to a specific weapon.\n";
            return nullptr;
        default:
            std::cerr << "Unknown weapon name: " << static_cast<int>(name) << "\n";
            return nullptr;
        }

        if (objName.empty())
        {
            std::cerr << "GetSpecificWeapon: empty objName for weapon " << static_cast<int>(name) << "\n";
            return nullptr;
        }

        std::string basePath = GetOBJPathForWeapon(name);
        EnsureOBJRegistered(objName, basePath + objName + ".obj");

        Entity* weapon = scene->CreateOBJ(objName, textureName);
        if (!weapon)
        {
            std::cerr << "GetSpecificWeapon: CreateOBJ failed for '" << objName << "' (texture='" << textureName << "')\n";
            return nullptr;
        }

        weapon->m_transform.SetPosition(pos);

        return weapon;
    }

    void Item::SpawnHealthPotion(Scene* scene, XMFLOAT3 pos)
    {
        EnsureOBJRegistered("HealthPotion", "../../res/OBJ/Items/HealthPotion.obj");
        Entity* potion = scene->CreateOBJ("HealthPotion", "HealthPotion");
        if (!potion) {
            std::cerr << "SpawnHealthPotion: CreateOBJ failed for HealthPotion\n";
            return;
        }
        potion->m_transform.SetPosition(pos);
    }

    Entity* Item::SpawnWeapon(Scene* scene, XMFLOAT3 pos, PlayerClass playerClass)
    {
        Entity* weapon = nullptr;

        int pick_index = Random::GetInt(0, 4);

        switch (playerClass)
        {
        case PlayerClass::ARCHER:
        {
            std::vector<WeaponType> bowNames = {
                WeaponType::LONGBOW, WeaponType::CROOSBOW, WeaponType::FASTBOW,
                WeaponType::TEMPESTBOW, WeaponType::SPECTRALBOW
            };
            if (pick_index >= 0) {
                WeaponType selected = bowNames[pick_index];
                switch (selected)
                {
                case WeaponType::LONGBOW:
                    EnsureOBJRegistered("LongBow", "../../res/OBJ/Archer/LongBow.obj");
                    weapon = scene->CreateOBJ("LongBow", "Longbow");
                    break;
                case WeaponType::CROOSBOW:
                    EnsureOBJRegistered("CrosBow", "../../res/OBJ/Archer/CrosBow.obj");
                    weapon = scene->CreateOBJ("CrosBow", "CrosBow");
                    break;
                case WeaponType::FASTBOW:
                    EnsureOBJRegistered("FastBow", "../../res/OBJ/Archer/FastBow.obj");
                    weapon = scene->CreateOBJ("FastBow", "FastBow");
                    break;
                case WeaponType::TEMPESTBOW:
                    EnsureOBJRegistered("TempestBow", "../../res/OBJ/Archer/TempestBow.obj");
                    weapon = scene->CreateOBJ("TempestBow", "TempestBow");
                    break;
                case WeaponType::SPECTRALBOW:
                    EnsureOBJRegistered("SpectralBow", "../../res/OBJ/Archer/SpectralBow.obj");
                    weapon = scene->CreateOBJ("SpectralBow", "SpectralBow");
                    break;
                default:
                    break;
                }
            }
            break;
        }
        case PlayerClass::WARRIOR:
        {
            std::vector<WeaponType> swordNames = {
                WeaponType::EARTHQUAKESWORD, WeaponType::DOOBLEDSWORD,
                WeaponType::IMPERIALSWORD, WeaponType::BERSERKERSWORD,
                WeaponType::LONGSWORD
            };
            if (pick_index >= 0) {
                WeaponType selected = swordNames[pick_index];
                switch (selected)
                {
                case WeaponType::LONGSWORD:
                    EnsureOBJRegistered("LongSword", "../../res/OBJ/Warrior/LongSword.obj");
                    weapon = scene->CreateOBJ("LongSword", "LongSword");
                    break;
                case WeaponType::BERSERKERSWORD:
                    EnsureOBJRegistered("BerserkerSword", "../../res/OBJ/Warrior/BerserkerSword.obj");
                    weapon = scene->CreateOBJ("BerserkerSword", "BerserkerSword");
                    break;
                case WeaponType::IMPERIALSWORD:
                    EnsureOBJRegistered("ImperialSword", "../../res/OBJ/Warrior/ImperialSword.obj");
                    weapon = scene->CreateOBJ("ImperialSword", "ImperialSword");
                    break;
                case WeaponType::DOOBLEDSWORD:
                    EnsureOBJRegistered("DoobleSword", "../../res/OBJ/Warrior/DoobleSword.obj");
                    weapon = scene->CreateOBJ("DoobleSword", "DoobleSword");
                    break;
                case WeaponType::EARTHQUAKESWORD:
                    EnsureOBJRegistered("EarthquakeSword", "../../res/OBJ/Warrior/EarthquakeSword.obj");
                    weapon = scene->CreateOBJ("EarthquakeSword", "EarthquakeSword");
                    break;
                default:
                    break;
                }
            }
            break;
        }
        case PlayerClass::HEALER:
        {
            std::vector<WeaponType> grimoireNames = {
                WeaponType::SACREDGRIMOIRE, WeaponType::LIGHTNINGGRIMOIRE,
                WeaponType::LIFEGRIMOIRE, WeaponType::SPIRITUALGRIMOIRE,
                WeaponType::RESURECTIONGRIMOIRE
            };
            if (pick_index >= 0) {
                WeaponType selected = grimoireNames[pick_index];
                switch (selected)
                {
                case WeaponType::SACREDGRIMOIRE:
                    EnsureOBJRegistered("SacredGrimoire", "../../res/OBJ/Healer/SacredGrimoire.obj");
                    weapon = scene->CreateOBJ("SacredGrimoire", "SacredGrimoire");
                    break;
                case WeaponType::LIGHTNINGGRIMOIRE:
                    EnsureOBJRegistered("LightningGrimoire", "../../res/OBJ/Healer/LightningGrimoire.obj");
                    weapon = scene->CreateOBJ("LightningGrimoire", "LightningGrimoire");
                    break;
                case WeaponType::LIFEGRIMOIRE:
                    EnsureOBJRegistered("LifeGrimoire", "../../res/OBJ/Healer/LifeGrimoire.obj");
                    weapon = scene->CreateOBJ("LifeGrimoire", "LifeGrimoire");
                    break;
                case WeaponType::SPIRITUALGRIMOIRE:
                    EnsureOBJRegistered("SpiritualGrimoire", "../../res/OBJ/Healer/SpiritualGrimoire.obj");
                    weapon = scene->CreateOBJ("SpiritualGrimoire", "SpiritualGrimoire");
                    break;
                case WeaponType::RESURECTIONGRIMOIRE:
                    EnsureOBJRegistered("ResurectionGrimoire", "../../res/OBJ/Healer/ResurectionGrimoire.obj");
                    weapon = scene->CreateOBJ("ResurectionGrimoire", "ResurectionGrimoire");
                    break;
                default:
                    break;
                }
            }
            break;
        }
        case PlayerClass::TANK:
        {
            std::vector<WeaponType> hammerNames = {
                WeaponType::HEAVYHAMMER, WeaponType::WARHAMMER,
                WeaponType::ASSAULTHAMMER, WeaponType::SACREDHAMMER,
                WeaponType::TITANHAMMER
            };
            if (pick_index >= 0) {
                WeaponType selected = hammerNames[pick_index];
                switch (selected)
                {
                case WeaponType::HEAVYHAMMER:
                    EnsureOBJRegistered("HeavyHammer", "../../res/OBJ/Tank/HeavyHammer.obj");
                    weapon = scene->CreateOBJ("HeavyHammer", "HeavyHammer");
                    break;
                case WeaponType::WARHAMMER:
                    EnsureOBJRegistered("WarHammer", "../../res/OBJ/Tank/WarHammer.obj");
                    weapon = scene->CreateOBJ("WarHammer", "WarHammer");
                    break;
                case WeaponType::ASSAULTHAMMER:
                    EnsureOBJRegistered("AssaultHammer", "../../res/OBJ/Tank/AssaultHammer.obj");
                    weapon = scene->CreateOBJ("AssaultHammer", "AssaultHammer");
                    break;
                case WeaponType::SACREDHAMMER:
                    EnsureOBJRegistered("SacredHammer", "../../res/OBJ/Tank/SacredHammer.obj");
                    weapon = scene->CreateOBJ("SacredHammer", "SacredHammer");
                    break;
                case WeaponType::TITANHAMMER:
                    EnsureOBJRegistered("TitanHammer", "../../res/OBJ/Tank/TitanHammer.obj");
                    weapon = scene->CreateOBJ("TitanHammer", "TitanHammer");
                    break;
                default:
                    break;
                }
            }
            break;
        }
        case PlayerClass::MAGE:
        {
            std::vector<WeaponType> staffNames = {
                WeaponType::METORSTAFF, WeaponType::AZURETAFF,
                WeaponType::PRINCEOFDEATHSTAFF, WeaponType::ROYALSTECTERSTAFF,
                WeaponType::LUSATSTAFF
            };
            if (pick_index >= 0) {
                WeaponType selected = staffNames[pick_index];
                switch (selected)
                {
                case WeaponType::METORSTAFF:
                    EnsureOBJRegistered("MeteorStaff", "../../res/OBJ/Mage/MeteorStaff.obj");
                    weapon = scene->CreateOBJ("MeteorStaff", "MeteorStaff");
                    break;
                case WeaponType::AZURETAFF:
                    EnsureOBJRegistered("AzureStaff", "../../res/OBJ/Mage/AzureStaff.obj");
                    weapon = scene->CreateOBJ("AzureStaff", "AzureStaff");
                    break;
                case WeaponType::PRINCEOFDEATHSTAFF:
                    EnsureOBJRegistered("PrinceOfDeath", "../../res/OBJ/Mage/PrinceOfDeath.obj");
                    weapon = scene->CreateOBJ("PrinceOfDeath", "PrinceOfDeath");
                    break;
                case WeaponType::ROYALSTECTERSTAFF:
                    EnsureOBJRegistered("RoyalSpecterOfCaria", "../../res/OBJ/Mage/RoyalSpecterOfCaria.obj");
                    weapon = scene->CreateOBJ("RoyalSpecterOfCaria", "RoyalSpecterOfCaria");
                    break;
                case WeaponType::LUSATSTAFF:
                    EnsureOBJRegistered("LusatStaff", "../../res/OBJ/Mage/LusatStaff.obj");
                    weapon = scene->CreateOBJ("LusatStaff", "LusatStaff");
                    break;
                default:
                    break;
                }
            }
            break;
        }
        default:
            break;
        }

        if (weapon)
        {
            weapon->m_transform.SetPosition(pos);
            weapon->m_transform.SetScale(1.0f); 

            Player* localPlayer = GameManager::GetInstance()->GetAppManager().GetApp()->GetAppInstance<AppClient>()->GetLocalPlayer();
            Entity* playerEntity = localPlayer->GetEntity();
            if (playerEntity)
            {
                auto* ev = weapon->AddComponent<ComponentEvent>();
                ev->SetTrigger(playerEntity);
                ev->SetDistanceToTrigger(0.5f);
                weapon->GetComponent<ComponentEvent>()->SetEventEnter([weapon, localPlayer]() {
                    localPlayer->SwitchWepon(weapon);
                }, 1);
            }
            return weapon;
        }
    }

    void Item::SpawnChest(Scene* scene, XMFLOAT3 pos)
    {
        AppClient* app = GameManager::GetInstance()->GetAppManager().GetApp()->GetAppInstance<AppClient>();
        if (!app) {
            std::cerr << "Item::SpawnChest - AppClient null\n";
            return;
        }

        Entity* chest = scene->CreateEntity();

        chest->SetName("Chest");
        chest->m_transform.SetPosition(pos);

        EnsureOBJRegistered("Chest", "../../res/OBJ/Chest/Chest.obj");
        Entity* chestMesh = scene->CreateOBJ("Chest", "Chest");
        chestMesh->m_transform.SetPosition(pos);

        chest->AddChild(chestMesh);

        if (auto* mr = chestMesh->GetComponent<ComponentMeshRenderer>()) {
            mr->SetVisible(true);
        }

        auto* ev = chest->AddComponent<ComponentEvent>();
        ev->SetTrigger(app->GetLocalPlayer()->GetEntity());
        ev->SetDistanceToTrigger(5.f);
        ev->SetEventEnter([chest]() {
            SceneManager& sm = GameManager::GetInstance()->GetSceneManager();

            sm.SetSceneActive<UISelectReward>(true);
            sm.GetScene<UISelectReward>()->RefreshTexts();

            bool anyUIOpen = sm.IsSceneActive<UIPlayerInfo>() ||
                sm.IsSceneActive<UISelectReward>();

            ShowMouseCursor(anyUIOpen);
            LockMouseCursor(!anyUIOpen);

            chest->Destroy();
        }, 1);

        Entity* playerEntity = app->GetLocalPlayer()->GetEntity();
        Scene* cur = GameManager::GetInstance()->GetSceneManager().GetCurrentScene();

        bool chestInScene = false;

        for (Entity* e : cur->GetEntitiesOfThisScene())
            if (e == chest)
            { chestInScene = true; break; }

        }
    }

