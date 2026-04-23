#include "pch.h"
#include "UISkillTree.h"

void UISkillTree::Init()
{
	m_gm = GameManager::GetInstance();
	m_sm = &m_gm->GetSceneManager();
	m_em = &m_gm->GetEntityManager();
	m_lm = &m_gm->GetLightManager();

	float buttonWidth = 4.f;
	float buttonHeight = 2.f;
	float texteWidth = 5.f;
	float texteHeight = 6.f;

	float screenWidth = GameManager::GetInstance()->GetWindow()->GetClientWidth();
	float screenHeight = GameManager::GetInstance()->GetWindow()->GetClientHeight();

	float buttonSpacing = screenWidth * 0.1f;

	const float centerX = GetCenterWindowX();
	const float centerY = GetCenterWindowY();

	AppClient* appClient = AppClient::GetAppClient();
	m_stats = appClient->GetLocalPlayer()->GetEntity()->GetScript<ScriptStats>();

	// Background
	Entity* background = CreateEntity();
	background->m_transform.SetPosition(XMFLOAT2(centerX, centerY));
	background->m_transform.SetScale(XMFLOAT2(6, 10.f));
	background->AddComponent<ComponentSprite>()->SetSprite("BackGroundMainMenu");

	// Close Menu
	Entity* buttonExit = CreateEntity();
	buttonExit->m_transform.SetPosition(XMFLOAT2(centerX + centerX * 0.6f, centerY - buttonHeight - buttonSpacing * 2.4f));
	buttonExit->m_transform.SetScale(XMFLOAT2(5, 5));
	buttonExit->AddComponent<ComponentSprite>()->SetSprite("ButtonOn");
	buttonExit->AddComponent<ComponentButton>()->SetOnClickUp([this]() { CloseMenu(); });
	buttonExit->GetComponent<ComponentButton>()->SetHoveringSprite("ButtonOff");

	// Competence Points
	Entity* competencePointsBackGround = CreateEntity();
	competencePointsBackGround->m_transform.SetPosition(XMFLOAT2(centerX - centerX * 0.6f, centerY - buttonHeight - buttonSpacing * 2.7f));
	competencePointsBackGround->m_transform.SetScale(XMFLOAT2(1.5, 1));
	competencePointsBackGround->AddComponent<ComponentSprite>()->SetSprite("BackGroundMainMenu");

	m_PointsToSpend = 0;

	Entity* competencePointsText = CreateEntity();
	competencePointsText->m_transform.SetPosition(XMFLOAT2(centerX - centerX * 0.6f, centerY - buttonHeight - buttonSpacing * 2.7f));
	competencePointsText->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	competencePointsText->AddComponent<ComponentText>()->SetFont("Pixel");
	competencePointsText->GetComponent<ComponentText>()->SetText(std::string("PC : ") + std::to_string(std::lround(m_PointsToSpend)));

	m_pointsText = competencePointsText;

	const int nbButtons = 5;
	const int nlanding = 3;

	const float hOffset = screenWidth * 0.18f;
	const float vOffset = screenHeight * 0.08f;

	const float landingVSpacing = vOffset * 5.0f;
	const int centerLandingIndex = 1;

	XMFLOAT2 buttonPositions[nbButtons] = {
		{ centerX - hOffset, centerY - vOffset },
		{ centerX + hOffset, centerY - vOffset },
		{ centerX,           centerY           },
		{ centerX - hOffset, centerY + vOffset },
		{ centerX + hOffset, centerY + vOffset }
	};

	std::vector<std::string> labels;
	switch (m_playerClass)
	{
	case PlayerClass::NONE:
		labels.assign(nbButtons * nlanding, "");
		break;
	case PlayerClass::ARCHER:
		labels = {
			"DMG","MSP","ASP","HP","CD",
			"DMG","MSP","CD","HP","ASP",
			"MSP","HP","DMG","CD","ASP"
		};
		break;
	case PlayerClass::WARRIOR:
		labels = {
			"DMG","ASP","MSP","CD","HP",
			"CD","ASP","MSP","HP","DMG",
			"MSP","HP","HP","DMG","ASP"
		};
		break;
	case PlayerClass::TANK:
		labels = {
			"DMG","HP","CD","ASP","HP",
			"HP","HP","CD","DMG","MSP",
			"CD","MSP","ASP","HP","HP"
		};
		break;
	case PlayerClass::MAGE:
		labels = {
			"DMG","ASP","CD","ASP","HP",
			"DMG","HP","CD","DMG","MSP",
			"CD","DMG","ASP","HP","DMG"
		};
		break;
	case PlayerClass::HEALER:
		labels = {
			"RGN","ASP","MSP","RNG","HP",
			"RGN","HP","MSP","ASP","RNG",
			"RNG","HP","MSP","ASP","RNG"
		};
		break;
	default:
		labels.assign(nbButtons * nlanding, "");
		break;
	}

	const float globalYOffset = screenHeight * 0.40f;

	int labelIndex = 0;
	for (int i = 0; i < nlanding; ++i)
	{
		float landingShift = (static_cast<float>(i) - static_cast<float>(centerLandingIndex)) * landingVSpacing;

		for (int j = 0; j < nbButtons; ++j)
		{
			float x = buttonPositions[j].x;
			float y = buttonPositions[j].y + landingShift + globalYOffset;

			Entity* btn = CreateEntity();
			btn->m_transform.SetPosition(XMFLOAT2(x, y));
			btn->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
			btn->AddComponent<ComponentSprite>();
			ComponentButton* compBtn = btn->AddComponent<ComponentButton>();
			compBtn->SetAllSprites("ButtonMenuOff", "ButtonMenuHover", "ButtonMenuOn", "ButtonMenuHover", "ButtonMenuOff");
			compBtn->SetOnClickUp([this, labelIndex, btn]() { ApplyStatsToPlayer(labelIndex, btn); });
			compBtn->SetOnHovering([this, labelIndex, btn] { SetDescription(labelIndex, btn); });
			compBtn->SetState(ButtonState::Locked);

			Entity* label = CreateEntity();
			label->m_transform.SetPosition(XMFLOAT2(x, y));
			label->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
			label->AddComponent<ComponentText>()->SetFont("Pixel");
			label->GetComponent<ComponentText>()->SetText(labels[labelIndex]);

			m_labelNames.push_back(labels[labelIndex]);

			const std::string greyPrefix = "<RGBA>(128,128,128,255)";
			label->GetComponent<ComponentText>()->SetText(greyPrefix + labels[labelIndex]);

			CostButton cost;

			if (j == 0 || j == 1)
				cost.layer = 1;
			else if (j == 2)
				cost.layer = 2;
			if (j == 3 || j == 4)
				cost.layer = 3;

			if (i == 0)
				cost.landing = 1;
			else if (i == 1)
				cost.landing = 2;
			else if (i == 2)
				cost.landing = 3;

			cost.button = btn;
			cost.cost = cost.landing + cost.layer;
			cost.unlocked = false;

			m_costButtons.push_back(cost);

			m_buttons.push_back(btn);
			m_buttons.push_back(label);

			++labelIndex;
		}
	}

	//Class Title
	Entity* InfoBackground = CreateEntity();
	InfoBackground->m_transform.SetPosition(XMFLOAT3(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing * 1.7, 1));
	InfoBackground->m_transform.SetScale(XMFLOAT2(buttonWidth * 2, buttonHeight));
	InfoBackground->AddComponent<ComponentSprite>()->SetSprite("MainMenuButton");

	m_classLabel = CreateEntity();
	m_classLabel->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing * 1.7));
	m_classLabel->m_transform.SetScale(XMFLOAT2(texteWidth * 1.1, texteHeight * 1.1));
	m_classLabel->AddComponent<ComponentText>()->SetFont("Pixel");
	m_classLabel->GetComponent<ComponentText>()->SetText("Class : ");

	XMFLOAT3 lblPos = m_classLabel->m_transform.GetPosition();

	float offset = centerY - lblPos.y;

	if (offset < 0.f) offset = -offset;

	m_hiddenTopY = centerY - offset;
	m_hiddenBottomY = centerY + offset;

	//Description Capacity
	Entity* descriptionBackground = CreateEntity();
	descriptionBackground->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), m_hiddenBottomY + centerY * 0.1));
	descriptionBackground->m_transform.SetScale(XMFLOAT2(buttonWidth * 2, buttonHeight * 3));
	descriptionBackground->AddComponent<ComponentSprite>()->SetSprite("MainMenuButton");

	m_description= CreateEntity();
	m_description->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), m_hiddenBottomY));
	m_description->m_transform.SetScale(XMFLOAT2(texteWidth * 0.8, texteHeight * 0.8));
	m_description->AddComponent<ComponentText>()->SetFont("Pixel");

	m_cost = CreateEntity();
	m_cost->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), m_hiddenBottomY - centerY * 0.05));
	m_cost->m_transform.SetScale(XMFLOAT2(texteWidth * 0.8, texteHeight * 0.8));
	m_cost->AddComponent<ComponentText>()->SetFont("Pixel");
}

void UISkillTree::RefreshButtonStates()
{
	if (m_costButtons.size() != m_labelNames.size()) return;

	const std::string greyPrefix = "<RGBA>(128,128,128,255)";
	const std::string whitePrefix = "<RGBA>(255,255,255,255)";

	for (size_t i = 0; i < m_costButtons.size(); ++i)
	{
		size_t labelEntityIndex = i * 2 + 1;
		if (labelEntityIndex >= m_buttons.size()) continue;

		Entity* labelEnt = m_buttons[labelEntityIndex];
		ComponentText* ct = labelEnt->GetComponent<ComponentText>();

		if (m_costButtons[i].unlocked)
			ct->SetText(whitePrefix + m_labelNames[i]);
		else
			ct->SetText(greyPrefix + m_labelNames[i]);
	}
}

void UISkillTree::ApplyStatsToPlayer(int idx, Entity* button)
{
	if (idx < 0 || static_cast<size_t>(idx) >= m_costButtons.size()) return;
	if (!button) return;
	if (!m_stats) return;

	CostButton& cb = m_costButtons[idx];
	if (button != cb.button) return;

	int currentLayer = cb.layer;
	int prevLayer = currentLayer - 1;
	int nextLayer = currentLayer + 1;
	int currentLanding = static_cast<int>(cb.landing);
	Stats& playerStats = m_stats->GetStats();

	if (!cb.unlocked)
	{
		if (prevLayer >= 1)
		{
			bool anyUnlocked = std::any_of(m_costButtons.begin(), m_costButtons.end(),
				[currentLanding, prevLayer](const CostButton& other) {
					return other.landing == currentLanding && other.layer == prevLayer && other.unlocked;
				});

			if (!anyUnlocked)
				return;
		}

		int cost = cb.cost;
		if (m_PointsToSpend < cost) return;

		switch (m_playerClass)
		{
		case PlayerClass::ARCHER:
			switch (idx)
			{
			case 0:	playerStats.AddAttackBoost(15.f); break;
			case 1:	playerStats.AddMovementSpeedBoost(15.f); break;
			case 2:	playerStats.AddAttackSpeedBoost(20.f); break;
			case 3:	playerStats.AddHealthBoost(10.f); break;
			case 4:	playerStats.AddCooldownBoost(10.f); break;

			case 5:	playerStats.AddAttackBoost(15.f); break;
			case 6:	playerStats.AddMovementSpeedBoost(10.f); break;
			case 7:	playerStats.AddCooldownBoost(10.f); break;
			case 8:	playerStats.AddHealthBoost(20.f); break;
			case 9:	playerStats.AddAttackSpeedBoost(25.f); break;

			case 10:playerStats.AddMovementSpeedBoost(25.f); break;
			case 11:playerStats.AddHealthBoost(20.f); break;
			case 12:playerStats.AddAttackBoost(25.f); break;
			case 13:playerStats.AddCooldownBoost(10.f); break;
			case 14:playerStats.AddAttackSpeedBoost(30.f); break;
			}
			break;

		case PlayerClass::WARRIOR:
			switch (idx)
			{
			case 0:	playerStats.AddAttackBoost(10.f); break;
			case 1:	playerStats.AddAttackSpeedBoost(10.f); break;
			case 2:	playerStats.AddMovementSpeedBoost(10.f); break;
			case 3:	playerStats.AddCooldownBoost(15.f); break;
			case 4:	playerStats.AddHealthBoost(15.f); break;

			case 5:	playerStats.AddCooldownBoost(15.f); break;
			case 6:	playerStats.AddAttackSpeedBoost(10.f); break;
			case 7:	playerStats.AddMovementSpeedBoost(10.f); break;
			case 8:	playerStats.AddHealthBoost(15.f); break;
			case 9:	playerStats.AddAttackBoost(15.f); break;

			case 10:playerStats.AddMovementSpeedBoost(10.f); break;
			case 11:playerStats.AddHealthBoost(10.f); break;
			case 12:playerStats.AddHealthBoost(15.f); break;
			case 13:playerStats.AddAttackBoost(15.f); break;
			case 14:playerStats.AddAttackSpeedBoost(30.f); break;
			}
			break;

		case PlayerClass::HEALER:
			switch (idx) {
			case 0:	playerStats.AddRegenBoost(15.f); break;
			case 1:	playerStats.AddAttackSpeedBoost(10.f); break;
			case 2:	playerStats.AddMovementSpeedBoost(10.f); break;
			case 3:	playerStats.AddRegenBoost(15.f); break;
			case 4:	playerStats.AddHealthBoost(10.f); break;

			case 5:	playerStats.AddRegenBoost(15.f); break;
			case 6:	playerStats.AddHealthBoost(20.f); break;
			case 7:	playerStats.AddMovementSpeedBoost(10.f); break;
			case 8:	playerStats.AddAttackSpeedBoost(10.f); break;
			case 9:	playerStats.AddRegenBoost(15.f); break;

			case 10:playerStats.AddRegenBoost(15.f); break;
			case 11:playerStats.AddHealthBoost(20.f); break;
			case 12:playerStats.AddMovementSpeedBoost(10.f); break;
			case 13:playerStats.AddAttackSpeedBoost(15.f); break;
			case 14:playerStats.AddRegenBoost(50.f); break;
			}
			break;

		case PlayerClass::TANK:
			switch (idx)
			{
			case 0:  playerStats.AddAttackBoost(05.f); break;
			case 1:  playerStats.AddHealthBoost(20.f); break;
			case 2:  playerStats.AddCooldownBoost(10.f); break;
			case 3:  playerStats.AddAttackSpeedBoost(10.f); break;
			case 4:  playerStats.AddHealthBoost(20.f); break;

			case 5:  playerStats.AddHealthBoost(20.f); break;
			case 6:  playerStats.AddHealthBoost(20.f); break;
			case 7:  playerStats.AddCooldownBoost(10.f); break;
			case 8:  playerStats.AddAttackBoost(05.f); break;
			case 9:  playerStats.AddMovementSpeedBoost(05.f); break;

			case 10: playerStats.AddCooldownBoost(10.f); break;
			case 11: playerStats.AddMovementSpeedBoost(05.f); break;
			case 12: playerStats.AddAttackSpeedBoost(10.f); break;
			case 13: playerStats.AddHealthBoost(20.f); break;
			case 14: playerStats.AddHealthBoost(40.f); break;
			}
			break;

		case PlayerClass::MAGE:
			switch (idx)
			{
			case 0:  playerStats.AddAttackBoost(15.f); break;
			case 1:  playerStats.AddAttackSpeedBoost(10.f); break;
			case 2:  playerStats.AddCooldownBoost(10.f); break;
			case 3:  playerStats.AddAttackSpeedBoost(10.f); break;
			case 4:  playerStats.AddHealthBoost(10.f); break;

			case 5:  playerStats.AddAttackBoost(15.f); break;
			case 6:  playerStats.AddHealthBoost(10.f); break;
			case 7:  playerStats.AddCooldownBoost(10.f); break;
			case 8:  playerStats.AddAttackBoost(15.f); break;
			case 9:  playerStats.AddMovementSpeedBoost(10.f); break;
					 
			case 10: playerStats.AddCooldownBoost(10.f); break;
			case 11: playerStats.AddAttackBoost(15.f); break;
			case 12: playerStats.AddAttackSpeedBoost(10.f); break;
			case 13: playerStats.AddHealthBoost(10.f); break;
			case 14: playerStats.AddAttackBoost(40.f); break;
			}
			break;
		}

		m_PointsToSpend -= cb.cost;
		m_pointsSpent += cb.cost;
		cb.unlocked = true;
		button->GetComponent<ComponentButton>()->SetState(ButtonState::Clicked);
	}
	else
	{
		if (nextLayer <= 1)
		{
			bool anyUnlocked = std::any_of(m_costButtons.begin(), m_costButtons.end(),
				[currentLanding, nextLayer](const CostButton& other) {
					return other.landing == currentLanding && other.layer == nextLayer && other.unlocked;
				});

			if (!anyUnlocked)
				return;
		}

		// --- refund branch ---
		int cost = cb.cost;

		switch (m_playerClass)
		{
		case PlayerClass::ARCHER:
			switch (idx)
			{
			case 0:	playerStats.RemoveAttackBoost(15.f); break;
			case 1:	playerStats.RemoveMovementSpeedBoost(15.f); break;
			case 2:	playerStats.RemoveAttackSpeedBoost(20.f); break;
			case 3:	playerStats.RemoveHealthBoost(10.f); break;
			case 4:	playerStats.RemoveCooldownBoost(10.f); break;

			case 5:	playerStats.RemoveAttackBoost(15.f); break;
			case 6:	playerStats.RemoveMovementSpeedBoost(10.f); break;
			case 7:	playerStats.RemoveCooldownBoost(10.f); break;
			case 8:	playerStats.RemoveHealthBoost(20.f); break;
			case 9:	playerStats.RemoveAttackSpeedBoost(25.f); break;

			case 10:playerStats.RemoveMovementSpeedBoost(25.f); break;
			case 11:playerStats.RemoveHealthBoost(20.f); break;
			case 12:playerStats.RemoveAttackBoost(25.f); break;
			case 13:playerStats.RemoveCooldownBoost(10.f); break;
			case 14:playerStats.RemoveAttackSpeedBoost(30.f); break;
			}
			break;

		case PlayerClass::WARRIOR:
			switch (idx)
			{
			case 0:	playerStats.RemoveAttackBoost(10.f); break;
			case 1:	playerStats.RemoveAttackSpeedBoost(10.f); break;
			case 2:	playerStats.RemoveMovementSpeedBoost(10.f); break;
			case 3:	playerStats.RemoveCooldownBoost(15.f); break;
			case 4:	playerStats.RemoveHealthBoost(15.f); break;

			case 5:	playerStats.RemoveCooldownBoost(15.f); break;
			case 6:	playerStats.RemoveAttackSpeedBoost(10.f); break;
			case 7:	playerStats.RemoveMovementSpeedBoost(10.f); break;
			case 8:	playerStats.RemoveHealthBoost(15.f); break;
			case 9:	playerStats.RemoveAttackBoost(15.f); break;

			case 10:playerStats.RemoveMovementSpeedBoost(10.f); break;
			case 11:playerStats.RemoveHealthBoost(10.f); break;
			case 12:playerStats.RemoveHealthBoost(15.f); break;
			case 13:playerStats.RemoveAttackBoost(15.f); break;
			case 14:playerStats.RemoveAttackSpeedBoost(30.f); break;
			}
			break;

		case PlayerClass::HEALER:
			switch (idx) {
			case 0:	playerStats.RemoveRegenBoost(15.f); break;
			case 1:	playerStats.RemoveAttackSpeedBoost(10.f); break;
			case 2:	playerStats.RemoveMovementSpeedBoost(10.f); break;
			case 3:	playerStats.RemoveRegenBoost(15.f); break;
			case 4:	playerStats.RemoveHealthBoost(10.f); break;
					
			case 5:	playerStats.RemoveRegenBoost(15.f); break;
			case 6:	playerStats.RemoveHealthBoost(20.f); break;
			case 7:	playerStats.RemoveMovementSpeedBoost(10.f); break;
			case 8:	playerStats.RemoveAttackSpeedBoost(10.f); break;
			case 9:	playerStats.RemoveRegenBoost(15.f); break;
					
			case 10:playerStats.RemoveRegenBoost(15.f); break;
			case 11:playerStats.RemoveHealthBoost(20.f); break;
			case 12:playerStats.RemoveMovementSpeedBoost(10.f); break;
			case 13:playerStats.RemoveAttackSpeedBoost(15.f); break;
			case 14:playerStats.RemoveRegenBoost(50.f); break;
			}
			break;

		case PlayerClass::TANK:
			switch (idx)
			{
			case 0:  playerStats.RemoveAttackBoost(05.f); break;
			case 1:  playerStats.RemoveHealthBoost(20.f); break;
			case 2:  playerStats.RemoveCooldownBoost(10.f); break;
			case 3:  playerStats.RemoveAttackSpeedBoost(10.f); break;
			case 4:  playerStats.RemoveHealthBoost(20.f); break;
					 
			case 5:  playerStats.RemoveHealthBoost(20.f); break;
			case 6:  playerStats.RemoveHealthBoost(20.f); break;
			case 7:  playerStats.RemoveCooldownBoost(10.f); break;
			case 8:  playerStats.RemoveAttackBoost(05.f); break;
			case 9:  playerStats.RemoveMovementSpeedBoost(05.f); break;
					 
			case 10: playerStats.RemoveCooldownBoost(10.f); break;
			case 11: playerStats.RemoveMovementSpeedBoost(05.f); break;
			case 12: playerStats.RemoveAttackSpeedBoost(10.f); break;
			case 13: playerStats.RemoveHealthBoost(20.f); break;
			case 14: playerStats.RemoveHealthBoost(40.f); break;
			}
			break;

		case PlayerClass::MAGE:
			switch (idx)
			{
			case 0:  playerStats.RemoveAttackBoost(15.f); break;
			case 1:  playerStats.RemoveAttackSpeedBoost(10.f); break;
			case 2:  playerStats.RemoveCooldownBoost(10.f); break;
			case 3:  playerStats.RemoveAttackSpeedBoost(10.f); break;
			case 4:  playerStats.RemoveHealthBoost(10.f); break;
					 
			case 5:  playerStats.RemoveAttackBoost(15.f); break;
			case 6:  playerStats.RemoveHealthBoost(10.f); break;
			case 7:  playerStats.RemoveCooldownBoost(10.f); break;
			case 8:  playerStats.RemoveAttackBoost(15.f); break;
			case 9:  playerStats.RemoveMovementSpeedBoost(10.f); break;
					 
			case 10: playerStats.RemoveCooldownBoost(10.f); break;
			case 11: playerStats.RemoveAttackBoost(15.f); break;
			case 12: playerStats.RemoveAttackSpeedBoost(10.f); break;
			case 13: playerStats.RemoveHealthBoost(10.f); break;
			case 14: playerStats.RemoveAttackBoost(40.f); break;
			}
			break;
		}
		m_PointsToSpend += cost;
		m_pointsSpent -= cost;
		cb.unlocked = false;
		button->GetComponent<ComponentButton>()->SetState(ButtonState::Locked);
	}

	if (m_pointsText && m_pointsText->GetComponent<ComponentText>())
		m_pointsText->GetComponent<ComponentText>()->SetText(std::string("PC : ") + std::to_string(std::lround(m_PointsToSpend)));

	RefreshButtonStates();
}
void UISkillTree::SetDescription(int idx, Entity* button)
{
	if (!m_description || idx < 0) return;
	const int total = static_cast<int>(m_costButtons.size());
	if (idx >= total) idx = total - 1;

	std::vector<std::string> descriptions;
	switch (m_playerClass)
	{
	case PlayerClass::ARCHER:
		descriptions = {
			"+15% Damage", "+15% Movement Speed", "+20% Attack Speed", "+10% Health", "-10% Skill Cooldown",
			"+15% Damage", "+10% Movement Speed", "-10% Skill Cooldown", "+20% Health", "+25% Attack Speed",
			"+25% Movement Speed", "+20% Health", "+25% Damage", "-10% Skill Cooldown", "+30% Attack Speed"
		};
		break;
	case PlayerClass::WARRIOR:
		descriptions = {
			"+10% Damage", "+10% Attack Speed", "+10% Movement Speed", "-15% Cooldown", "+15% Health",
			"-15% Cooldown", "+10% Attack Speed", "+10% Movement Speed", "+15% Health", "+15% Damage",
			"+10% Movement Speed", "+10% Health", "+15% Health", "+15% Damage", "+30% Attack Speed"
		};
		break;
	case PlayerClass::HEALER:
		descriptions = {
			"+15% Healing Power", "+10% Attack Speed", "+10% Movement Speed", "+15% Healing Power", "+10% Health",
			"+15% Healing Power", "+20% Health", "+10% Movement Speed", "+10% Attack Speed", "+15% Healing Power",
			"+15% Healing Power", "+20% Health", "+10% Movement Speed", "+15% Attack Speed", "+50% Healing Power"
		};
		break;
	case PlayerClass::TANK:
		descriptions = {
			"+5% Damage", "+20% Health", "-10% Cooldown", "+10% Attack Speed", "+20% Health",
			"+20% Health", "+20% Health", "-10% Cooldown", "+5% Damage", "+5% Movement Speed",
			"-10% Cooldown", "+5% Movement Speed", "+10% Attack Speed", "+20% Health", "+40% Health"
		};
		break;
	case PlayerClass::MAGE:
		descriptions = {
			"+15% Damage", "+10% Attack Speed", "-10% Cooldown", "+10% Attack Speed", "+10% Health",
			"+15% Damage", "+10% Health", "-10% Cooldown", "+15% Damage", "+10% Movement Speed",
			"-10% Cooldown", "+15% Damage", "+10% Attack Speed", "+10% Health", "+40% Damage"
		};
		break;
	default:
		descriptions.assign(15, "");
		break;
	}

	const std::string unlockedPrefix = "<RGBA>(0,255,0,255)";
	const std::string costPrefix = "<RGBA>(255,0,0,255)";

	if (idx >= 0 && idx < m_costButtons.size())
	{
		const CostButton& cb = m_costButtons[idx];

		if (cb.unlocked)
		{
			m_description->GetComponent<ComponentText>()->SetText(unlockedPrefix + descriptions[idx]);
			if (m_cost) m_cost->GetComponent<ComponentText>()->SetText(unlockedPrefix + std::to_string(cb.cost) + " PC");
		}
		else
		{
			m_description->GetComponent<ComponentText>()->SetText(descriptions[idx]);
			if (m_cost) m_cost->GetComponent<ComponentText>()->SetText(costPrefix + std::to_string(cb.cost) + " PC");
		}
	}
	else
	{
		m_description->GetComponent<ComponentText>()->SetText(descriptions[idx]);
		if (m_cost) m_cost->GetComponent<ComponentText>()->SetText("");
	}
}

void UISkillTree::Update(const GameTimer& gt)
{
	int index = 0;

	for (Entity* button : m_buttons)
	{
		if (!button) continue;

		XMFLOAT3 pos = button->m_transform.GetPosition();
		bool visible = (pos.y >= m_hiddenTopY && pos.y <= m_hiddenBottomY);

		button->SetActive(visible);
	}

	bool wheelUp = InputSystem::GetWheelUp();
	bool wheelDown = InputSystem::GetWheelDown();

	if (!wheelUp && !wheelDown) return;

	for (Entity* button : m_buttons) {
		if (!button) continue;
		XMFLOAT3 pos = button->m_transform.GetPosition();

		if (wheelUp) pos.y += m_scrollDelta;
		if (wheelDown) pos.y -= m_scrollDelta;

		button->m_transform.SetPosition(pos);
	}
}

void UISkillTree::Draw(const GameTimer& gt)
{

}

void UISkillTree::NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort)
{

}

void UISkillTree::NetworkSendPacket(UDPSocket* socket)
{

}

void UISkillTree::CloseMenu() {
	m_sm->SetSceneActive<UISkillTree>(false);

	bool anyUIOpen = m_sm->IsSceneActive<UISelectClass>() ||
		m_sm->IsSceneActive<UIPlayerInfo>() ||
		m_sm->IsSceneActive<UISkillTree>() ||
		m_sm->IsSceneActive<UIStartRun>();

	ShowMouseCursor(anyUIOpen);
	LockMouseCursor(!anyUIOpen);
}


void UISkillTree::RefreshForClass(PlayerClass cls)
{
	m_playerClass = cls;

	const int nbButtons = 5;
	const int nlanding = 3;
	std::vector<std::string> labels;
	switch (m_playerClass)
	{
	case PlayerClass::ARCHER:
		labels = { "DMG","MSP","ASP","HP","CD", "DMG","MSP","CD","HP","ASP", "MSP","HP","DMG","CD","ASP" };
		break;
	case PlayerClass::WARRIOR:
		labels = { "DMG","ASP","MSP","CD","HP", "CD","ASP","MSP","HP","DMG", "MSP","HP","HP","DMG","ASP" };
		break;
	case PlayerClass::TANK:
		labels = { "DMG","HP","CD","ASP","HP", "HP","HP","CD","DMG","MSP", "CD","MSP","ASP","HP","HP" };
		break;
	case PlayerClass::MAGE:
		labels = { "DMG","ASP","CD","ASP","HP", "DMG","HP","CD","DMG","MSP", "CD","DMG","ASP","HP","DMG" };
		break;
	case PlayerClass::HEALER:
		labels = { "RGN","ASP","MSP","RNG","HP", "RGN","HP","MSP","ASP","RNG", "RNG","HP","MSP","ASP","RNG" };
		break;
	default:
		labels.assign(nbButtons * nlanding, "");
		break;
	}

	m_labelNames = labels;

	const std::string greyPrefix = "<RGBA>(128,128,128,255)";
	const std::string whitePrefix = "<RGBA>(255,255,255,255)";

	size_t skillCount = XMMin(labels.size(), m_costButtons.size());
	for (size_t i = 0; i < skillCount; ++i)
	{
		size_t labelEntityIndex = i * 2 + 1;
		size_t btnEntityIndex = i * 2;

		// label
		if (labelEntityIndex < m_buttons.size())
		{
			Entity* labelEnt = m_buttons[labelEntityIndex];
			if (labelEnt && labelEnt->GetComponent<ComponentText>())
				labelEnt->GetComponent<ComponentText>()->SetText(greyPrefix + labels[i]);
		}

		if (btnEntityIndex < m_buttons.size())
		{
			Entity* btnEnt = m_buttons[btnEntityIndex];
			if (btnEnt && btnEnt->GetComponent<ComponentButton>())
				btnEnt->GetComponent<ComponentButton>()->SetState(ButtonState::Locked);
		}

		if (i < m_costButtons.size())
		{
			m_costButtons[i].unlocked = false;
		}
	}

	if (m_description && m_description->GetComponent<ComponentText>())
		m_description->GetComponent<ComponentText>()->SetText("");

	if (m_stats && m_pointsText && m_pointsText->GetComponent<ComponentText>())
	{
		m_PointsToSpend = m_stats->GetStats().GetLevel() - m_pointsSpent;
		m_pointsText->GetComponent<ComponentText>()->SetText(std::string("PC : ") + std::to_string(std::lround(m_PointsToSpend)));
	}

	if (m_classLabel && m_classLabel->GetComponent<ComponentText>())
	{
		std::string className;
		if (m_stats) className = m_stats->GetClassTypeName();
		else {
			switch (m_playerClass)
			{
			case PlayerClass::ARCHER: className = "Archer"; break;
			case PlayerClass::WARRIOR: className = "Warrior"; break;
			case PlayerClass::TANK: className = "Tank"; break;
			case PlayerClass::MAGE: className = "Mage"; break;
			case PlayerClass::HEALER: className = "Healer"; break;
			default: className = "None"; break;
			}
		}
		m_classLabel->GetComponent<ComponentText>()->SetText(std::string("Class : ") + className);
	}

	RefreshButtonStates();
}