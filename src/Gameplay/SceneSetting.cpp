#include "pch.h"
#include "SceneSetting.h"
#include "SceneTest.h"

void ReturnToMainMenu2()
{
	GameManager::GetInstance()->GetSceneManager().SwitchScene<SceneTest>();
}

void SceneSetting::Init()
{
	float centerX = GameManager::GetInstance()->GetWindow().GetClientWidth() / 2.f;
	float centerY = GameManager::GetInstance()->GetWindow().GetClientHeight() / 2.f;

	m_chiken = CreateEntity();
	m_chiken->AddComponent<ComponentSprite>()->SetSprite("Chicken");
	m_chiken->m_transform.SetPosition(XMFLOAT2(centerX, centerY));
	m_chiken->m_transform.SetScale(XMFLOAT2(5, 5));

	Entity* buttonBack = CreateEntity();
	buttonBack->m_transform.SetPosition(XMFLOAT2(centerX, centerY + 20.f));
	buttonBack->m_transform.SetScale(XMFLOAT2(4.f, 4.f));
	buttonBack->AddComponent<ComponentSprite>()->SetSprite("ButtonOff");
	buttonBack->AddComponent<ComponentButton>()->SetOnClick(ReturnToMainMenu2);

	Entity* label = CreateEntity();
	label->m_transform.SetPosition(XMFLOAT2(centerX, centerY - 50.f));
	label->m_transform.SetScale(XMFLOAT2(8.f, 6.f));
	label->AddComponent<ComponentText>()->SetFont("Pixel");
	label->GetComponent<ComponentText>()->SetText("Settings");

	Entity* label2 = CreateEntity();
	label2->m_transform.SetPosition(XMFLOAT2(centerX - 100.f, centerY - 50.f));
	label2->m_transform.SetScale(XMFLOAT2(4.f, 3.f));
	label2->AddComponent<ComponentText>()->SetFont("Pixel");
	label2->GetComponent<ComponentText>()->SetText("Inputs : \n - Speed Up : Z\n - Speed Down : S \n - Pause : P \n - Rotate Camera : Mouse \n - Switch Scene : CTRL \n - Exit : ESCAPE");
}

void SceneSetting::Update(const GameTimer& gt)
{
	m_chiken->GetComponent<ComponentSprite>()->PlayAnimation(0.1f);

}

void SceneSetting::Draw(const GameTimer& gt)
{

}
