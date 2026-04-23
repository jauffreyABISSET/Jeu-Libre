#pragma once

class AppGamePlay : public AppManager
{
    SceneManager* m_sm;
    EntityManager* m_em;
    Camera* m_pCamera = nullptr;

	bool m_showCursor = false;
	bool m_cursorLocked = true;

public:
    AppGamePlay();

    void Init();
    void Update(const GameTimer& gt);

    void CreatePrefabs();
    void CreatePrefabPlayer();
    void CreatePrefabRails(MaterialConstants* material);
    void CreatePrefabWagon(MaterialConstants* material);
    void CreatePrefabStreetLamp(MaterialConstants* material);
    void CreatePrefabStreetLight(MaterialConstants* material);
    void CreatePrefabSpotLight(MaterialConstants* material);
    void CreatePrefabStaff(MaterialConstants* material);

    void CreatePrefabMageIgnis();
    void CreatePrefabMageLightning();
    void CreatePrefabMageHollowPurple();

    void TextureRegister();
    void FontRegister();
    void CreatePrefabBullet();
    void CreatePrefabEnemy();

    void CreatePrefabRoomTest();

    void SpriteRegister();
};