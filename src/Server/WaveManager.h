#pragma once
#include "Script.h"
#include <utility>

class WaveManagerScript: public Script
{
public:
    void Init() override;
    void Update(float dt) override;

    void SetMaxWaves(int value);
    void SetMaxEnemiesPerWave(int value);
    void SetSpawnZone(const std::pair<XMFLOAT3, XMFLOAT3>& zone);

    std::unique_ptr<Script> Clone() const override;

    int GetCurrentWave() const;

    bool IsWaveInProgress() const;
	void SetSceneToSpawn(NetMsg msg) { sceneToSpawn = msg; }

private:
    void SpawnWave();
    void SpawnOneEnemy();

    NetMsg sceneToSpawn = NetMsg::Biome1;

    XMFLOAT3 RandomSpawnAroundPlayer();
private:
    int m_currentWave = 0;
    int m_lastWaveEnemyCount = 0;

	int m_maxEnemies = INFINITE;
    int m_maxWaves = 0;

    float m_waveTimer = 0.f;
    float m_waveDuration = 50.f;

    std::vector<Entity*> m_aliveEnemies;

    SceneManager* m_sceneManager = nullptr;

    std::pair<XMFLOAT3, XMFLOAT3> m_spawnZone{ {0.f,0.f,0.f}, {0.f,0.f,0.f} };
    bool m_hasSpawnZone = false;

    bool m_notifiedRoomCleared = false;
};