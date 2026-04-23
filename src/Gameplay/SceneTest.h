#pragma once
#include "Engine/Scene.h"
#include "Render/Camera.h"

class Prefab;

class SceneTest : public Scene
{
    XMFLOAT2 mLastMousePos = { 0.f, 0.f };
	GameManager* gm = nullptr;
    EntityManager* em = nullptr;
	SceneManager* sm = nullptr;
	LightManager* lm = nullptr;

	Prefab* m_prefab;
	std::vector<Entity*> m_instance1;

	bool test = true;
    bool switchOrbit = true;

    void RandomTestEntity();

    //Player* m_player = nullptr;

public:
    SceneTest() = default;

    void ButtonMainMenu();
    virtual ~SceneTest();

    void Init() override;
    void Update(const GameTimer& gt) override;
    void Draw(const GameTimer& gt) override;
    std::string GetName() const override { return "MainMenu"; }

    //Entity* GetPlayer() const { return m_player->GetEntity(); }
};

class ScriptTest : public Script
{
 public:
    void Init() override;
    void Update(float dt) override;
    std::unique_ptr<Script> Clone() const override;
};

class ScriptAnimation : public Script
{
public:
    void Init() override;
    void Update(float dt) override;
    std::unique_ptr<Script> Clone() const override;
};