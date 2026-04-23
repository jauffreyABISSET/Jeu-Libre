#include "pch.h"
#include "SceneCredits.h"
#include "SceneTest.h"
#include <ButtonManager.h>

void ReturnToMainMenu()
{
	GameManager::GetInstance()->GetSceneManager().SwitchScene<SceneTest>();
}

void HoverBackButton()
{
	Sprite* button = ButtonManager::Get().GetSprite("BackButton");
	if (button) {
		std::string name = button->GetTexture()->GetName();
		if (name == "ButtonOff")
			button->SetName("ButtonOn");
		else
			button->SetName("ButtonOff");
	}
}

SceneCredits::~SceneCredits()
{

}

void SceneCredits::Init()
{
	Entity* background = CreateEntity();
	background->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY()));
	background->m_transform.SetScale(XMFLOAT2(10, 20));
	background->AddComponent<ComponentSprite>()->SetSprite("BackGroundMainMenu");

	Entity* labelCredits = CreateEntity();
	labelCredits->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - 20.f));
	labelCredits->m_transform.SetScale(XMFLOAT2(4.f, 3.f));
	auto textComp = labelCredits->AddComponent<ComponentText>();

	textComp->SetFont("Pixel");
	textComp->SetText("Game developed by:\nJonathan Lefevre\nJauffrey Abisset\nEthan Faure");

	Entity* buttonBack = CreateEntity();
	buttonBack->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() + 20.f));
	buttonBack->m_transform.SetScale(XMFLOAT2(4.f, 4.f));
	buttonBack->AddComponent<ComponentSprite>()->SetSprite("ButtonOff");
	buttonBack->AddComponent<ComponentButton>()->SetOnClick(ReturnToMainMenu);
}

void SceneCredits::Update(const GameTimer& gt)
{
	if (GetKeyDown(Keyboard::ESCAPE))
		ReturnToMainMenu();
}

void SceneCredits::Draw(const GameTimer& gt)
{

}

