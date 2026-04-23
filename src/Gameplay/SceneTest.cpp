#include "pch.h"
#include "SceneTest.h"
#include "Engine/InputsEnums.h"


void SceneTest::ButtonMainMenu()
{


}

SceneTest::~SceneTest()
{

}

void SceneTest::Init()
{
    gm = GameManager::GetInstance();
    sm = &gm->GetSceneManager();
    em = &gm->GetEntityManager();
    lm = &gm->GetLightManager();
	ButtonMainMenu();
    RandomTestEntity();
}

void SceneTest::Update(const GameTimer& gt)
{



}

void SceneTest::Draw(const GameTimer& gt)
{

}

void SceneTest::RandomTestEntity()
{  
    Entity* mountain = CreateEntity();
    mountain->m_transform.SetPosition(0.f, 0.f, 0.f);
    mountain->m_transform.SetScale(1.f);
	//pyramid->m_transform.SetRotationDegrees(-90.f, 0.f, 0.f);

    mountain->AddComponent<ComponentMeshRenderer>();
    mountain->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::LoadOBJ("../../res/OBJ/jsp2.obj"));
    mountain->GetComponent<ComponentMeshRenderer>()->SetTexture("Mountain");
	// mountain doit fournir une AABB pour être détectée par le player
    mountain->AddComponent<ComponentBoxCollider>();
    mountain->AddComponent<ComponentRigidBody>();
    mountain->GetComponent<ComponentRigidBody>()->SetKinematic(true);

    Entity* house = CreateEntity();
    house->m_transform.SetPosition(0.f, 0.f, 0.f);
    house->m_transform.SetScale(1.f);
    //pyramid->m_transform.SetRotationDegrees(-90.f, 0.f, 0.f);

    house->AddComponent<ComponentMeshRenderer>();
    house->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::LoadOBJ("../../res/OBJ/House1.obj"));
    house->GetComponent<ComponentMeshRenderer>()->SetTexture("Mountain");
    //pyramid->AddComponent<ComponentMeshCollider>();
    house->AddComponent<ComponentCollider>();

    Entity* house2 = CreateEntity();
    house2->m_transform.SetPosition(0.f, 0.f, 0.f);
    house2->m_transform.SetScale(1.f);
    //pyramid->m_transform.SetRotationDegrees(-90.f, 0.f, 0.f);

    house2->AddComponent<ComponentMeshRenderer>();
    house2->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::LoadOBJ("../../res/OBJ/House2.obj"));
    house2->GetComponent<ComponentMeshRenderer>()->SetTexture("Mountain");
    //pyramid->AddComponent<ComponentMeshCollider>();
    house2->AddComponent<ComponentCollider>();

    Entity* house3 = CreateEntity();
    house3->m_transform.SetPosition(0.f, 0.f, 0.f);
    house3->m_transform.SetScale(1.f);
    //pyramid->m_transform.SetRotationDegrees(-90.f, 0.f, 0.f);

    house3->AddComponent<ComponentMeshRenderer>();
    house3->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::LoadOBJ("../../res/OBJ/House3.obj"));
    house3->GetComponent<ComponentMeshRenderer>()->SetTexture("Mountain");
    //pyramid->AddComponent<ComponentMeshCollider>();
    house3->AddComponent<ComponentCollider>();

    Entity* house4 = CreateEntity();
    house4->m_transform.SetPosition(0.f, 0.f, 0.f);
    house4->m_transform.SetScale(1.f);
    //pyramid->m_transform.SetRotationDegrees(-90.f, 0.f, 0.f);

    house4->AddComponent<ComponentMeshRenderer>();
    house4->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::LoadOBJ("../../res/OBJ/House4.obj"));
    house4->GetComponent<ComponentMeshRenderer>()->SetTexture("Mountain");
    //pyramid->AddComponent<ComponentMeshCollider>();
    house4->AddComponent<ComponentCollider>();

    Entity* house5 = CreateEntity();
    house5->m_transform.SetPosition(0.f, 0.f, 0.f);
    house5->m_transform.SetScale(1.f);
    //pyramid->m_transform.SetRotationDegrees(-90.f, 0.f, 0.f);

    house5->AddComponent<ComponentMeshRenderer>();
    house5->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::LoadOBJ("../../res/OBJ/House5.obj"));
    house5->GetComponent<ComponentMeshRenderer>()->SetTexture("Mountain");
    //pyramid->AddComponent<ComponentMeshCollider>();
    house5->AddComponent<ComponentCollider>();

    Entity* house6 = CreateEntity();
    house6->m_transform.SetPosition(0.f, 0.f, 0.f);
    house6->m_transform.SetScale(1.f);
    //pyramid->m_transform.SetRotationDegrees(-90.f, 0.f, 0.f);

    house6->AddComponent<ComponentMeshRenderer>();
    house6->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::LoadOBJ("../../res/OBJ/House6.obj"));
    house6->GetComponent<ComponentMeshRenderer>()->SetTexture("Mountain");
    //pyramid->AddComponent<ComponentMeshCollider>();
    house6->AddComponent<ComponentCollider>();

    Entity* house7 = CreateEntity();
    house7->m_transform.SetPosition(0.f, 0.f, 0.f);
    house7->m_transform.SetScale(1.f);
    //pyramid->m_transform.SetRotationDegrees(-90.f, 0.f, 0.f);

    house7->AddComponent<ComponentMeshRenderer>();
    house7->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::LoadOBJ("../../res/OBJ/House7.obj"));
    house7->GetComponent<ComponentMeshRenderer>()->SetTexture("Mountain");
    //pyramid->AddComponent<ComponentMeshCollider>();
    house7->AddComponent<ComponentCollider>();

    Entity* house8 = CreateEntity();
    house8->m_transform.SetPosition(0.f, 0.f, 0.f);
    house8->m_transform.SetScale(1.f);
    //pyramid->m_transform.SetRotationDegrees(-90.f, 0.f, 0.f);

    house8->AddComponent<ComponentMeshRenderer>();
    house8->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::LoadOBJ("../../res/OBJ/House8.obj"));
    house8->GetComponent<ComponentMeshRenderer>()->SetTexture("Mountain");
    //pyramid->AddComponent<ComponentMeshCollider>();
    house8->AddComponent<ComponentCollider>();

    Entity* puit = CreateEntity();
    puit->m_transform.SetPosition(0.f, 0.f, 0.f);
    puit->m_transform.SetScale(1.f);
    //pyramid->m_transform.SetRotationDegrees(-90.f, 0.f, 0.f);

    puit->AddComponent<ComponentMeshRenderer>();
    puit->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::LoadOBJ("../../res/OBJ/Puit.obj"));
    puit->GetComponent<ComponentMeshRenderer>()->SetTexture("Well");
    //pyramid->AddComponent<ComponentMeshCollider>();
    puit->AddComponent<ComponentCollider>();
	//puit->AddComponent<ComponentLight>()->SetType(LightType::SPOT);
	//puit->AddComponent<ComponentLight>()->SetColor(Color::White);
	//puit->AddComponent<ComponentLight>()->SetRange(50.f);
	//puit->AddComponent<ComponentLight>()->SetIntensity(0.1f);
	//puit->AddComponent<ComponentLight>()->SetStrength(0.1f);

    Entity* trunk = CreateEntity();
    trunk->m_transform.SetPosition(0.f, 0.f, 0.f);
    trunk->m_transform.SetScale(1.f);
    //pyramid->m_transform.SetRotationDegrees(-90.f, 0.f, 0.f);

    trunk->AddComponent<ComponentMeshRenderer>();
    trunk->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::LoadOBJ("../../res/OBJ/Trunk.obj"));
    trunk->GetComponent<ComponentMeshRenderer>()->SetTexture("Trunk");
    //pyramid->AddComponent<ComponentMeshCollider>();
    trunk->AddComponent<ComponentCollider>();

    Entity* Leaf = CreateEntity();
    Leaf->m_transform.SetPosition(0.f, 0.f, 0.f);
    Leaf->m_transform.SetScale(1.f);
    //pyramid->m_transform.SetRotationDegrees(-90.f, 0.f, 0.f);

    Leaf->AddComponent<ComponentMeshRenderer>();
    Leaf->GetComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::LoadOBJ("../../res/OBJ/Leaf.obj"));
    Leaf->GetComponent<ComponentMeshRenderer>()->SetTexture("Leaf");
    //pyramid->AddComponent<ComponentMeshCollider>();
    Leaf->AddComponent<ComponentCollider>();

	//Entity* particle = CreateEntity();
	//particle->m_transform.SetOffset(0.f, 2.f, -1.7f);
	//particle->AddComponent<ComponentParticleEmiter>()->SetAllParameters(200.f, 5.f, 10.f, 10.f, 40, Color::Random, XMFLOAT3(0.f, 0.f, -1.f));

	Entity* light = CreateEntity();
	light->m_transform.SetOffset(0.f, 10.f, 0.f);
	light->AddComponent<ComponentLight>()->SetAllParameters(LightType::POINT, XMFLOAT3(), Color::Yellow, 1.f, 10.f, 2.f, 0, 50);

	//Entity* Cat = CreateEntity();
	//Cat->m_transform.SetPosition(0.f, 5.f, 0.f);
    //Cat->AddChild(particle);
    //Cat->AddChild(pyramid);
    Material* mat = new Material();
    mat->SetColor(Color::DarkBlue);

    Entity* spotLight = em->CreateEntity();
    spotLight->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateSphere());
    spotLight->GetComponent<ComponentMeshRenderer>()->SetMaterial(mat);
    spotLight->m_transform.SetOffset(XMFLOAT3(-35.f, 100.f, 35.f));
    spotLight->m_transform.SetScale(XMFLOAT3(2.f, 2.f, 2.f));

    auto* lightComp = spotLight->AddComponent<ComponentLight>();
    lightComp->SetType(LightType::SPOT);
    lightComp->SetColor(Color::GhostWhite);
    lightComp->SetIntensity(0.06f);
    lightComp->SetRange(120.f);
    lightComp->SetStrength(0.1f);
    lightComp->UseEntityForward(false);
    lightComp->SetDirection(0.f, -1.f, 0.f);
    lightComp->SetAngle(90.f);
    lightComp->SetPenumbra(100.f);
    //CreatePrefabs("Projector", XMFLOAT3(-35.0f, 80.0f, 35.0f));

    //m_player = new Player();
    //m_player->Init();
}

void ScriptTest::Init()
{

}

void ScriptTest::Update(float dt)
{
    float rotCoeff = 0.1f;

    const float periodSeconds = 2.0f;
    const float degPerSec = 360.0f / periodSeconds;
    float deltaRad = XMConvertToRadians(degPerSec * dt);

    m_pEntity->m_transform.Rotate(XMFLOAT3{ deltaRad, deltaRad, 0.0f });

    XMFLOAT3 center(0.f, 0.f, 0.f);
    XMFLOAT3 axis(0.f, 1.f, 0.f);
    float angularSpeed = rotCoeff * XMConvertToRadians(degPerSec);

    m_pEntity->m_transform.WorldOscillation(XMFLOAT3(0.f, 1.f, 0.f), 5.5f, 1.f, dt);
    m_pEntity->m_transform.OrbitAroundAxis(center, axis, 50.f, angularSpeed, dt);
}

std::unique_ptr<Script> ScriptTest::Clone() const
{
    return std::make_unique<ScriptTest>(*this);
}

void ScriptAnimation::Init()
{

}

void ScriptAnimation::Update(float dt)
{
	if (GetKeyDown(Keyboard::SPACE))
        if (auto spriteComp = m_pEntity->GetComponent<ComponentSprite>())
            spriteComp->PlayAnimation(0.1f);

    if (GetKeyUp(Keyboard::SPACE))
        if (auto spriteComp = m_pEntity->GetComponent<ComponentSprite>())
            spriteComp->PlayAnimation(0.5f);
}

std::unique_ptr<Script> ScriptAnimation::Clone() const
{
    return std::unique_ptr<Script>();
}
