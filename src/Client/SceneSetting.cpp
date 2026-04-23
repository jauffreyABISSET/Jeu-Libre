#include "pch.h"
#include "SceneSetting.h"

SceneSetting::SceneSetting()
{
}

void SceneSetting::Init()
{
	GameManager* gm = GameManager::GetInstance();
	SceneManager* sm = &gm->GetSceneManager();


	//Background
	Entity* background = CreateEntity();
	background->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY()));
	background->m_transform.SetScale(XMFLOAT2(5, 8));

	//Scroll Bar
	Entity* scrollBar = CreateEntity();
	scrollBar->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - GetCenterWindowY() * 0.5));
	scrollBar->m_transform.SetScale(XMFLOAT2(1.f, 1.f));
	scrollBar->AddComponent<ComponentSprite>()->SetSprite("ScrollBar");

	//Cursor Scroll bar
	Entity* cursorScrollBar = CreateEntity();
	cursorScrollBar->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - GetCenterWindowY() * 0.5));
	cursorScrollBar->m_transform.SetScale(XMFLOAT2(1.f, 1.f));

	//scrollBar->AddComponent<ComponentButton>()->SetOnClick([this, cursorScrollBar]() { FollowCursor(cursorScrollBar); });

	//Cursor Scroll Label
	Entity* labelScrollBar = CreateEntity();
	labelScrollBar->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX(), GetCenterWindowY() - GetCenterWindowY() * 0.6));
	labelScrollBar->m_transform.SetScale(XMFLOAT2(3.f, 2.f));
	labelScrollBar->AddComponent<ComponentText>()->SetFont("Pixel");
	labelScrollBar->GetComponent<ComponentText>()->SetText("Sensitivity : ");
}

void SceneSetting::FollowCursor(Entity* e, float dt) {
	e->m_transform.Translate(XMFLOAT2(GetMousePosition().x - e->m_transform.GetLastWorldPosition().x, 0.f), dt);

	if (e->m_transform.GetLastWorldPosition().x < GetCenterWindowX() - 200)
		e->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() - 200, e->m_transform.GetLastWorldPosition().y));
	else if (e->m_transform.GetLastWorldPosition().x > GetCenterWindowX() + 200)
		e->m_transform.SetPosition(XMFLOAT2(GetCenterWindowX() + 200, e->m_transform.GetLastWorldPosition().y));
}

void SceneSetting::Update(const GameTimer& gt)
{
	FollowCursor(GetEntitiesOfThisScene()[2], gt.DeltaTime());
}

void SceneSetting::Draw(const GameTimer& gt)
{
}

