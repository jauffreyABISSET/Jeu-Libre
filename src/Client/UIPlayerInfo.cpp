#include "pch.h"
#include "UIPlayerInfo.h"

UIPlayerInfo::UIPlayerInfo()
{

}

void UIPlayerInfo::CloseMenu()
{
	m_sm->SetSceneActive<UIPlayerInfo>(false);
}

void UIPlayerInfo::RefreshTexts()
{

	Lobby* lobbyScene = m_sm->GetScene<Lobby>();
	if (!lobbyScene) return;
	Player* player = lobbyScene->GetPlayer();
	if (!player) return;
	Entity* playerEntity = player->GetEntity();
	if (!playerEntity) return;

	ScriptStats* stats = playerEntity->GetScript<ScriptStats>();
	ScriptWeapon* weapon = playerEntity->GetScript<ScriptWeapon>();
	if (!stats || !weapon) return;

	int i = 0;
	if (i < (int)m_scrollText.size() && m_scrollText[i])
		m_scrollText[i]->GetComponent<ComponentText>()->SetText(std::string("Level : ") + std::to_string(std::lround(stats->GetStats().basicStats.level)));
	++i;
	if (i < (int)m_scrollText.size() && m_scrollText[i])
		m_scrollText[i]->GetComponent<ComponentText>()->SetText(std::string("Attack Damage : ") + std::to_string(std::lround(stats->GetStats().GetAttack())));
	++i;
	if (i < (int)m_scrollText.size() && m_scrollText[i])
		m_scrollText[i]->GetComponent<ComponentText>()->SetText(std::string("HP : ") + std::to_string(std::lround(stats->GetStats().GetHealth())));
	++i;
	if (i < (int)m_scrollText.size() && m_scrollText[i])
		m_scrollText[i]->GetComponent<ComponentText>()->SetText(std::string("Defense : ") + std::to_string(std::lround(stats->GetStats().GetResistance())));
	++i;
	if (i < (int)m_scrollText.size() && m_scrollText[i])
		m_scrollText[i]->GetComponent<ComponentText>()->SetText(std::string("Movement Speed : ") + std::to_string(std::lround(stats->GetStats().GetMoveSpeed())));
	++i;
	if (i < (int)m_scrollText.size() && m_scrollText[i])
		m_scrollText[i]->GetComponent<ComponentText>()->SetText(std::string("Attack Speed : ") + std::to_string(std::lround(stats->GetStats().GetAttackSpeed())));
	++i;
	if (i < (int)m_scrollText.size() && m_scrollText[i])
		m_scrollText[i]->GetComponent<ComponentText>()->SetText(std::string("Critical Rate : ") + std::to_string(std::lround(stats->GetStats().GetCriticalChance())) + "%");
	++i;
	if (i < (int)m_scrollText.size() && m_scrollText[i])
		m_scrollText[i]->GetComponent<ComponentText>()->SetText(std::string("Critical Damage : ") + std::to_string(std::lround(stats->GetStats().GetCriticalDamage())) + "%");
	++i;
	if (i < (int)m_scrollText.size() && m_scrollText[i])
		m_scrollText[i]->GetComponent<ComponentText>()->SetText(std::string("CD reduction : ") + std::to_string(std::lround(stats->GetStats().GetCooldown())) + "%");
	++i;
	if (i < (int)m_scrollText.size() && m_scrollText[i])
		m_scrollText[i]->GetComponent<ComponentText>()->SetText(std::string("Regen : ") + std::to_string(std::lround(stats->GetStats().GetRegen())));
	++i;
	if (i < (int)m_scrollText.size() && m_scrollText[i])
		m_scrollText[i]->GetComponent<ComponentText>()->SetText(std::string("Equiped Weapon : ") + weapon->GetName());
	++i;
	if (i < (int)m_scrollText.size() && m_scrollText[i])
		m_scrollText[i]->GetComponent<ComponentText>()->SetText(std::string("Total XP : ") + std::to_string(std::lround(stats->GetStats().GetExperience())));

	if (m_classLabel && m_classLabel->GetComponent<ComponentText>())
	{
		m_classLabel->GetComponent<ComponentText>()->SetText(std::string("Class : ") + stats->GetClassTypeName());
	}
}

void UIPlayerInfo::Init()
{
	m_gm = GameManager::GetInstance();
	m_em = &m_gm->GetEntityManager();
	m_sm = &m_gm->GetSceneManager();
	m_em = &m_gm->GetEntityManager();

	Lobby* lobbyScene = m_sm->GetScene<Lobby>();
	Player* player = lobbyScene->GetPlayer();
	Entity* playerEntity = player->GetEntity();

	ScriptStats* stats = playerEntity->GetScript<ScriptStats>();
	ScriptWeapon* weapon = playerEntity->GetScript<ScriptWeapon>();

	float buttonWidth = 4.f;
	float buttonHeight = 2.f;
	float texteWidth = 5.f;
	float texteHeight = 6.f;
	float buttonSpacing = 100;
	float screenWidth = GameManager::GetInstance()->GetWindow()->GetClientWidth();
	float screenHeight = GameManager::GetInstance()->GetWindow()->GetClientHeight();
	float screenRatio = screenWidth / screenHeight;

	//Background
	Entity* background = CreateEntity();
	background->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY()));
	background->m_transform.SetScale(XMFLOAT2(6, 8.5));
	background->AddComponent<ComponentSprite>()->SetSprite("BackGroundMainMenu");

	//Close Menu
	Entity* buttonExit = CreateEntity();
	buttonExit->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() + GetCenterWindowX() * 0.6, GetCenterWindowY() - buttonHeight - buttonSpacing * 2.4));
	buttonExit->m_transform.SetScale(XMFLOAT2(5, 5));
	buttonExit->AddComponent<ComponentSprite>()->SetSprite("ButtonOn");
	buttonExit->AddComponent<ComponentButton>()->SetOnClickUp([this]() { CloseMenu(); });
	buttonExit->GetComponent<ComponentButton>()->SetHoveringSprite("ButtonOff");

	//Level
	Entity* labelLevel = CreateEntity();
	labelLevel->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing * 1));
	labelLevel->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelLevel->AddComponent<ComponentText>()->SetFont("Pixel");
	labelLevel->GetComponent<ComponentText>()->SetText(std::string("Level : "));
	m_scrollText.push_back(labelLevel);

	//Attack
	Entity* labelAttack = CreateEntity();
	labelAttack->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing * 0.6));
	labelAttack->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelAttack->AddComponent<ComponentText>()->SetFont("Pixel");
	labelAttack->GetComponent<ComponentText>()->SetText(std::string("Attack Damage : "));
	m_scrollText.push_back(labelAttack);

	//Life
	Entity* labelLife = CreateEntity();
	labelLife->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing * 0.2));
	labelLife->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelLife->AddComponent<ComponentText>()->SetFont("Pixel");
	labelLife->GetComponent<ComponentText>()->SetText(std::string("HP : "));
	m_scrollText.push_back(labelLife);

	//Defense
	Entity* labelDefense = CreateEntity();
	labelDefense->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 0.2));
	labelDefense->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelDefense->AddComponent<ComponentText>()->SetFont("Pixel");
	labelDefense->GetComponent<ComponentText>()->SetText(std::string("Defense : "));
	m_scrollText.push_back(labelDefense);

	//Movement Speed
	Entity* labelMovementSpeed = CreateEntity();
	labelMovementSpeed->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 0.6));
	labelMovementSpeed->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelMovementSpeed->AddComponent<ComponentText>()->SetFont("Pixel");
	labelMovementSpeed->GetComponent<ComponentText>()->SetText(std::string("Movement Speed : "));
	m_scrollText.push_back(labelMovementSpeed);

	//Attack Speed
	Entity* labelAttackSpeed = CreateEntity();
	labelAttackSpeed->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 1));
	labelAttackSpeed->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelAttackSpeed->AddComponent<ComponentText>()->SetFont("Pixel");
	labelAttackSpeed->GetComponent<ComponentText>()->SetText(std::string("Attack Speed : "));
	m_scrollText.push_back(labelAttackSpeed);

	//Crit Chance
	Entity* labelCritChance = CreateEntity();
	labelCritChance->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 1.4));
	labelCritChance->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelCritChance->AddComponent<ComponentText>()->SetFont("Pixel");
	labelCritChance->GetComponent<ComponentText>()->SetText(std::string("Critical Rate : ") + "%");
	m_scrollText.push_back(labelCritChance);

	//Crit Damage
	Entity* labelCritDamage = CreateEntity();
	labelCritDamage->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 1.8));
	labelCritDamage->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelCritDamage->AddComponent<ComponentText>()->SetFont("Pixel");
	labelCritDamage->GetComponent<ComponentText>()->SetText(std::string("Critical Damage : ") + "%");
	m_scrollText.push_back(labelCritDamage);

	//Cooldown Reduction
	Entity* labelCooldownReduction = CreateEntity();
	labelCooldownReduction->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 2.2));
	labelCooldownReduction->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelCooldownReduction->AddComponent<ComponentText>()->SetFont("Pixel");
	labelCooldownReduction->GetComponent<ComponentText>()->SetText(std::string("CD reduction : ") + "%");
	m_scrollText.push_back(labelCooldownReduction);

	//Regen Rate
	Entity* labelRegenRate = CreateEntity();
	labelRegenRate->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 2.6));
	labelRegenRate->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelRegenRate->AddComponent<ComponentText>()->SetFont("Pixel");
	labelRegenRate->GetComponent<ComponentText>()->SetText(std::string("Regen : "));
	m_scrollText.push_back(labelRegenRate);

	//Equiped Weapon
	Entity* labelEquipedWeapon = CreateEntity();
	labelEquipedWeapon->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 3));
	labelEquipedWeapon->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelEquipedWeapon->AddComponent<ComponentText>()->SetFont("Pixel");
	labelEquipedWeapon->GetComponent<ComponentText>()->SetText(std::string("Equiped Weapon : ") + weapon->GetName());
	m_scrollText.push_back(labelEquipedWeapon);

	//Total XP
	Entity* labelTotalXP = CreateEntity();
	labelTotalXP->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 3.4));
	labelTotalXP->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelTotalXP->AddComponent<ComponentText>()->SetFont("Pixel");
	labelTotalXP->GetComponent<ComponentText>()->SetText(std::string("Total XP : "));
	m_scrollText.push_back(labelTotalXP);

	//Class Title
	Entity* InfoBackground = CreateEntity();
	InfoBackground->m_transform.SetPosition(XMFLOAT3(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing * 1.7, 1));
	InfoBackground->m_transform.SetScale(XMFLOAT2(buttonWidth * 2, buttonHeight));
	InfoBackground->AddComponent<ComponentSprite>()->SetSprite("MainMenuButton");

	m_classLabel = CreateEntity();
	m_classLabel->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing * 1.7));
	m_classLabel->m_transform.SetScale(XMFLOAT2(texteWidth * 1.1, texteHeight * 1.1));
	m_classLabel->AddComponent<ComponentText>()->SetFont("Pixel");
	m_classLabel->GetComponent<ComponentText>()->SetText(std::string("Class : "));

	XMFLOAT3 lblPos = m_classLabel->m_transform.GetPosition();

	float centerY = GetCenterWindowY();
	float offset = centerY - lblPos.y;

	if (offset < 0.f) offset = -offset;

	m_hiddenTopY = centerY - offset;
	m_hiddenBottomY = centerY + offset;
}

void UIPlayerInfo::Update(const GameTimer& gt)
{
	// detection activation
	bool isActive = m_sm->IsSceneActive<UIPlayerInfo>();
	if (isActive && !m_wasActive)
	{
		RefreshTexts();
	}
	m_wasActive = isActive;

	for (Entity* button : m_scrollText) 
	{
		if (!button) continue;

		XMFLOAT3 pos = button->m_transform.GetPosition();
		bool visible = (pos.y >= m_hiddenTopY && pos.y <= m_hiddenBottomY);

		button->SetActive(visible);
	}

	bool wheelUp = InputSystem::GetWheelUp();
	bool wheelDown = InputSystem::GetWheelDown();

	if (!wheelUp && !wheelDown) return;

	for (Entity* button : m_scrollText) {
		if (!button) continue;
		XMFLOAT3 pos = button->m_transform.GetPosition();

		if (wheelUp) pos.y += m_scrollDelta;
		if (wheelDown) pos.y -= m_scrollDelta;

		button->m_transform.SetPosition(pos);
	}
}

void UIPlayerInfo::Draw(const GameTimer& gt)
{

}

void UIPlayerInfo::NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort)
{

}

void UIPlayerInfo::NetworkSendPacket(UDPSocket* socket)
{

}