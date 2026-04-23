#include "pch.h"
#include "UISelectClass.h"

void UISelectClass::Init()
{
	ShowMouseCursor(false);
	LockMouseCursor(true);

	m_gm = GameManager::GetInstance();
	m_em = &m_gm->GetEntityManager();
	m_sm = &m_gm->GetSceneManager();
	m_em = &m_gm->GetEntityManager();

	float buttonWidth = 6.f;
	float buttonHeight = 3.f;
	float texteWidth = 5.f;
	float texteHeight = 6.f;
	float buttonSpacing = 100;

	float screenWidth = GameManager::GetInstance()->GetWindow()->GetClientWidth();
	float screenHeight = GameManager::GetInstance()->GetWindow()->GetClientHeight();

	float centerX = GetCenterWindowX();
	float centerY = GetCenterWindowY();

	constexpr int nbButtons = 5;
	float paddingX = screenWidth / static_cast<float>(nbButtons + 1);

	//Background
	Entity* background = CreateEntity();
	background->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY()));
	background->m_transform.SetScale(XMFLOAT2(10, 10));
	background->AddComponent<ComponentSprite>()->SetSprite("BackGroundMainMenu");

	//Class Title
	Entity* selectClassBackground = CreateEntity();
	selectClassBackground->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing * 1.7));
	selectClassBackground->m_transform.SetScale(XMFLOAT2(buttonWidth * 1.4, buttonHeight * 1.2));
	selectClassBackground->AddComponent<ComponentSprite>()->SetSprite("MainMenuButton");

	Entity* labelClassName = CreateEntity();
	labelClassName->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing * 1.7));
	labelClassName->m_transform.SetScale(XMFLOAT2(texteWidth * 1.2, texteHeight * 1.2));
	labelClassName->AddComponent<ComponentText>()->SetFont("Pixel");
	labelClassName->GetComponent<ComponentText>()->SetText("Select Your Class");

	// Close Menu
	Entity* buttonExit = CreateEntity();
	buttonExit->m_transform.SetPosition(XMFLOAT2(screenWidth - centerY * 0.1, centerY - buttonHeight - buttonSpacing * 2.4f));
	buttonExit->m_transform.SetScale(XMFLOAT2(5, 5));
	buttonExit->AddComponent<ComponentSprite>()->SetSprite("ButtonOn");
	buttonExit->AddComponent<ComponentButton>()->SetOnClickUp([this]() { CloseMenu(); });
	buttonExit->GetComponent<ComponentButton>()->SetHoveringSprite("ButtonOff");

	struct ClassDef { PlayerClass cls; const char* label; };
	const ClassDef classes[nbButtons] = {
		{ PlayerClass::TANK,    "Tank"    },
		{ PlayerClass::WARRIOR, "Warrior" },
		{ PlayerClass::HEALER,  "Healer"  },
		{ PlayerClass::MAGE,    "Mage"    },
		{ PlayerClass::ARCHER,  "Archer"  }
	};

	float buttonY = GetCenterWindowY();
	float labelY = GetCenterWindowY();

	for (int i = 0; i < nbButtons; ++i)
	{
		float x = paddingX * static_cast<float>(i + 1);

		Entity* btn = CreateEntity();
		btn->m_transform.SetPosition(XMFLOAT2(x, buttonY));
		btn->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
		btn->AddComponent<ComponentSprite>();
		auto* compBtn = btn->AddComponent<ComponentButton>();
		compBtn->SetAllSprites("ButtonMenuOff", "ButtonMenuHover", "ButtonMenuOn");

		Entity* label = CreateEntity();
		label->m_transform.SetPosition(XMFLOAT2(x, labelY));
		label->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
		label->AddComponent<ComponentText>()->SetFont("Pixel");
		label->GetComponent<ComponentText>()->SetText(classes[i].label);

		PlayerClass cls = classes[i].cls;
		compBtn->SetOnClickUp([this, cls]() { SelectedClass(cls); });
		compBtn->SetOnHovering([this, cls]() { DisplayInfoClass(cls); });
		m_buttons.push_back(btn);
	}

	//Info Text
	m_infoText = CreateEntity();
	m_infoText->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 0.6f));
	m_infoText->m_transform.SetScale(XMFLOAT2(texteWidth * 0.8f, texteHeight * 0.8f));
	m_infoText->AddComponent<ComponentText>()->SetFont("Pixel");

	m_infoStats = CreateEntity();
	m_infoStats->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing * 1.6f));
	m_infoStats->m_transform.SetScale(XMFLOAT2(texteWidth * 0.8f, texteHeight * 0.8f));
	m_infoStats->AddComponent<ComponentText>()->SetFont("Pixel");
}

void UISelectClass::Update(const GameTimer& gt)
{
}

void UISelectClass::Draw(const GameTimer& gt)
{
}

void UISelectClass::NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort)
{
}

void UISelectClass::NetworkSendPacket(UDPSocket* socket)
{
}

void UISelectClass::CloseMenu()
{
	m_sm->SetSceneActive<UISelectClass>(false);

	bool anyUIOpen = m_sm->IsSceneActive<UISelectClass>() ||
		m_sm->IsSceneActive<UIPlayerInfo>() ||
		m_sm->IsSceneActive<UISkillTree>() ||
		m_sm->IsSceneActive<UIStartRun>();

	ShowMouseCursor(anyUIOpen);
	LockMouseCursor(!anyUIOpen);
}

void UISelectClass::SelectedClass(PlayerClass playerClass)
{
	Entity* player = m_sm->GetScene<Lobby>()->GetPlayer()->GetEntity();
	ScriptStats* stats = nullptr;

	if (!player->HasScript<ScriptStats>()) {
		player->AddScript<ScriptStats>();
		player->GetScript<ScriptStats>()->SetClass(playerClass);
		stats = player->GetScript<ScriptStats>();
	}
	else {
		stats = player->GetScript<ScriptStats>();
		stats->SetClass(playerClass);
	}

	stats->SetClass(playerClass);

	if (auto st = GameManager::GetInstance()->GetSceneManager().GetScene<UISkillTree>())
	{
		st->RefreshForClass(playerClass);
	}

	for (size_t i = 0; i < m_buttons.size(); ++i)
	{
		ComponentButton* btnComp = m_buttons[i]->GetComponent<ComponentButton>();

		if (btnComp->IsHovering()) 
			continue;
		else 
			btnComp->SetState(ButtonState::Default);
	}

	AppClient* appClient = AppClient::GetAppClient();
	Player* localplayer = appClient->GetLocalPlayer();
	Entity* playerEntity = localplayer->GetEntity();
	XMFLOAT3 playerPos = playerEntity->m_transform.GetPosition();
	Entity* weapon = nullptr;
	WeaponType playerWeapon = WeaponType::NONE;

	//TODO Create Basic Item for each class
	switch (playerClass) {
	case PlayerClass::TANK:
		playerWeapon = WeaponType::HEAVYHAMMER;
		weapon = Itemfactory::Item::GetSpecificWeapon(m_sm->GetCurrentScene(), playerPos, playerWeapon);
		break;
	case PlayerClass::WARRIOR:
		playerWeapon = WeaponType::EARTHQUAKESWORD;
		weapon = Itemfactory::Item::GetSpecificWeapon(m_sm->GetCurrentScene(), playerPos, playerWeapon);
		break;
	case PlayerClass::HEALER:
		playerWeapon = WeaponType::LIFEGRIMOIRE;
		weapon = Itemfactory::Item::GetSpecificWeapon(m_sm->GetCurrentScene(), playerPos, playerWeapon);
		break;
	case PlayerClass::MAGE:
		playerWeapon = WeaponType::METORSTAFF;
		weapon = Itemfactory::Item::GetSpecificWeapon(m_sm->GetCurrentScene(), playerPos, playerWeapon);
		break;
	case PlayerClass::ARCHER:
		playerWeapon = WeaponType::LONGBOW;
		weapon = Itemfactory::Item::GetSpecificWeapon(m_sm->GetCurrentScene(), playerPos, playerWeapon);
		break;
	default:
		break;
	}
	localplayer->SetEquipedWeapon(weapon, playerWeapon);
}

void UISelectClass::DisplayInfoClass(PlayerClass playerClass)
{
	Stats stats;

	std::string info;
	std::string statisticsInfo;

	std::vector<Stats> classStats = {
		ARCHER().stats,
		WARRIOR().stats,
		HEALER().stats,
		TANK().stats,
		MAGE().stats,
	};

	int index = static_cast<int>(playerClass);

	switch (playerClass)
	{
	case PlayerClass::TANK:
	{
		TANK tank;
		info = "Tank : High health, low damage, slow movement.";
		break;
	}
	case PlayerClass::WARRIOR:
	{
		info = "Warrior : Balanced health and damage, medium movement.";
		break;
	}
	case PlayerClass::HEALER:
	{
		info = "Healer : Low health, low damage, fast movement, can heal self and allies.";
		break;
	}
	case PlayerClass::MAGE:
	{
		info = "Mage : Low health, high damage, slow movement.";
		MAGE mage;
		break;
	}
	case PlayerClass::ARCHER:
	{
		info = "Archer : Medium health, medium damage, fast movement.";
		break;
	}
	default:
		info = "Unknown class.";
		break;
	}

	const Stats& s = classStats.at(index);

	statisticsInfo =
		std::to_string(std::lround(s.GetHealth())) + " HP\n" +
		std::to_string(std::lround(s.GetAttack())) + " ATK\n" +
		std::to_string(std::lround(s.GetMoveSpeed())) + " MVSPEED\n" +
		std::to_string(std::lround(s.GetAttackSpeed())) + " ATKSPEED\n" +
		std::to_string(std::lround(s.GetResistance())) + " RESISTANCE\n" +
		std::to_string(std::lround(s.GetRegen())) + " REGEN\n";

	m_infoText->GetComponent<ComponentText>()->SetText(info);
	m_infoStats->GetComponent<ComponentText>()->SetText(statisticsInfo);
}

