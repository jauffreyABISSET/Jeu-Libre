#include "pch.h"
#include "SceneTestProto.h"

Entity* selectWorld;
Entity* labelSelectWorld;

void RoomInformation()
{
    float buttonSpacing = 100.f;

    float buttonWidth = 20.f;
    float buttonHeight = 10.f;
    float texteWidth = 5.f;
    float texteHeight = 6.f;

    selectWorld = GameManager::GetInstance()->GetEntityManager().CreateEntity();
    selectWorld->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing * 2));
    selectWorld->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
    selectWorld->AddComponent<ComponentSprite>()->SetSprite("MainMenuButton");
    //selectWorld->AddComponent<ComponentButton>()->SetOnClickUp(SwitchSceneSelectWorldScene);

    labelSelectWorld = GameManager::GetInstance()->GetEntityManager().CreateEntity();
    labelSelectWorld->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing * 2));
    labelSelectWorld->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
    labelSelectWorld->AddComponent<ComponentText>()->SetFont("Pixel");
    labelSelectWorld->GetComponent<ComponentText>()->SetText("Select World");
}

void EndRoomEvent(Entity* owner)
{
    GameManager::GetInstance()->GetEntityManager().DestroyEntity(selectWorld);
    GameManager::GetInstance()->GetEntityManager().DestroyEntity(labelSelectWorld);

    Entity* endRoomTitle = GameManager::GetInstance()->GetEntityManager().CreateEntity();
    endRoomTitle->AddComponent<ComponentText>()->SetFont("Pixel");
    endRoomTitle->GetComponent<ComponentText>()->SetText("Bien Jouer Vous Avez Terminer La Salle");
    endRoomTitle->m_transform.SetPosition(GetCenterWindowX(), GetCenterWindowY() + GetCenterWindowY() * 0.5);
    endRoomTitle->m_transform.SetScale(XMFLOAT2(3, 2));
}

SceneTestProto::~SceneTestProto()
{

}

void SceneTestProto::Init()
{
    gm = GameManager::GetInstance();
    sm = &gm->GetSceneManager();
    em = &gm->GetEntityManager();
    lm = &gm->GetLightManager();

    // -------- PLAYER --------

    m_player = CreatePrefab("Player", XMFLOAT3(0.f,20.f,0.f ));

    m_player->AddScript<PlayerInputs>();
    m_player->AddScript<ScriptCamera>();
    m_player->AddScript<ScriptStats>();
    m_player->AddScript<ScriptHUI>();
    m_player->AddScript<ScriptPlayerAttack>();

	// -------- ROOM --------

    m_Room1 = CreatePrefabs("Room1");
    m_detroyableWall1 = m_Room1[2];

    m_detroyableWall2 = CreatePrefabs("Room1", XMFLOAT3(45, 0, 0 ))[4];
    m_detroyableWall3 = CreatePrefabs("Room1", XMFLOAT3(70, 0, 0))[4];

    // -------- WEAPON SOCKET --------

    m_weaponSocket = CreateEntity();
    m_weaponSocket->SetName("WeaponSocket");

    m_player->AddChild(m_weaponSocket);
    m_weaponSocket->m_transform.SetOffset(XMFLOAT3{ 0.4f,-0.4f,1.2f });

    // -------- STAFF --------

	m_staff = CreatePrefabs("MageStaff", m_weaponSocket->m_transform.GetPosition(), m_weaponSocket->m_transform.GetQuat());
    m_weaponSocket->AddChild(m_staff[0]);
    m_weaponSocket->AddChild(m_staff[1]);

    // -------- BEAM --------

    m_beam = CreateEntity();
	m_staff[0]->AddChild(m_beam);

    m_beam->m_transform.SetScale({ 0.15f,25.f,0.15f });

    m_beam->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateCylinder());
    m_beam->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(Color::Blue);
    auto* light = m_beam->AddComponent<ComponentLight>();
    light->SetType(LightType::POINT);
    light->SetColor(Color::Blue);
    light->SetRange(20.f);
    light->SetIntensity(0.03f);

    m_beam->SetActive(false);
}

void SceneTestProto::Update(const GameTimer& gt)
{
    float dt = gt.DeltaTime();

    XMFLOAT3 muzzlePos = m_staff[0]->m_transform.GetPosition();

    bool firing = GetButton(Mouse::MOUSELEFT);

    if (firing)
    {
        m_beam->SetActive(true);

        XMVECTOR forward = m_player->m_transform.GetLook();
        XMVECTOR start = XMLoadFloat3(&muzzlePos);
            
      XMVECTOR target = start + forward * 50.f;

        XMFLOAT3 targetPos;
        XMStoreFloat3(&targetPos, target);

        m_beam->m_transform.LookAt(targetPos);
    }
    else
    {
        m_beam->SetActive(false);
    }

    // ray damage (inchangé)
    if (firing)
    {
        XMVECTOR forward = m_player->m_transform.GetLook();

        for (auto* enemy : m_enemies)
        {
            if (!enemy || !enemy->IsActive())
                continue;

            XMFLOAT3 enemyPos =
                enemy->m_transform.GetPosition();
            XMFLOAT3 playerPos =
				m_player->m_transform.GetPosition();

            XMVECTOR toEnemy =
                XMLoadFloat3(&enemyPos) -
                XMLoadFloat3(&playerPos);

            float distance =
                XMVectorGetX(XMVector3Length(toEnemy));

            if (distance > 30.f)
                continue;

            XMVECTOR dir = XMVector3Normalize(toEnemy);

            float dot =
                XMVectorGetX(XMVector3Dot(dir, forward));

            if (dot > 0.98f)
                enemy->SetActive(false);
        }
    }
}

void SceneTestProto::Draw(const GameTimer& gt)
{
} 

void SceneTestProto::CreateEnemies()
{
    Entity* wm = CreateEntity();
}

void SceneTestProto::CreateUI()
{
}

Entity* SceneTestProto::GetPlayer()
{
    return m_player;
}