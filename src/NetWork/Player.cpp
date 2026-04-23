#include "pch.h"
#include "Player.h"

Player::Player(PlayerClass type)
{
    m_playerClass = type;
    Init();
}

Player::~Player()
{

}

void Player::Init()
{
    SceneManager& sm = GameManager::GetInstance()->GetSceneManager();

	m_pPlayerEntity = sm.GetCurrentScene()->CreateEntity();
    m_pPlayerEntity->m_transform.SetPosition(-30.f, 200.f, 40.f);
    m_pPlayerEntity->m_transform.SetScale(0.3f, 0.3f, 0.3f);
    m_pPlayerEntity->AddScript<ScriptTeleport>()->SetInitialPos(m_pPlayerEntity->m_transform.GetPosition());

    m_pPlayerEntity->AddComponent<ComponentMeshRenderer>()->SetGeometry(GeometryFactory::CreateSphere());
    m_pPlayerEntity->GetComponent<ComponentMeshRenderer>()->GetMaterial()->SetColor(Color::Magenta);
    m_pPlayerEntity->GetComponent<ComponentMeshRenderer>()->SetVisible(false);

	m_pPlayerEntity->AddComponent<ComponentSphereCollider>();
	m_pPlayerEntity->AddComponent<ComponentCollider>();

	m_pWeaponSocket = sm.GetCurrentScene()->CreateEntity();
    m_pWeaponSocket->SetName("WeaponSocket");
    m_pWeaponSocket->m_transform.SetOffset(-0.4f, 0.f, 0.5f);
    m_pWeaponSocket->SetParent(m_pPlayerEntity);

    m_pPlayerEntity->AddScript<ScriptStats>();

    if (m_playerClass != PlayerClass::NONE)
    {
        m_pPlayerEntity->AddScript<ScriptPlayerAttack>();
    }
}

Entity* Player::GetEntity()
{
    return m_pPlayerEntity;
}

PlayerClass Player::GetPlayerClass() const
{
    if (m_pPlayerEntity && m_pPlayerEntity->GetScript<ScriptStats>())
        return m_pPlayerEntity->GetScript<ScriptStats>()->GetPlayerClass();

    return PlayerClass::NONE;
}

void Player::SetPlayerClass(PlayerClass classs)
{

}

void Player::SetEquipedWeapon(Entity* obj, WeaponType weapon) {

    for (Entity* e : m_pWeaponSocket->GetChildren()) {
		if (!e) continue;
        e->SetDestroyed(true);
    }
    m_pWeaponSocket->RemoveChildren();

    if (obj) {
        m_pWeaponSocket->AddChild(obj, true);
    }

    if (m_pPlayerEntity && m_pPlayerEntity->HasScript<ScriptStats>()) {
        ScriptStats* stats = m_pPlayerEntity->GetScript<ScriptStats>();
        stats->SetEquipedWeaponType(weapon);
    }
}


Entity* Player::SwitchWepon(Entity* objectif)
{
    if (!objectif) return nullptr;

    Entity* currentWeapon = nullptr;
    for (Entity* e : m_pWeaponSocket->GetChildren()) {
        if (!e) continue;
        currentWeapon = e;
        break;
    }

    XMFLOAT3 groundPos = objectif->m_transform.GetPosition();

    objectif->SetParent(nullptr, true);

    m_pWeaponSocket->RemoveChildren();
    m_pWeaponSocket->AddChild(objectif, true);

    if (currentWeapon) {
        currentWeapon->SetParent(nullptr, true);
        currentWeapon->m_transform.SetPosition(groundPos);
    }

    return currentWeapon;
}