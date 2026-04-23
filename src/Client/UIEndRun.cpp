#include "pch.h"
#include "UIEndRun.h"

void UIEndRun::SetRunStats(const CurrentRunStats& runStats)
{
	m_runStats = runStats;
	m_bonusApplied = false;
}

void UIEndRun::Init()
{
	m_gm = GameManager::GetInstance();
	m_em = &m_gm->GetEntityManager();
	m_sm = &m_gm->GetSceneManager();

	float buttonWidth = 4.f;
	float buttonHeight = 2.f;
	float texteWidth = 5.f;
	float texteHeight = 6.f;
	float buttonSpacing = 100.f;

	float screenWidth = GameManager::GetInstance()->GetWindow()->GetClientWidth();
	float screenHeight = GameManager::GetInstance()->GetWindow()->GetClientHeight();

	float screenRatio = screenWidth / screenHeight;
	Entity* playerEntity = AppClient::GetAppClient()->GetLocalPlayer()->GetEntity();
	m_stats = playerEntity->GetScript<ScriptStats>();

	// Background
	Entity* background = CreateEntity();
	background->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY()));
	background->m_transform.SetScale(XMFLOAT2(6, 8.5));
	background->AddComponent<ComponentSprite>()->SetSprite("BackGroundMainMenu");

	float centerX = GetCenterWindowX();
	float centerY = GetCenterWindowY();

	float headerY = centerY - buttonHeight - buttonSpacing * 1.7f;

	float classY = headerY + buttonSpacing * 0.6f;
	float difficultyY = classY + buttonSpacing * 0.5f;
	float totalTimeY = difficultyY + buttonSpacing * 1.2f;
	float totalXPY = totalTimeY + buttonSpacing * 0.5f;
	float totalKillsY = totalXPY + buttonSpacing * 0.5f;

	// Close Menu
	Entity* buttonExit = CreateEntity();
	buttonExit->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() + GetCenterWindowX() * 0.6, GetCenterWindowY() - buttonHeight - buttonSpacing * 2.4));
	buttonExit->m_transform.SetScale(XMFLOAT2(5, 5));
	buttonExit->AddComponent<ComponentSprite>()->SetSprite("ButtonOn");
	buttonExit->AddComponent<ComponentButton>()->SetOnClickUp([this]() { CloseMenu(); });
	buttonExit->GetComponent<ComponentButton>()->SetHoveringSprite("ButtonOff");

	// End Run background
	Entity* EndRunBackground = CreateEntity();
	EndRunBackground->m_transform.SetPosition(XMFLOAT3(centerX, headerY, 0.5f));
	EndRunBackground->m_transform.SetScale(XMFLOAT2(buttonWidth * 1.5, buttonHeight));
	EndRunBackground->AddComponent<ComponentSprite>()->SetSprite("MainMenuButton");

	Entity* labelEndRun = CreateEntity();
	labelEndRun->m_transform.SetPosition(XMFLOAT3(centerX, headerY, 1.1f));
	labelEndRun->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelEndRun->AddComponent<ComponentText>()->SetFont("Pixel");
	labelEndRun->GetComponent<ComponentText>()->SetText("Game Over");

	// Class
	m_classLabel = CreateEntity();
	m_classLabel->m_transform.SetPosition(XMFLOAT2(centerX, classY));
	m_classLabel->m_transform.SetScale(XMFLOAT2(texteWidth * 1.1f, texteHeight * 1.1f));
	m_classLabel->AddComponent<ComponentText>()->SetFont("Pixel");
	m_classLabel->GetComponent<ComponentText>()->SetText(std::string("Class : ") + (m_stats ? m_stats->GetClassTypeName() : "None"));

	// Difficulty Label 
	m_difficultyLabel = CreateEntity();
	m_difficultyLabel->m_transform.SetPosition(XMFLOAT2(centerX, difficultyY));
	m_difficultyLabel->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	m_difficultyLabel->AddComponent<ComponentText>()->SetFont("Pixel");
	m_difficultyLabel->GetComponent<ComponentText>()->SetText(std::string("Difficulty : ") + std::to_string(m_difficulty));

	// Total Run Time
	m_totalTimeLabel = CreateEntity();
	m_totalTimeLabel->m_transform.SetPosition(XMFLOAT2(centerX, totalTimeY));
	m_totalTimeLabel->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	m_totalTimeLabel->AddComponent<ComponentText>()->SetFont("Pixel");
	m_totalTimeLabel->GetComponent<ComponentText>()->SetText("Total Run Time : ");

	// Total XP Win
	m_totalXPLabel = CreateEntity();
	m_totalXPLabel->m_transform.SetPosition(XMFLOAT2(centerX, totalXPY));
	m_totalXPLabel->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	m_totalXPLabel->AddComponent<ComponentText>()->SetFont("Pixel");
	m_totalXPLabel->GetComponent<ComponentText>()->SetText(std::string("Total XP Win : ") + std::to_string(std::lround(m_stats->GetStats().GetExperience())));

	// Total Enemies Kills
	m_totalKillsLabel = CreateEntity();
	m_totalKillsLabel->m_transform.SetPosition(XMFLOAT2(centerX, totalKillsY));
	m_totalKillsLabel->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	m_totalKillsLabel->AddComponent<ComponentText>()->SetFont("Pixel");
	m_totalKillsLabel->GetComponent<ComponentText>()->SetText(std::string("Total Enemies Kills : ") + std::to_string(m_stats->GetStats().GetTotalEnemiesKilled()));
}

void UIEndRun::Update(const GameTimer& gt)
{

}

void UIEndRun::Draw(const GameTimer& gt)
{

}

void UIEndRun::RefreshTexts() {
	if (!m_stats) {
		if (!AppClient::GetAppClient()) return;
		auto player = AppClient::GetAppClient()->GetLocalPlayer();
		if (!player) return;
		auto playerEntity = player->GetEntity();
		if (!playerEntity) return;
		m_stats = playerEntity->GetScript<ScriptStats>();
		if (!m_stats) return;
	}

	if (!m_bonusApplied && (m_runStats.totalXp != 0.f || m_runStats.totalEnemiesKilled != 0)) {
		m_stats->GetStats().ApplyEndRunBonus(m_runStats);
		m_bonusApplied = true;
	}

	auto& s = m_stats->GetStats();

	if (m_classLabel && m_classLabel->GetComponent<ComponentText>()) {
		m_classLabel->GetComponent<ComponentText>()->SetText(std::string("Class : ") + m_stats->GetClassTypeName());
	}
	if (m_difficultyLabel && m_difficultyLabel->GetComponent<ComponentText>()) {
		m_difficultyLabel->GetComponent<ComponentText>()->SetText(std::string("Difficulty : ") + std::to_string(m_difficulty));
	}
	if (m_totalTimeLabel && m_totalTimeLabel->GetComponent<ComponentText>()) {
		std::string timeStr = "";
		m_totalTimeLabel->GetComponent<ComponentText>()->SetText(std::string("Total Run Time : ") + timeStr);
	}
	if (m_totalXPLabel && m_totalXPLabel->GetComponent<ComponentText>()) {
		std::string runXp = std::to_string(std::lround(m_runStats.totalXp));
		std::string totalXp = std::to_string(std::lround(s.GetExperience()));
		m_totalXPLabel->GetComponent<ComponentText>()->SetText(std::string("Total XP Win : +") + runXp + " (Total: " + totalXp + ")");
	}
	if (m_totalKillsLabel && m_totalKillsLabel->GetComponent<ComponentText>()) {
		int totalKills = s.GetTotalEnemiesKilled();
		if (totalKills == 0 && m_runStats.totalEnemiesKilled != 0) {
			m_totalKillsLabel->GetComponent<ComponentText>()->SetText(std::string("Total Enemies Kills : ") + std::to_string(m_runStats.totalEnemiesKilled));
		}
		else {
			m_totalKillsLabel->GetComponent<ComponentText>()->SetText(std::string("Total Enemies Kills : ") + std::to_string(totalKills));
		}
	}
}

void UIEndRun::SetDifficultyIndicators(int difficulty)
{
	m_difficulty = difficulty;
}

void UIEndRun::CloseMenu()
{
	m_sm->SetSceneActive<UIEndRun>(false);

	bool anyUIOpen = m_sm->IsSceneActive<UIEndRun>();

	ShowMouseCursor(anyUIOpen);
	LockMouseCursor(!anyUIOpen);
}