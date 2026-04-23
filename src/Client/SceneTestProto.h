#pragma once
#include "../Engine/AppManager.h"

class SceneTestProto : public Scene
{
private:

    XMFLOAT2 mLastMousePos = { 0.f, 0.f };

    GameManager* gm = nullptr;
    EntityManager* em = nullptr;
    SceneManager* sm = nullptr;
    LightManager* lm = nullptr;
    Camera* m_pCamera = nullptr;
    Entity* m_player = nullptr;

	std::vector<Entity*> m_Room1 = {};
	Entity* m_detroyableWall1 = nullptr;
	Entity* m_detroyableWall2 = nullptr;
	Entity* m_detroyableWall3 = nullptr;
    float m_cameraHeight = 2.0f;

    bool m_cameraLocked = false;

    float m_cameraHeightOffset = 2.0f;
    float m_cameraForwardOffset = 0.0f;
    float m_cameraSideOffset = 0.0f;
    Entity* m_cameraLightEntity = nullptr;

    std::string GetName() const override { return "SceneTestProto"; }

    Entity* m_weaponSocket = nullptr;
    Entity* m_weaponSocket2 = nullptr;
	std::vector<Entity*> m_staff = {};
    Entity* m_crystal = nullptr;
    Entity* m_beam = nullptr;
    Entity* m_staffMuzzle = nullptr;

    std::vector<Entity*> m_enemies;

    float m_staffRecoil = 0.f;

public:
    SceneTestProto() = default;
    virtual ~SceneTestProto();

    void Init() override;
    void Update(const GameTimer& gt) override;
    void Draw(const GameTimer& gt) override;
    void CreateEnemies();
    void CreateUI();

    Entity* GetPlayer();
};
