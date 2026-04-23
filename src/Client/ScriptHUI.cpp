#include "pch.h"
#include "ScriptHUI.h"
#include "ScriptStats.h"

void ScriptHUI::Init()
{
	GameManager* gm = GameManager::GetInstance();
	SceneManager* sm = &gm->GetSceneManager();
	Scene* currentScene = sm->GetCurrentScene();

	m_healthBar = currentScene->CreateEntity();
	m_healthBar->AddComponent<ComponentSprite>()->SetSprite("HUI_health_bar");
	m_healthBar->m_transform.SetPosition(XMFLOAT2{ 25, GetCenterWindowY() * 2 - 80.f });
	m_healthBar->m_transform.SetScale(XMFLOAT2{ 2.f, 2.f });

	m_spriteMovement = currentScene->CreateEntity();
	m_spriteMovement->AddComponent<ComponentSprite>()->SetSprite("Character_Run");
	m_spriteMovement->m_transform.SetPosition(XMFLOAT2{ GetCenterWindowX() * 2 - 25, 20 });
	m_spriteMovement->m_transform.SetScale(XMFLOAT2{ 2.f, 2.f });

	m_spriteAttack = currentScene->CreateEntity();
	m_spriteAttack->AddComponent<ComponentSprite>()->SetSprite("Character_Warrior_Weapon_Animation_Attack_Base");
	m_spriteAttack->m_transform.SetPosition(XMFLOAT2{ GetCenterWindowX() * 2 - 50,GetCenterWindowY() * 2 - 50 });
	m_spriteAttack->m_transform.SetScale(XMFLOAT2{ 0.5f, 0.5f });
}

void ScriptHUI::Display()
{
	if (!m_pEntity) return;

	m_pEntity->SetActive(true);
	m_isDisplaying = true;
	m_timer = 0.f;
}

void ScriptHUI::Update(float dt)
{
	if (!GameManager::GetInstance()->GetWindow()) return;
	
	if (GetKeyDown(Keyboard::Z))
	{
		m_spriteMovement->GetComponent<ComponentSprite>()->PlayAnimation(0.1f, true);
		return;
	}
	if (GetKeyUp(Keyboard::Z))
	{
		m_spriteMovement->GetComponent<ComponentSprite>()->StopAnimation();
		return;
	}

	if (GetButtonDown(Mouse::MOUSELEFT))
	{
		m_spriteAttack->GetComponent<ComponentSprite>()->PlayAnimation(0.1f, false);
		return;
	}

	//int currentHealth = m_pEntity->GetScript<ScriptHealthManager>()->GetCurrentHealth();

	//if (currentHealth != m_prevPlayerHealth && m_healthBar->HasComponent<ComponentSprite>())
	//{
	//	float durationMax = m_healthBar->GetComponent<ComponentSprite>()->GetAnimationDuration();
	//	int healthMax = m_pEntity->GetScript<ScriptHealthManager>()->GetMaxHealth();
	//	float currentTime = durationMax - (currentHealth * durationMax / healthMax);

	//	m_healthBar->GetComponent<ComponentSprite>()->SetAnimationTimePosition(currentTime);

	//	m_prevPlayerHealth = currentHealth;
	//}
}