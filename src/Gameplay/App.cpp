#include "pch.h"
#include "App.h"


AppGamePlay::AppGamePlay()
{

}

void AppGamePlay::Init()
{
    GameManager* gm = GameManager::GetInstance();
    m_sm = &gm->GetSceneManager();
	m_em = &gm->GetEntityManager();
	m_window = gm->GetWindow();

    //m_sm->AddScene<SceneTest>();

   /* Camera* p_cam = new Camera();

    m_pCamera = RenderSystem::Get().GetActiveCamera();
    if (!m_pCamera)
    {
        m_pCamera = new Camera();
        XMFLOAT3 camPos = { 0.0f, 0.0f, 0.0f };
        m_pCamera->LookAt(XMLoadFloat3(&camPos), XMVectorZero(), XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
    }

    float aspect = static_cast<float>(GameManager::GetInstance()->GetWindow().GetClientWidth())
        / static_cast<float>(GameManager::GetInstance()->GetWindow().GetClientHeight());
    m_pCamera->SetLens(0.25f * XM_PI, aspect, 0.1f, 1000.0f);
    m_pCamera->UpdateViewMatrix();

    RenderSystem::Get().SetActiveCamera(m_pCamera);*/
    TextureRegister();
    SpriteRegister();
    FontRegister();

	CreatePrefabs();

}

void AppGamePlay::Update(const GameTimer& gt)
{
  //  if (GetKey(Keyboard::ESCAPE))
		//PostQuitMessage(0);

	//float dt = gt.DeltaTime();
	//float speed = 5.f;

	//float mouseSens = 0.1f;
	//float rollSpeed = 45.f;

 //   if (GetKey(Keyboard::Z))
 //       m_pCamera->m_transform.GoForward(speed, dt);
 //   if (GetKey(Keyboard::S))
 //       m_pCamera->m_transform.GoBackward(speed, dt);
 //   if (GetKey(Keyboard::Q))
 //       m_pCamera->m_transform.GoLeft(speed, dt);
 //   if (GetKey(Keyboard::D))
 //       m_pCamera->m_transform.GoRight(speed, dt);
 //   if (GetKey(Keyboard::UP))
 //       m_pCamera->m_transform.GoUp(speed, dt);
 //   if (GetKey(Keyboard::DOWN))
 //       m_pCamera->m_transform.GoDown(speed, dt);

    //if (GetButton(Mouse::MOUSELEFT))
    //    m_pCamera->m_transform.AddLocalRotation(XMFLOAT3(0.f, 0.f, rollSpeed * dt));
    //if (GetButton(Mouse::MOUSERIGHT))
    //    m_pCamera->m_transform.AddLocalRotation(XMFLOAT3(0.f, 0.f, -rollSpeed * dt));

    //if (GetKeyDown(Keyboard::ESCAPE))
    //    PostQuitMessage(0);

    if (GetKeyUp(Keyboard::L)) {
        m_showCursor = !m_showCursor;
        m_cursorLocked = !m_cursorLocked;
    }

    //ShowMouseCursor(m_showCursor);

    //XMFLOAT2 mouseDelta = LockMouseCursor(m_cursorLocked);

    //m_pCamera->m_transform.RotateY(mouseDelta.x * mouseSens * dt);
    //m_pCamera->m_transform.Pitch(mouseDelta.y * mouseSens * dt);
    //m_pCamera->UpdateViewMatrix();
}

void AppGamePlay::CreatePrefabs()
{
    MaterialConstants* constant = new MaterialConstants();

    CreatePrefabPlayer();
	CreatePrefabRails(constant);
	CreatePrefabStreetLamp(constant);
    CreatePrefabSpotLight(constant);
    CreatePrefabStaff(constant);
	CreatePrefabBullet();
    CreatePrefabRoomTest();
    CreatePrefabMageIgnis();
    CreatePrefabMageLightning();
    CreatePrefabMageHollowPurple();
}

void AppGamePlay::CreatePrefabPlayer()
{
    Entity* player = m_em->CreateEntity();
    player->m_transform.SetPosition(0.f, 10.f, 0.f);
    player->m_transform.SetScale(0.1f);
    player->AddComponent<ComponentBoxCollider>();
    player->GetComponent<ComponentBoxCollider>()->CanRotate(false);
    player->AddComponent<ComponentGravity>();
    player->AddComponent<ComponentCollider>();
    player->AddComponent<ComponentLight>()->SetType(LightType::POINT);
    player->GetComponent<ComponentLight>()->SetColor(Color::White);

	m_em->RegisterPrefab("Player", std::move(Prefab::FromEntity(*player)));

    m_em->DestroyEntity(player);
}

void AppGamePlay::CreatePrefabRails(MaterialConstants* material)
{
    material->color = Color::DarkPink;

    Entity* leftRail = m_em->CreateEntity();
    leftRail->AddComponent<ComponentMeshRenderer>();
    leftRail->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateCylinder(*material));
    leftRail->m_transform.SetOffset(XMFLOAT3(2.f, 0.f, 0.f));
    leftRail->m_transform.SetRotationDegrees(90.f, 0.f, 0.f);
    leftRail->m_transform.SetScale(XMFLOAT3(1.f, 5.f, 1.f));

    Entity* rightRail = m_em->CreateEntity();
    rightRail->AddComponent<ComponentMeshRenderer>();
    rightRail->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateCylinder(*material));
    rightRail->m_transform.SetOffset(XMFLOAT3(-2.f, 0.f, 0.f));
    rightRail->m_transform.SetRotationDegrees(90.f, 0.f, 0.f);
    rightRail->m_transform.SetScale(XMFLOAT3(1.f, 5.f, 1.f));

    material->color = Color::LightPink;

    Entity* middlePart = m_em->CreateEntity();
    middlePart->AddComponent<ComponentMeshRenderer>();
    middlePart->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateCube(*material));
    middlePart->m_transform.SetOffset(XMFLOAT3(0.f, 0.5f, 0.f));
    middlePart->m_transform.SetScale(XMFLOAT3(3.f, 0.25f, 0.5f));


    Entity* railsGroupEntity = m_em->CreateEntity();
	railsGroupEntity->AddComponent<ComponentBoxCollider>();
	railsGroupEntity->AddChild(leftRail);
    railsGroupEntity->AddChild(rightRail);
    railsGroupEntity->AddChild(middlePart);

    m_em->RegisterPrefab("Rails", std::move(Prefab::FromEntity(*railsGroupEntity)));

    m_em->DestroyEntity(leftRail);
    m_em->DestroyEntity(rightRail);
    m_em->DestroyEntity(middlePart);
    m_em->DestroyEntity(railsGroupEntity);
}

void AppGamePlay::CreatePrefabWagon(MaterialConstants* material)
{
    material->color = Color::Pink;
    Entity* floor = m_em->CreateEntity();
    floor->SetName("Wagon_Floor");
    floor->AddComponent<ComponentMeshRenderer>();
    floor->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateCube(*material));
    floor->m_transform.SetScale(XMFLOAT3(2.f, 0.2f, 2.f));
    floor->m_transform.SetOffset(XMFLOAT3(0.f, 0.f, 0.f));
    floor->AddComponent<ComponentBoxCollider>();

    material->color = Color::LightPink;

    Entity* backWall = m_em->CreateEntity();
    backWall->SetName("Wagon_BackWall");
    backWall->AddComponent<ComponentMeshRenderer>();
    backWall->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateCube(*material));
    backWall->m_transform.SetScale(XMFLOAT3(2.f, 1.f, 0.1f));
    backWall->m_transform.SetOffset(XMFLOAT3(0.f, 1.f, -2.f));
    backWall->AddComponent<ComponentBoxCollider>();

    Entity* frontWall = m_em->CreateEntity();
    frontWall->SetName("Wagon_FrontWall");
    frontWall->AddComponent<ComponentMeshRenderer>();
    frontWall->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateCube(*material));
    frontWall->m_transform.SetScale(XMFLOAT3(2.f, 1.f, 0.1f));
    frontWall->m_transform.SetOffset(XMFLOAT3(0.f, 1.f, 2.f));
    frontWall->AddComponent<ComponentBoxCollider>();

    Entity* leftWall = m_em->CreateEntity();
    leftWall->SetName("Wagon_LeftWall");
    leftWall->AddComponent<ComponentMeshRenderer>();
    leftWall->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateCube(*material));
    leftWall->m_transform.SetScale(XMFLOAT3(0.1f, 1.f, 2.f));
    leftWall->m_transform.SetOffset(XMFLOAT3(-2.f, 1.f, 0.f));
    leftWall->AddComponent<ComponentBoxCollider>();

    Entity* rightWall = m_em->CreateEntity();
    rightWall->SetName("Wagon_RightWall");
    rightWall->AddComponent<ComponentMeshRenderer>();
    rightWall->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateCube(*material));
    rightWall->m_transform.SetScale(XMFLOAT3(0.1f, 1.f, 2.f));
    rightWall->m_transform.SetOffset(XMFLOAT3(2.f, 1.f, 0.f));
    rightWall->AddComponent<ComponentBoxCollider>();

    Entity* wagonGroup = m_em->CreateEntity();
    wagonGroup->AddComponent<ComponentBoxCollider>();
    wagonGroup->SetName("Wagon_Group");

    wagonGroup->AddChild(floor);
    wagonGroup->AddChild(backWall);
    wagonGroup->AddChild(frontWall);
    wagonGroup->AddChild(leftWall);
    wagonGroup->AddChild(rightWall);

    m_em->RegisterPrefab("Wagon", std::move(Prefab::FromEntity(*wagonGroup)));

    m_em->DestroyEntity(floor);
    m_em->DestroyEntity(backWall);
    m_em->DestroyEntity(frontWall);
    m_em->DestroyEntity(leftWall);
    m_em->DestroyEntity(rightWall);

    m_em->DestroyEntity(wagonGroup);
}

void AppGamePlay::CreatePrefabStreetLamp(MaterialConstants* material)
{
    material->color = Color::Black;

    Entity* pillar = m_em->CreateEntity();
    pillar->SetName("StreetLamp_Pillar");
    pillar->AddComponent<ComponentMeshRenderer>();
    pillar->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateCylinder(*material));
    pillar->m_transform.SetOffset(XMFLOAT3(0.f, 0.f, 0.f));
    pillar->m_transform.SetScale(XMFLOAT3(0.5f, 5.f, 0.5f));

    material->color = Color::White;

    Entity* topLight = m_em->CreateEntity();
    topLight->SetName("StreetLamp_TopLight");
    topLight->AddComponent<ComponentMeshRenderer>();
    topLight->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateSphere(*material));
	topLight->AddComponent<ComponentLight>();
    topLight->m_transform.SetOffset(XMFLOAT3(0.f, 2.5f, 0.f));
    topLight->m_transform.SetScale(XMFLOAT3(2.f, 2.f, 2.f));

    auto pointLight = topLight->GetComponent<ComponentLight>();
    pointLight->SetType(LightType::POINT);
    pointLight->SetColor(Color::White);
    topLight->m_transform.SetPosition(topLight->m_transform.GetLastWorldPosition().x, topLight->m_transform.GetLastWorldPosition().y, topLight->m_transform.GetLastWorldPosition().z);


	Entity* streetLampGroupEntity = m_em->CreateEntity();
	streetLampGroupEntity->SetName("StreetLamp_Group");
	streetLampGroupEntity->AddChild(pillar);
	streetLampGroupEntity->AddChild(topLight);

	m_em->RegisterPrefab("StreetLamp", std::move(Prefab::FromEntity(*streetLampGroupEntity)));

    m_em->DestroyEntity(pillar);
    m_em->DestroyEntity(topLight);
}

void AppGamePlay::CreatePrefabStreetLight(MaterialConstants* material)
{
    material->color = Color::Black;

    Entity* Light = m_em->CreateEntity();
    Light->AddComponent<ComponentMeshRenderer>();
    Light->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateSphere(*material));
    Light->AddComponent<ComponentLight>();
    Light->m_transform.SetOffset(XMFLOAT3(0.f, 1.f, -5.f));
    Light->m_transform.SetScale(XMFLOAT3(0.1f, 0.1f, 0.1f));

    auto pointLight = Light->GetComponent<ComponentLight>();
    pointLight->SetType(LightType::POINT);
    pointLight->SetColor(Color::White);
    pointLight->SetIntensity(0.8);
    pointLight->SetRange(50.f);

    m_em->RegisterPrefab("StreetLight", std::move(Prefab::FromEntity(*Light)));

    m_em->DestroyEntity(Light);
}

void AppGamePlay::CreatePrefabSpotLight(MaterialConstants* material)
{
	Material* mat = new Material();
    mat->SetColor(Color::DarkBlue);

    Entity* spotLight = m_em->CreateEntity();
    spotLight->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateSphere());
	spotLight->GetComponent<ComponentMeshRenderer>()->SetMaterial(mat);
    spotLight->m_transform.SetOffset(XMFLOAT3(0.f, 0.f, 0.f));
    spotLight->m_transform.SetScale(XMFLOAT3(2.f, 2.f, 2.f));

    auto* lightComp = spotLight->AddComponent<ComponentLight>();
    lightComp->SetType(LightType::SPOT);
    lightComp->SetColor(Color::Pink);
    lightComp->SetIntensity(0.9f);
    lightComp->SetRange(150.f);
    lightComp->SetStrength(20.f);
    lightComp->UseEntityForward(false);
    lightComp->SetDirection(0.f, -1.f, 0.f);
    lightComp->SetAngle(90.f);
    lightComp->SetPenumbra(100.f);

    spotLight->SetActive(false);

    m_em->RegisterPrefab("Projector", std::move(Prefab::FromEntity(*spotLight)));

    m_em->DestroyEntity(spotLight);
}

void AppGamePlay::CreatePrefabBullet()
{
    Material* material = new Material();

    material->SetColor(Color::Yellow);

    Entity* bullet = m_em->CreateEntity();
    bullet->m_transform.SetScale(0.2f);

    bullet->AddComponent<ComponentSphereCollider>();
	//bullet->AddComponent<ComponentLight>()->SetType(LightType::POINT);
	bullet->AddComponent<ComponentCollider>();
    bullet->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateSphere());
    bullet->GetComponent<ComponentMeshRenderer>()->SetMaterial(material);
	//bullet->AddScript<ScriptStats>()->SetDamage(10);
 //   bullet->AddScript<ScriptSelfDestruct>()->SetLifetime(5.f);

    m_em->RegisterPrefab("Bullet", std::move(Prefab::FromEntity(*bullet)));

    m_em->DestroyEntity(bullet);
}

void AppGamePlay::CreatePrefabEnemy()
{

}

void AppGamePlay::CreatePrefabRoomTest()
{
	float baseScale = 20.f;
    // -------- FLOOR --------

    Entity* floor = m_em->CreateEntity();
    floor->m_transform.SetScale(baseScale, 1.f, baseScale);

    floor->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateCube());
    floor->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(Color::DarkGreen);
    floor->AddComponent<ComponentBoxCollider>();

    // -------- Wall1 --------

    Entity* wall1 = m_em->CreateEntity();
    wall1->SetName("Wall");
    wall1->m_transform.SetOffset(0.0f, 5.f, baseScale);
    wall1->m_transform.SetRotationDegrees(90.f, 0.f, 0.f);
    wall1->m_transform.SetScale(baseScale, 1.f, baseScale * 0.5);

    wall1->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreatePlane());
    wall1->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(Color::GhostWhite);
    wall1->AddComponent<ComponentBoxCollider>();

	// -------- Wall2 --------

	Entity* wall2 = m_em->CreateEntity();
    wall2->SetName("Wall");
	wall2->m_transform.SetOffset(0.0f, 5.f, -baseScale);
	wall2->m_transform.SetRotationDegrees(90.f, 0.f, 0.f);
	wall2->m_transform.SetScale(baseScale, 1.f, baseScale * 0.5);

	wall2->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreatePlane());
	wall2->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(Color::GhostWhite);
	wall2->AddComponent<ComponentBoxCollider>();

	// -------- Wall3 --------

	Entity* wall3 = m_em->CreateEntity();
    wall3->SetName("Wall");
	wall3->m_transform.SetOffset(baseScale, 5.f, 0.0f);
	wall3->m_transform.SetRotationDegrees(90.f, 90.f, 0.f);
	wall3->m_transform.SetScale(baseScale, 1.f, baseScale * 0.5);

	wall3->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreatePlane());
	wall3->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(Color::GhostWhite);
	wall3->AddComponent<ComponentBoxCollider>();

	// -------- Wall4 --------

	Entity* wall4 = m_em->CreateEntity();
    wall4->SetName("Wall");
    wall4->m_transform.SetOffset(-baseScale, 5.f, 0.0f);
	wall4->m_transform.SetRotationDegrees(90.f, 90.f, 0.f);
	wall4->m_transform.SetScale(baseScale, 1.f, baseScale * 0.5);

	wall4->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreatePlane());
	wall4->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(Color::GhostWhite);
	wall4->AddComponent<ComponentBoxCollider>();

	// -------- Ceiling --------

	Entity* ceiling = m_em->CreateEntity();
    ceiling->SetName("Wall");
    ceiling->m_transform.SetScale(baseScale, 1.f, baseScale);
	ceiling->m_transform.SetOffset(0.0f, baseScale, 0.0f);

	ceiling->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateCube());
	ceiling->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(Color::GhostWhite);
	ceiling->AddComponent<ComponentBoxCollider>();

	// -------- Room Group --------

    Entity* room = m_em->CreateEntity();
    room->AddChild(floor);
    room->AddChild(wall1);
	room->AddChild(wall2);
	room->AddChild(wall3);
	room->AddChild(wall4);
	room->AddChild(ceiling);

    //room->AddScript<ScriptRoomEvent>()->SetDistanceToTrigger(5);

    m_em->RegisterPrefab("Room1", std::move(Prefab::FromEntity(*room)));
    m_em->DestroyEntity(floor);
    m_em->DestroyEntity(wall1);
	m_em->DestroyEntity(wall2);
	m_em->DestroyEntity(wall3);
	m_em->DestroyEntity(wall4);
	m_em->DestroyEntity(ceiling);
    m_em->DestroyEntity(room);
}

void AppGamePlay::CreatePrefabStaff(MaterialConstants* material)
{
    Material* mat = new Material();
    mat->SetColor(Color::Brown);

    Entity* staff = m_em->CreateEntity();
    staff->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateCylinder());
    staff->GetComponent<ComponentMeshRenderer>()->SetMaterial(mat);

    staff->m_transform.SetScale(XMFLOAT3(0.1f, 0.8f, 0.1f));


    mat->SetColor(Color::BlueViolet);

    Entity* cristal = m_em->CreateEntity();
    cristal->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateSphere());
    cristal->GetComponent<ComponentMeshRenderer>()->SetMaterial(mat);

    cristal->m_transform.SetOffset(0.f, 0.4f, 0.f);
    cristal->m_transform.SetScale(0.2f);

	Entity* staffGroup = m_em->CreateEntity();
	staffGroup->AddChild(staff);
	staffGroup->AddChild(cristal);

    m_em->RegisterPrefab("MageStaff", std::move(Prefab::FromEntity(*staffGroup)));

    m_em->DestroyEntity(staff);
    m_em->DestroyEntity(cristal);
}

void AppGamePlay::CreatePrefabMageIgnis()
{
    Material* coreMat = new Material();
    coreMat->SetColor(Color::Coral);

    Entity* ignis = m_em->CreateEntity();
    ignis->SetName("Mage_Ignis");

    ignis->AddComponent<ComponentSphereCollider>();
    ignis->AddComponent<ComponentCollider>();

    ignis->AddComponent<ComponentMeshRenderer>()
        ->SetGeometry(GeometryFactory::CreateSphere());

    ignis->GetComponent<ComponentMeshRenderer>()->SetMaterial(coreMat);
    ignis->m_transform.SetScale(0.4f);

    auto* particles = ignis->AddComponent<ComponentParticleEmiter>();
    particles->SetAllParameters(
        200.f,
        0.4f,
        6.f,
        6.f,
        60.f,
        Color::Orange,
        XMFLOAT3(0, 0, 1)
    );

    //ignis->AddScript<ScriptSelfDestruct>()->SetLifetime(1.2f);

    m_em->RegisterPrefab("Mage_Ignis", std::move(Prefab::FromEntity(*ignis)));
    m_em->DestroyEntity(ignis);
}

void AppGamePlay::CreatePrefabMageLightning()
{
    Material* coreMat = new Material();
    coreMat->SetColor(Color::White);

    Entity* core = m_em->CreateEntity();
    core->AddComponent<ComponentMeshRenderer>()
        ->SetGeometry(GeometryFactory::CreateCylinder());
    core->GetComponent<ComponentMeshRenderer>()->SetMaterial(coreMat);
    core->m_transform.SetScale(XMFLOAT3(0.2f, 3.0f, 0.2f));

    Material* glowMat = new Material();
    glowMat->SetColor(Color::SkyeBlue);

    Entity* glow = m_em->CreateEntity();
    glow->AddComponent<ComponentMeshRenderer>()
        ->SetGeometry(GeometryFactory::CreateCylinder());
    glow->GetComponent<ComponentMeshRenderer>()->SetMaterial(glowMat);
    glow->m_transform.SetScale(XMFLOAT3(0.4f, 2.2f, 0.4f));

    Entity* impact = m_em->CreateEntity();

    auto* impactParticles = impact->AddComponent<ComponentParticleEmiter>();
    impactParticles->SetAllParameters(
        400.f,
        0.3f,
        5.f,
        10.f,
        360.f,
        Color::SkyeBlue,
        XMFLOAT3(0, 1, 0)
    );

    impact->m_transform.SetOffset(XMFLOAT3(0.f, -2.f, 0.f));

    Entity* lightning = m_em->CreateEntity();
    lightning->SetName("Mage_LightningBolt");

    lightning->AddComponent<ComponentSphereCollider>();
    lightning->AddComponent<ComponentCollider>();

    auto* particles = lightning->AddComponent<ComponentParticleEmiter>();
    particles->SetAllParameters(
        300.f,
        0.15f,
        2.f,
        25.f,
        5.f,
        Color::White,
        XMFLOAT3(0, -1, 0)
    );

    lightning->AddChild(core);
    lightning->AddChild(glow);
    lightning->AddChild(impact);

    //core->AddScript<ScriptSelfDestruct>()->SetLifetime(0.3f);
    //glow->AddScript<ScriptSelfDestruct>()->SetLifetime(0.3f);
    //impact->AddScript<ScriptSelfDestruct>()->SetLifetime(0.3f);
    //lightning->AddScript<ScriptSelfDestruct>()->SetLifetime(0.3f);

    m_em->RegisterPrefab("Mage_LightningBolt", std::move(Prefab::FromEntity(*lightning)));

    m_em->DestroyEntity(core);
    m_em->DestroyEntity(glow);
    m_em->DestroyEntity(impact);
    m_em->DestroyEntity(lightning);
}

void AppGamePlay::CreatePrefabMageHollowPurple()
{
    Material* mat = new Material();
    mat->SetColor(Color::Magenta);

    Entity* purple = m_em->CreateEntity();
    purple->SetName("Mage_HollowPurple");

    purple->AddComponent<ComponentSphereCollider>();
    purple->AddComponent<ComponentCollider>();

    purple->AddComponent<ComponentMeshRenderer>()
        ->SetGeometry(GeometryFactory::CreateSphere());

    purple->GetComponent<ComponentMeshRenderer>()->SetMaterial(mat);

    purple->m_transform.SetScale(1.5f);

    auto* particles = purple->AddComponent<ComponentParticleEmiter>();

    particles->SetAllParameters(
        400.f,
        1.0f,
        10.f,
        3.f,
        120.f,
        Color::BlueViolet,
        XMFLOAT3(0, 0, 1)
    );

    //purple->AddScript<ScriptSelfDestruct>()->SetLifetime(6.f);

    m_em->RegisterPrefab("Mage_HollowPurple", std::move(Prefab::FromEntity(*purple)));
    m_em->DestroyEntity(purple);
}

void AppGamePlay::TextureRegister()
{
    Texture::RegisterTexture("Turtle", "../../res/Texture/turtule.png");
    Texture::RegisterTexture("Chenille", "../../res/Texture/Chenille.png");
    Texture::RegisterTexture("Floor", "../../res/Texture/Floor.png");
	Texture::RegisterTexture("Cat", "../../res/OBJ/Cat_diffuse.jpg");
    Texture::RegisterTexture("Mountain", "../../res/OBJ/Mountain_PNG.png");
    Texture::RegisterTexture("Well", "../../res/OBJ/Well.png");
    Texture::RegisterTexture("Trunk", "../../res/OBJ/Trunk.png");
    Texture::RegisterTexture("Leaf", "../../res/OBJ/Leaf1.png");
}

void AppGamePlay::FontRegister()
{
    FontManager::RegisterFont("Pixel", "../../res/Font/Font_PixeArt.png", 8, 15, 300, 160);
}

void AppGamePlay::SpriteRegister()
{
    SpriteManager::RegisterSprite("BackGroundMainMenu", "../../res/Sprite/BackGroundMenu.png", 124, 67);
    SpriteManager::RegisterSprite("MainMenuButton", "../../res/Sprite/ButtonMenu1.png", 74, 23, 1, 1, 74, 23);
    SpriteManager::RegisterSprite("CheckBoxUnCheked", "../../res/Sprite/check_box_unchecked.png", 13, 12);
    SpriteManager::RegisterSprite("CheckBoxCheked", "../../res/Sprite/check_box_checked.png", 13, 12);
    SpriteManager::RegisterSprite("ButtonOff", "../../res/Sprite/button_off.png", 17, 18);
    SpriteManager::RegisterSprite("ButtonOn", "../../res/Sprite/button_on.png", 17, 17);

    SpriteManager::RegisterSprite("cursorEffect", "../../res/Sprite/Cursor/000_080/main_cursor.png", 1800, 1400, 9, 6);

    SpriteManager::RegisterSprite("Chiken", "../../res/Sprite/Random/Chicken_Sprite_Sheet.png", 128, 128, 4, 4);

    SpriteManager::RegisterSprite("Character_Run", "../../res/Sprite/Character/PNGExports/Run.png", 640, 48, 1, 8);
    SpriteManager::RegisterSprite("Character_MeleAtake", "../../res/Sprite/Character/PNGExports/LungingStab.png", 1200, 48, 1, 15);
    SpriteManager::RegisterSprite("Character_TakeDamage", "../../res/Sprite/Character/PNGExports/TakeHit.png", 80, 48);
    SpriteManager::RegisterSprite("Character_Die", "../../res/Sprite/Character/PNGExports/Die.png", 320, 48);

    SpriteManager::RegisterSprite("Character_Warrior_Weapon_Animation_Attack_Base", "../../res/Sprite/Item/WeaponAnimation.png", 1200, 134, 1, 12, 100, 100);
    SpriteManager::RegisterSprite("HUI_health_bar", "../../res/Sprite/HUI/health_bar.png", 736, 64, 1, 46);
}
