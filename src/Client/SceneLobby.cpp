#include "pch.h"
#include "SceneLobby.h"
#include "UIStartRun.h"

void OpenUIStartRun() {
	SceneManager& sm = GameManager::GetInstance()->GetSceneManager();
    
    sm.SetSceneActive<UIStartRun>(true);

    bool anyUIOpen = sm.IsSceneActive<UISelectClass>() ||
        sm.IsSceneActive<UIPlayerInfo>() ||
        sm.IsSceneActive<UISkillTree>() ||
        sm.IsSceneActive<UIStartRun>();

    ShowMouseCursor(anyUIOpen);
    LockMouseCursor(!anyUIOpen);
}

void CloseUIStartRun() {
    SceneManager& sm = GameManager::GetInstance()->GetSceneManager();

    sm.SetSceneActive<UIStartRun>(false);
    sm.SetSceneActive<UIPlayerInfo>(false);
    sm.SetSceneActive<UISkillTree>(false);

    bool anyUIOpen = sm.IsSceneActive<UISelectClass>() ||
        sm.IsSceneActive<UIPlayerInfo>() ||
        sm.IsSceneActive<UISkillTree>() ||
        sm.IsSceneActive<UIStartRun>();

    ShowMouseCursor(anyUIOpen);
    LockMouseCursor(!anyUIOpen);
}

void OpenUISelectClass() {
    SceneManager& sm = GameManager::GetInstance()->GetSceneManager();

    sm.SetSceneActive<UISelectClass>(true);

    bool anyUIOpen = sm.IsSceneActive<UISelectClass>() ||
        sm.IsSceneActive<UIPlayerInfo>() ||
        sm.IsSceneActive<UISkillTree>() ||
        sm.IsSceneActive<UIStartRun>();

    ShowMouseCursor(anyUIOpen);
    LockMouseCursor(!anyUIOpen);
}

void CloseUISelectClass() {
    SceneManager& sm = GameManager::GetInstance()->GetSceneManager();

    sm.SetSceneActive<UISelectClass>(false);

    bool anyUIOpen = sm.IsSceneActive<UISelectClass>() ||
        sm.IsSceneActive<UIPlayerInfo>() ||
        sm.IsSceneActive<UISkillTree>() ||
        sm.IsSceneActive<UIStartRun>();

    ShowMouseCursor(anyUIOpen);
    LockMouseCursor(!anyUIOpen);
}

void OpenUISkillTree() {
    SceneManager& sm = GameManager::GetInstance()->GetSceneManager();

    sm.SetSceneActive<UISkillTree>(true);

    bool anyUIOpen = sm.IsSceneActive<UISelectClass>() ||
        sm.IsSceneActive<UIPlayerInfo>() ||
        sm.IsSceneActive<UISkillTree>() ||
        sm.IsSceneActive<UIStartRun>();

    ShowMouseCursor(anyUIOpen);
    LockMouseCursor(!anyUIOpen);
}

void CloseUISkillTree() {
    SceneManager& sm = GameManager::GetInstance()->GetSceneManager();

    sm.SetSceneActive<UISkillTree>(false);

    bool anyUIOpen = sm.IsSceneActive<UISelectClass>() ||
        sm.IsSceneActive<UIPlayerInfo>() ||
        sm.IsSceneActive<UISkillTree>() ||
        sm.IsSceneActive<UIStartRun>();

    ShowMouseCursor(anyUIOpen);
    LockMouseCursor(!anyUIOpen);
}

void Lobby::Init()
{
    m_gm = GameManager::GetInstance();
    m_sm = &m_gm->GetSceneManager();
    m_em = &m_gm->GetEntityManager();
    m_lm = &m_gm->GetLightManager();

    m_player = new Player(PlayerClass::NONE);
    m_player->GetEntity()->AddScript<ScriptCamera>();
    m_player->GetEntity()->AddScript<PlayerInputs>();
    m_player->GetEntity()->AddScript<ScriptWeapon>();
    m_player->GetEntity()->AddScript<ScriptHUI>();
	m_player->GetEntity()->AddComponent<ComponentBoxCollider>();
	m_player->GetEntity()->AddComponent<ComponentCollider>();

    AppClient::GetAppClient()->SetLocalPlayer(m_player);

    m_sm->SetSceneActive<UISelectClass>(true);
    m_sm->SetSceneActive<UIPlayerInfo>(true);
    m_sm->SetSceneActive<UISkillTree>(true);
    m_sm->SetSceneActive<UIStartRun>(true);

    m_sm->SetSceneActive<UIPlayerInfo>(false);
    m_sm->SetSceneActive<UISkillTree>(false);
    m_sm->SetSceneActive<UIStartRun>(false);

    bool anyUIOpen = m_sm->IsSceneActive<UISelectClass>() ||
        m_sm->IsSceneActive<UIPlayerInfo>() ||
        m_sm->IsSceneActive<UISkillTree>() ||
        m_sm->IsSceneActive<UIStartRun>();

    ShowMouseCursor(anyUIOpen);
    LockMouseCursor(!anyUIOpen);

    // ===== MONTAGNE =====
    Entity* map = CreateOBJ("Mountain", "Mountain");

    // ===== HOUSE1 =====
    Entity* house1 = CreateOBJ("House1", "Houses");

    house1->m_transform.SetWorldRotation(XMFLOAT4(0.f, cos(45), 0.f, cos(45)));

    for (Entity* part : house1->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            if (part->GetName() == "Roof_Left")
                part->m_transform.SetLocalRotation(XMFLOAT4(0.7071f * 2, 0.f, 0.f, 0.7071f));
            if (part->GetName() == "Roof_Right")
                part->m_transform.SetLocalRotation(XMFLOAT4(-0.7071f * 2, 0.f, 0.f, 0.7071f));
        }
    }

    // ===== HOUSE2 =====
    Entity* house2 = CreateOBJ("House2", "Houses");

    house2->m_transform.SetWorldRotation(XMFLOAT4(0.f, cos(90), 0.f, cos(90)));

    for (Entity* part : house2->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            if (part->GetName() == "Roof_Left")
                part->m_transform.SetLocalRotation(XMFLOAT4(0.7071f * 2, 0.f, 0.f, 0.7071f));
            if (part->GetName() == "Roof_Right")
                part->m_transform.SetLocalRotation(XMFLOAT4(-0.7071f * 2, 0.f, 0.f, 0.7071f));

            if (part->GetName() == "Stairs_") {
                part->m_transform.SetLocalRotation(XMFLOAT4(-0.7071f * 2, 0.f, 0.f, 0.7071f));
                part->m_transform.SetScale(1.f, 1.5f, 0.5f);
            }
        }
    }

    //// ===== HOUSE3 =====
    Entity* house3 = CreateOBJ("House3", "Houses");

    house3->m_transform.SetWorldRotation(XMFLOAT4(0.f, 0.7071f, 0.f, 0.7071f));

    for (Entity* part : house3->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            if (part->GetName() == "Roof_Right")
                part->m_transform.SetLocalRotation(XMFLOAT4(-0.7071f * 2, 0.f, 0.f, 0.7071f));
            if (part->GetName().rfind("Roof_Left", 0) == 0)
                part->m_transform.SetLocalRotation(XMFLOAT4(0.7071f * 2, 0.f, 0.f, 0.7071f));
        }
    }

    //// ===== HOUSE4 =====
    Entity* house4 = CreateOBJ("House4", "Houses");

    house4->m_transform.SetWorldRotation(XMFLOAT4(0.f, 0.7071f, 0.f, 0.7071f));

    for (Entity* part : house4->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            if (part->GetName() == "Roof_Left")
                part->m_transform.SetLocalRotation(XMFLOAT4( 0.0f, 0.0f, 0.7071f * 2, 0.7071f));
            if (part->GetName() == "Roof_Right")
                part->m_transform.SetLocalRotation(XMFLOAT4( 0.0f, 0.f, -0.7071f * 2, 0.7071f));

        }
    }

    //// ===== HOUSE5 =====
    Entity* house5 = CreateOBJ("House5", "Houses");

    house5->m_transform.SetWorldRotation(XMFLOAT4(0.f, 0.7071f, 0.f, 0.7071f));

    for (Entity* part : house5->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            if (part->GetName() == "Roof_Left")
                part->m_transform.SetLocalRotation(XMFLOAT4(-0.7071f * 2, 0.f, 0.f, 0.7071f));
            if (part->GetName() == "Roof_Right")
                part->m_transform.SetLocalRotation(XMFLOAT4(0.7071f * 2, 0.f, 0.f, 0.7071f));
        }
    }

    //// ===== HOUSE6 =====
    Entity* house6 = CreateOBJ("House6", "Houses");

    house6->m_transform.SetWorldRotation(XMFLOAT4(0.f, 0.7071f, 0.f, 0.7071f));

    for (Entity* part : house6->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            if (part->GetName() == "Roof_Left")
                part->m_transform.SetLocalRotation(XMFLOAT4( 0.f, 0.f, -0.7071f * 2, 0.7071f));
            if (part->GetName() == "Roof_Right")
                part->m_transform.SetLocalRotation(XMFLOAT4( 0.f, 0.f, 0.7071f * 2, 0.7071f));
        }
    }

    //// ===== HOUSE7 =====
    Entity* house7 = CreateOBJ("House7", "Houses");

    house7->m_transform.SetWorldRotation(XMFLOAT4(0.f, 0.7071f, 0.f, 0.7071f));

    for (Entity* part : house7->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            if (part->GetName() == "Roof_Left")
                part->m_transform.SetLocalRotation(XMFLOAT4( 0.f, 0.f, 0.7071f * 2, 0.7071f));
            if (part->GetName() == "Roof_Right")
                part->m_transform.SetLocalRotation(XMFLOAT4( 0.f, 0.f, -0.7071f * 2, 0.7071f));

        }
    }

    //// ===== HOUSE8 =====
    Entity* house8 = CreateOBJ("House8", "Houses");

    house8->m_transform.SetWorldRotation(XMFLOAT4(0.f, 0.7071f, 0.f, 0.7071f));

    for (Entity* part : house8->GetChildren())
    {
        if (part->GetName().rfind("None_", 0) != 0)
        {
            if (part->GetName() == "Roof_Left")
                part->m_transform.SetLocalRotation(XMFLOAT4(0.7071f * 2, 0.f, 0.f, 0.7071f));
            if (part->GetName() == "Roof_Right")
                part->m_transform.SetLocalRotation(XMFLOAT4(-0.7071f * 2, 0.f, 0.f, 0.7071f));
            if (part->GetName() == "Stairs_") {
                part->m_transform.SetLocalRotation(XMFLOAT4(-0.7071f * 2, 0.f, 0.f, 0.7071f));
                part->m_transform.SetScale(1.f, 1.5f, 0.5f);
            }
        }
    }

    // ===== PUITS =====
    GeometryFactory::RegisterOBJ("Well", "../../res/OBJ/Environment/Well.obj");
    Entity* well = CreateOBJ("Well", "Well");

    // ===== LAMPADAIRE =====
    GeometryFactory::RegisterOBJ("Lampadaire", "../../res/OBJ/Environment/Lampadaire_Vf.obj");
    Entity* lampadaire = CreateOBJ("Lampadaire", "Well");

    for (Entity* part : lampadaire->GetChildren())
    {
        if (part->GetName().rfind("Socle", 0) == 0)
        {
            auto* light = part->AddComponent<ComponentLight>();
            light->SetType(LightType::POINT);
            light->SetColor(Color::GhostWhite);
            light->SetRange(20.f);
            light->SetIntensity(1.2f);

            auto* zone = part->AddComponent<ComponentLightZone>();
            zone->SetPlayer(m_player->GetEntity());
            zone->SetAffectGlobalLighting(true);
            zone->SetPlayerRange(25.f);

            auto* emitter = part->AddComponent<ComponentParticleEmiter>();
            emitter->SetAllParameters(
                500.0f,    // emissionRate
                0.25f,     // particleLifetime
                70.0f,     // particleSize
                1.0f,      // particleSpeed
                45.0f,     // spreadAngle
                Color::Orange,
                XMFLOAT3(0.f, 1.f, 0.f)
            );
            emitter->SetEmissionOffset(XMFLOAT3(0.f, 0.05f, 0.f));

            auto* pzone = part->AddComponent<ComponentParticleZone>();
            pzone->SetPlayer(m_player->GetEntity());
            pzone->SetAffectGlobal(true);
            pzone->SetPlayerRange(25.f);
            pzone->SetMinParticleSize(0.5f);
        }
    }

    // ===== TREE =====
    GeometryFactory::RegisterOBJ("Trees", "../../res/OBJ/Environment/Trees.obj");
    Entity* trees = CreateOBJ("Trees", "Trees");

	// ===== PORTAL =====
    GeometryFactory::RegisterOBJ("Portal", "../../res/OBJ/Environment/Portal.obj");
    Entity* portal = CreateOBJ("Portal", "Portal");

    portal->AddComponent<ComponentEvent>()->SetTrigger(m_player->GetEntity());
    portal->GetComponent<ComponentEvent>()->SetDistanceToTrigger(10.f);
    portal->GetComponent<ComponentEvent>()->SetEventEnter(OpenUIStartRun);
    portal->GetComponent<ComponentEvent>()->SetEventExit(CloseUIStartRun);

	// ====== STATUE ======
	GeometryFactory::RegisterOBJ("StatueSelectClass", "../../res/OBJ/Environment/StatuSelectClass.obj");
	Entity* statue = CreateOBJ("StatueSelectClass", "StatueSelectClass");

    statue->AddComponent<ComponentEvent>()->SetTrigger(m_player->GetEntity());
    statue->GetComponent<ComponentEvent>()->SetDistanceToTrigger(15.f);
    statue->GetComponent<ComponentEvent>()->SetEventEnter(OpenUISelectClass);
    statue->GetComponent<ComponentEvent>()->SetEventExit(CloseUISelectClass);

    // ====== SkillTree ======
    GeometryFactory::RegisterOBJ("SkillTree", "../../res/OBJ/Environment/skillTree.obj");
    Entity* skillTree = CreateOBJ("SkillTree", "Trees");

    skillTree->AddComponent<ComponentEvent>()->SetTrigger(m_player->GetEntity());
    skillTree->GetComponent<ComponentEvent>()->SetDistanceToTrigger(15.f);
    skillTree->GetComponent<ComponentEvent>()->SetEventEnter(OpenUISkillTree);
    skillTree->GetComponent<ComponentEvent>()->SetEventExit(CloseUISkillTree);

    // ===== MOON =====
    GeometryFactory::RegisterOBJ("Moon", "../../res/OBJ/Environment/Moon.obj");
    Entity* moon = CreateOBJ("Moon", "Moon");


    Material* matMoon = new Material();
    matMoon->SetColor(Color::DarkBlue);

    Entity* spotLightMoon = m_em->CreateEntity();
    spotLightMoon->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateSphere());
    spotLightMoon->GetComponent<ComponentMeshRenderer>()->SetMaterial(matMoon);
    spotLightMoon->m_transform.SetOffset(XMFLOAT3(-35.f, 230.f, -130.f));
    spotLightMoon->m_transform.SetScale(XMFLOAT3(0.1f, 0.1f, 0.1f));

    auto* spotLightCompMoon = spotLightMoon->AddComponent<ComponentLight>();
    spotLightCompMoon->SetType(LightType::SPOT);
    spotLightCompMoon->SetColor(Color::White);
    spotLightCompMoon->SetIntensity(1.f);
    spotLightCompMoon->SetRange(600.f);
    spotLightCompMoon->SetStrength(1.f);
    spotLightCompMoon->UseEntityForward(false);
    spotLightCompMoon->SetDirection(0.f, -1.f, 0.6f);
    spotLightCompMoon->SetAngle(80.f);
    spotLightCompMoon->SetPenumbra(81.f);

    auto* zone = spotLightMoon->AddComponent<ComponentLightZone>();
    zone->SetPlayer(m_player->GetEntity());
    zone->SetPlayerRange(400.f);
    zone->SetObjectRange(400.f);
    zone->SetAffectGlobalLighting(true);

    Entity* lightMoon = m_em->CreateEntity();
    lightMoon->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateSphere());
    lightMoon->GetComponent<ComponentMeshRenderer>()->SetMaterial(matMoon);
    lightMoon->m_transform.SetOffset(XMFLOAT3(-35.f, 205.f, -125.f));
    lightMoon->m_transform.SetScale(XMFLOAT3(0.1f, 0.1f, 0.1f));

    auto* lightCompMoon = lightMoon->AddComponent<ComponentLight>();
    lightCompMoon->SetType(LightType::POINT);
    lightCompMoon->SetColor(Color::White);
    lightCompMoon->SetIntensity(0.05f);
    lightCompMoon->SetRange(100.f);
    lightCompMoon->SetStrength(0.05f);

    //auto* zone2 = lightMoon->AddComponent<ComponentLightZone>();
    //zone2->SetPlayer(m_player->GetEntity());
    //zone2->SetAffectGlobalLighting(true);
    //zone2->SetPlayerRange(100.f);

    // ===== LIGHT =====
    Material* mat = new Material();
    mat->SetColor(Color::DarkBlue);

    //Entity* spotLight = m_em->CreateEntity();
    //spotLight->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateSphere());
    //spotLight->GetComponent<ComponentMeshRenderer>()->SetMaterial(mat);
    //spotLight->m_transform.SetOffset(XMFLOAT3(-35.f, 100.f, 35.f));
    //spotLight->m_transform.SetScale(XMFLOAT3(2.f, 2.f, 2.f));

    //auto* lightComp = spotLight->AddComponent<ComponentLight>();
    //lightComp->SetType(LightType::SPOT);
    //lightComp->SetColor(Color::GhostWhite);
    //lightComp->SetIntensity(0.06f);
    //lightComp->SetRange(120.f);
    //lightComp->SetStrength(0.1f);
    //lightComp->UseEntityForward(false);
    //lightComp->SetDirection(0.f, -1.f, 0.f);
    //lightComp->SetAngle(90.f);
    //lightComp->SetPenumbra(100.f);

    //Entity* dbgAllBoxes = m_sm->GetCurrentScene()->CreateEntity();
    //dbgAllBoxes->SetName("Debug_BoxColliders");
    //dbgAllBoxes->AddComponent<ComponentBoxColliderDebug>();

    //Entity* light = m_em->CreateEntity();
    //light->m_transform.SetOffset(0.f, 10.f, 0.f);
    //light->AddComponent<ComponentLight>()->SetAllParameters(LightType::POINT, XMFLOAT3(), Color::Yellow, 1.f, 10.f, 2.f, 0, 50);
}

void Lobby::Update(const GameTimer& gt)
{
    if (GetKeyDown(Keyboard::C))
    {
        bool isActive = m_sm->IsSceneActive<UISelectClass>();
        m_sm->SetSceneActive<UISelectClass>(!isActive);

        bool anyUIOpen = m_sm->IsSceneActive<UISelectClass>() ||
            m_sm->IsSceneActive<UIPlayerInfo>() ||
            m_sm->IsSceneActive<UISkillTree>() ||
            m_sm->IsSceneActive<UIStartRun>();

        ShowMouseCursor(anyUIOpen);
        LockMouseCursor(!anyUIOpen);
    }

    if (GetKeyDown(Keyboard::V))
    {
        bool isActive = m_sm->IsSceneActive<UISkillTree>();
        m_sm->SetSceneActive<UISkillTree>(!isActive);

        bool anyUIOpen = m_sm->IsSceneActive<UISelectClass>() ||
            m_sm->IsSceneActive<UIPlayerInfo>() ||
            m_sm->IsSceneActive<UISkillTree>() ||
            m_sm->IsSceneActive<UIStartRun>();

        ShowMouseCursor(anyUIOpen);
        LockMouseCursor(!anyUIOpen);
    }
}

void Lobby::Draw(const GameTimer& gt)
{

}

void Lobby::FixedUpdate(float dt)
{
}

void Lobby::NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort)
{
    if (!data || size == 0) return;

    Bousk::SerializerNetwork::DeserializerNetwork d(data, size);
    Bousk::uint8 rawType = 0;
    if (!d.read(rawType)) return;

    NetMsg type = static_cast<NetMsg>(rawType);
    if (type != NetMsg::SwitchScene) return;

    Bousk::uint8 sceneType = 0;
    if (!d.read(sceneType)) {
        std::cerr << "Lobby::NetworkReceivePacket - SwitchScene missing sceneType\n";
        return;
    }

    SceneManager& sm = GameManager::GetInstance()->GetSceneManager();

    // Switch -> Lobby (open end-run UI)
    if (sceneType == static_cast<Bousk::uint8>(NetMsg::Lobby))
    {
        bool uiEndRun = false;
        if (!d.read(uiEndRun)) {
            std::cerr << "Lobby::NetworkReceivePacket - SwitchScene(Lobby) missing UI flag\n";
            return;
        }

        sm.EnqueueAction([uiEndRun]() {
            SceneManager& sm = GameManager::GetInstance()->GetSceneManager();
            if (uiEndRun)
            {
                sm.SetSceneActive<UIEndRun>(true);
                UIEndRun* end = sm.GetScene<UIEndRun>();
                if (end) end->RefreshTexts();
            }
        });

        return;
    }

    // Switch -> Biome1 or Biome3: do the move on main thread
    if (sceneType == static_cast<Bousk::uint8>(NetMsg::Biome1))
    {
        Bousk::uint8 capturedSceneType = sceneType;
        sm.EnqueueAction([capturedSceneType]() {
            SceneManager& sm = GameManager::GetInstance()->GetSceneManager();
            AppClient* app = AppClient::GetAppClient();
            Player* local = app ? app->GetLocalPlayer() : nullptr;

            Scene* target = nullptr;
            if (capturedSceneType == static_cast<Bousk::uint8>(NetMsg::Biome1))
                target = sm.GetScene<Biome1>();

            if (local && local->GetEntity())
            {
                Entity* pawn = local->GetEntity();
                pawn->m_transform.SetPosition(0.0f, 2.0f, 0.0f);

                Scene* prev = sm.GetSceneOfEntity(pawn);
                if (prev && target && prev != target)
                {
                    prev->UnregisterEntity(pawn);
                    target->RegisterEntity(pawn);
                    pawn->SetActive(true);

                    if (!pawn->GetScript<ScriptCamera>())
                        pawn->AddScript<ScriptCamera>()->Init();
                    else
                        pawn->GetScript<ScriptCamera>()->Init();

                    if (!pawn->GetScript<PlayerInputs>())
                        pawn->AddScript<PlayerInputs>()->Init();
                    else
                        pawn->GetScript<PlayerInputs>()->Init();
                }
            }

            // Use SwitchScene to update the current scene (was using SetSceneActive previously)
            if (capturedSceneType == static_cast<Bousk::uint8>(NetMsg::Biome1))
                sm.SwitchScene<Biome1>();
        });

        return;
    }
}

void Lobby::NetworkSendPacket(UDPSocket* socket)
{

}
