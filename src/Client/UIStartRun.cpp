#include "pch.h"
#include "UIStartRun.h"

void UIStartRun::Init()
{
	m_gm = GameManager::GetInstance();
	m_em = &m_gm->GetEntityManager();
	m_sm = &m_gm->GetSceneManager();
	m_em = &m_gm->GetEntityManager();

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

	//StartRun
	Entity* StartRunBackground = CreateEntity();
	StartRunBackground->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing * 1.7));
	StartRunBackground->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	StartRunBackground->AddComponent<ComponentSprite>()->SetSprite("MainMenuButton");

	Entity* labelStartRun = CreateEntity();
	labelStartRun->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing * 1.7));
	labelStartRun->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelStartRun->AddComponent<ComponentText>()->SetFont("Pixel");
	labelStartRun->GetComponent<ComponentText>()->SetText("Start Run");

	StartRunBackground->AddComponent<ComponentButton>()->SetOnClickUp([this, labelStartRun]() { StartRun(); });

	m_infoText = CreateEntity();
	m_infoText->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - buttonHeight - buttonSpacing * 1.2));
	m_infoText->m_transform.SetScale(XMFLOAT2(texteWidth * 0.8, texteHeight * 0.8));
	m_infoText->AddComponent<ComponentText>()->SetFont("Pixel");

	//Skill Tree
	Entity* SkillTreeBackground = CreateEntity();
	SkillTreeBackground->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() + GetCenterWindowX() * 0.3, GetCenterWindowY() - buttonHeight - buttonSpacing * 0.3));
	SkillTreeBackground->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	SkillTreeBackground->AddComponent<ComponentSprite>()->SetSprite("MainMenuButton");

	Entity* labelSkillTree = CreateEntity();
	labelSkillTree->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() + GetCenterWindowX() * 0.3, GetCenterWindowY() - buttonHeight - buttonSpacing * 0.3));
	labelSkillTree->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelSkillTree->AddComponent<ComponentText>()->SetFont("Pixel");
	labelSkillTree->GetComponent<ComponentText>()->SetText("SkillTree");

	SkillTreeBackground->AddComponent<ComponentButton>()->SetOnClickUp([this, labelSkillTree]() { SkillTree(); });

	//Player Infos
	Entity* buttonPlayerInfos = CreateEntity();
	buttonPlayerInfos->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() - GetCenterWindowX() * 0.3, GetCenterWindowY() + buttonHeight - buttonSpacing * 0.3));
	buttonPlayerInfos->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	buttonPlayerInfos->AddComponent<ComponentSprite>()->SetSprite("MainMenuButton");

	Entity* labelPlayerInfos = CreateEntity();
	labelPlayerInfos->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() - GetCenterWindowX() * 0.3, GetCenterWindowY() + buttonHeight - buttonSpacing * 0.3));
	labelPlayerInfos->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelPlayerInfos->AddComponent<ComponentText>()->SetFont("Pixel");
	labelPlayerInfos->GetComponent<ComponentText>()->SetText("Player Infos");

	buttonPlayerInfos->AddComponent<ComponentButton>()->SetOnClickUp([this]() { PrintPlayerInfo(); });

	//Select Difficulty
	Entity* labelSelectDifficulty = CreateEntity();
	labelSelectDifficulty->m_transform.SetPosition(DirectX::XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + buttonHeight + buttonSpacing));
	labelSelectDifficulty->m_transform.SetScale(XMFLOAT2(texteWidth, texteHeight));
	labelSelectDifficulty->AddComponent<ComponentText>()->SetFont("Pixel");
	labelSelectDifficulty->GetComponent<ComponentText>()->SetText("Select Difficulty");

	Entity* arrowDecreaseDiffuculty = CreateEntity();
	arrowDecreaseDiffuculty->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() - GetCenterWindowX() * 0.45, GetCenterWindowY() + buttonHeight + buttonSpacing * 1.4));
	arrowDecreaseDiffuculty->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	arrowDecreaseDiffuculty->AddComponent<ComponentSprite>()->SetSprite("ArrowLeft");

	arrowDecreaseDiffuculty->AddComponent<ComponentButton>()->SetOnClickUp([this]() { DecreaseDifficulty(); });

	Entity* arrowIncreaseDiffuculty = CreateEntity();
	arrowIncreaseDiffuculty->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() + GetCenterWindowX() * 0.45, GetCenterWindowY() + buttonHeight + buttonSpacing * 1.4));
	arrowIncreaseDiffuculty->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	arrowIncreaseDiffuculty->AddComponent<ComponentSprite>()->SetSprite("ArrowRight");

	arrowIncreaseDiffuculty->AddComponent<ComponentButton>()->SetOnClickUp([this]() { IncreaseDifficulty(); });

	//Difficulty Rank
	Entity* Rank1 = CreateEntity();
	Rank1->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() - GetCenterWindowX() * 0.35, GetCenterWindowY() + buttonHeight + buttonSpacing * 1.4));
	Rank1->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	Rank1->AddComponent<ComponentSprite>()->SetSprite("IndicatorEmpty");

	Rank1->AddComponent<ComponentButton>()->SetOnClickUp([this]() { SetDifficulty(1); });

	Entity* Rank2 = CreateEntity();
	Rank2->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() - GetCenterWindowX() * 0.25, GetCenterWindowY() + buttonHeight + buttonSpacing * 1.4));
	Rank2->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	Rank2->AddComponent<ComponentSprite>()->SetSprite("IndicatorEmpty");

	Rank2->AddComponent<ComponentButton>()->SetOnClickUp([this]() { SetDifficulty(2); });

	Entity* Rank3 = CreateEntity();
	Rank3->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() - GetCenterWindowX() * 0.15, GetCenterWindowY() + buttonHeight + buttonSpacing * 1.4));
	Rank3->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	Rank3->AddComponent<ComponentSprite>()->SetSprite("IndicatorEmpty");

	Rank3->AddComponent<ComponentButton>()->SetOnClickUp([this]() { SetDifficulty(3); });

	Entity* Rank4 = CreateEntity();
	Rank4->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() - GetCenterWindowX() * 0.05, GetCenterWindowY() + buttonHeight + buttonSpacing * 1.4));
	Rank4->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	Rank4->AddComponent<ComponentSprite>()->SetSprite("IndicatorEmpty");

	Rank4->AddComponent<ComponentButton>()->SetOnClickUp([this]() { SetDifficulty(4); });

	Entity* Rank5 = CreateEntity();
	Rank5->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() + GetCenterWindowX() * 0.05, GetCenterWindowY() + buttonHeight + buttonSpacing * 1.4));
	Rank5->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	Rank5->AddComponent<ComponentSprite>()->SetSprite("IndicatorEmpty");

	Rank5->AddComponent<ComponentButton>()->SetOnClickUp([this]() { SetDifficulty(5); });

	Entity* Rank6 = CreateEntity();
	Rank6->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() + GetCenterWindowX() * 0.15, GetCenterWindowY() + buttonHeight + buttonSpacing * 1.4));
	Rank6->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	Rank6->AddComponent<ComponentSprite>()->SetSprite("IndicatorEmpty");

	Rank6->AddComponent<ComponentButton>()->SetOnClickUp([this]() { SetDifficulty(6); });

	Entity* Rank7 = CreateEntity();
	Rank7->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() + GetCenterWindowX() * 0.25, GetCenterWindowY() + buttonHeight + buttonSpacing * 1.4));
	Rank7->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	Rank7->AddComponent<ComponentSprite>()->SetSprite("IndicatorEmpty");

	Rank7->AddComponent<ComponentButton>()->SetOnClickUp([this]() { SetDifficulty(7); });

	Entity* Rank8 = CreateEntity();
	Rank8->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() + GetCenterWindowX() * 0.35, GetCenterWindowY() + buttonHeight + buttonSpacing * 1.4));
	Rank8->m_transform.SetScale(XMFLOAT2(buttonWidth, buttonHeight));
	Rank8->AddComponent<ComponentSprite>()->SetSprite("IndicatorEmpty");

	Rank8->AddComponent<ComponentButton>()->SetOnClickUp([this]() { SetDifficulty(8); });

	m_dificultyIndicators.push_back(Rank1);
	m_dificultyIndicators.push_back(Rank2);
	m_dificultyIndicators.push_back(Rank3);
	m_dificultyIndicators.push_back(Rank4);
	m_dificultyIndicators.push_back(Rank5);
	m_dificultyIndicators.push_back(Rank6);
	m_dificultyIndicators.push_back(Rank7);
	m_dificultyIndicators.push_back(Rank8);
}

void UIStartRun::Update(const GameTimer& gt)
{
	int diff = m_difficulty.load();

	for (size_t i = 0; i < m_dificultyIndicators.size(); ++i)
	{
		bool filled = (diff >= static_cast<int>(i) + 1);
		m_dificultyIndicators[i]->GetComponent<ComponentSprite>()->SetSprite(filled ? "IndicatorEmpty" : "IndicatorFull");
	}
}

void UIStartRun::Draw(const GameTimer& gt)
{

	switch (m_difficulty.load())
	{
	case 0:
		m_infoText->GetComponent<ComponentText>()->SetText(
			std::string("Dificulty : <RGBA>(0,255,0,255)") +
			std::to_string(m_difficulty.load()) +
			" <RGBA>Reward Multiplicator : <RGBA>(0,255,0,255)+" +
			std::to_string(m_difficulty.load() * 50) +
			" %<RGBA>");
		break;
	case 1:
		m_infoText->GetComponent<ComponentText>()->SetText(
			std::string("Dificulty : <RGBA>(32,223,0,255)") +
			std::to_string(m_difficulty.load()) +
			" <RGBA>Reward Multiplicator : <RGBA>(32,223,0,255)+" +
			std::to_string(m_difficulty.load() * 50) +
			" %<RGBA>");
		break;
	case 2:
		m_infoText->GetComponent<ComponentText>()->SetText(
			std::string("Dificulty : <RGBA>(64,191,0,255)") +
			std::to_string(m_difficulty.load()) +
			" <RGBA>Reward Multiplicator : <RGBA>(64,191,0,255)+" +
			std::to_string(m_difficulty.load() * 50) +
			" %<RGBA>");
		break;
	case 3:
		m_infoText->GetComponent<ComponentText>()->SetText(
			std::string("Dificulty : <RGBA>(96,159,0,255)") +
			std::to_string(m_difficulty.load()) +
			" <RGBA>Reward Multiplicator : <RGBA>(96,159,0,255)+" +
			std::to_string(m_difficulty.load() * 50) +
			" %<RGBA>");
		break;
	case 4:
		m_infoText->GetComponent<ComponentText>()->SetText(
			std::string("Dificulty : <RGBA>(128,127,0,255)") +
			std::to_string(m_difficulty.load()) +
			" <RGBA>Reward Multiplicator : <RGBA>(128,127,0,255)+" +
			std::to_string(m_difficulty.load() * 50) +
			" %<RGBA>");
		break;
	case 5:
		m_infoText->GetComponent<ComponentText>()->SetText(
			std::string("Dificulty : <RGBA>(159,96,0,255)") +
			std::to_string(m_difficulty.load()) +
			" <RGBA>Reward Multiplicator : <RGBA>(159,96,0,255)+" +
			std::to_string(m_difficulty.load() * 50) +
			" %<RGBA>");
		break;
	case 6:
		m_infoText->GetComponent<ComponentText>()->SetText(
			std::string("Dificulty : <RGBA>(191,64,0,255)") +
			std::to_string(m_difficulty.load()) +
			" <RGBA>Reward Multiplicator : <RGBA>(191,64,0,255)+" +
			std::to_string(m_difficulty.load() * 50) +
			" %<RGBA>");
		break;
	case 7:
		m_infoText->GetComponent<ComponentText>()->SetText(
			std::string("Dificulty : <RGBA>(223,32,0,255)") +
			std::to_string(m_difficulty.load()) +
			" <RGBA>Reward Multiplicator : <RGBA>(223,32,0,255)+" +
			std::to_string(m_difficulty.load() * 50) +
			" %<RGBA>");
		break;
	case 8:
		m_infoText->GetComponent<ComponentText>()->SetText(
			std::string("Dificulty : <RGBA>(255,0,0,255)") +
			std::to_string(m_difficulty.load()) +
			" <RGBA>Reward Multiplicator :<RGBA>(255,0,0,255)+" +
			std::to_string(m_difficulty.load() * 50) +
			" %<RGBA>");
		break;
	default:
		m_infoText->GetComponent<ComponentText>()->SetText(
			std::string("Dificulty : <RGBA>(255,0,0,255)") +
			std::to_string(m_difficulty.load()) +
			" <RGBA>Reward Multiplicator : <RGBA>(255,0,0,255)+" +
			std::to_string(m_difficulty.load() * 50) +
			" %<RGBA>");
		break;
	}
}

void UIStartRun::StartRun()
{

    GameManager* gm = GameManager::GetInstance();
    SceneManager& sm = gm->GetSceneManager();

    if (AppClient::GetAppClient()) {
        AppClient::GetAppClient()->SendNetMsg(NetMsg::SwitchScene, NetMsg::Biome1, std::string(), static_cast<uint32_t>(AppClient::GetAppClient()->GetID()));
    }
	UIEndRun* endRunScene = sm.GetScene<UIEndRun>();
	endRunScene->SetDifficultyIndicators(m_difficulty.load());

    sm.SetSceneActive<UIStartRun>(false);
}

void UIStartRun::PrintPlayerInfo()
{
	m_sm->SetSceneActive<UIPlayerInfo>(true);
}

void UIStartRun::SkillTree()
{
	m_sm->SetSceneActive<UISkillTree>(true);
}

void UIStartRun::CloseMenu()
{
	m_sm->SetSceneActive<UIStartRun>(false);

	bool anyUIOpen = m_sm->IsSceneActive<UISelectClass>() ||
		m_sm->IsSceneActive<UIPlayerInfo>() ||
		m_sm->IsSceneActive<UISkillTree>() ||
		m_sm->IsSceneActive<UIStartRun>();

	ShowMouseCursor(anyUIOpen);
	LockMouseCursor(!anyUIOpen);
}

void UIStartRun::IncreaseDifficulty()
{
	if (m_difficulty.load() >= m_dificultyIndicators.size())
		m_difficulty.store(static_cast<int>(m_dificultyIndicators.size()));
	else
		m_difficulty.store(m_difficulty.load() + 1);
}

void UIStartRun::DecreaseDifficulty()
{
	if (m_difficulty.load() <= 0)
		m_difficulty.store(0);
	else
		m_difficulty.store(m_difficulty.load() - 1);
}

void UIStartRun::SetDifficulty(int difficulty)
{
	m_difficulty.store(difficulty);
}

void UIStartRun::NetworkReceivePacket(const Bousk::uint8* data, size_t size, int senderId, int senderPort)
{

}

void UIStartRun::NetworkSendPacket(UDPSocket* socket)
{

}
