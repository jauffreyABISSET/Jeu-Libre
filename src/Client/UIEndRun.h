#pragma once
#include "Scene.h"

class UIEndRun : public Scene
{
	GameManager* m_gm = nullptr;
	EntityManager* m_em = nullptr;
	SceneManager* m_sm = nullptr;
	LightManager* m_lm = nullptr;

	Entity* m_infoText = nullptr;
	Entity* m_errorMessage = nullptr;
	Entity* m_classLabel = nullptr;
	Entity* m_difficultyLabel = nullptr;
	Entity* m_totalTimeLabel = nullptr;
	Entity* m_totalXPLabel = nullptr;
	Entity* m_totalKillsLabel = nullptr;

	CurrentRunStats m_runStats;
	bool m_bonusApplied = false;

	ScriptStats* m_stats = nullptr;

	int m_difficulty = 0;

public:
	UIEndRun() = default;
	~UIEndRun() override = default;

	void Init() override;
	void Update(const GameTimer& gt) override;
	void Draw(const GameTimer& gt) override;

	void RefreshTexts();
	void SetDifficultyIndicators(int difficulty);

	// Fournir les stats de la run (appelé depuis la logique de fin de run)
	void SetRunStats(const CurrentRunStats& runStats);

	void CloseMenu();

	std::string GetName() const override { return "UIEndRun"; }
};

