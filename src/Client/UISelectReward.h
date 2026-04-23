#pragma once
#include "Scene.h"
#include <ScriptStats.h>

class UISelectReward : public Scene
{
	ScriptStats* m_stats;
	std::unordered_map<Boost, std::string> m_descriptions;
	std::vector<std::pair<Entity*, int>> m_topButtons;
	std::vector<Boost> m_topBoosts;

public:
	UISelectReward() = default;
	~UISelectReward() override = default;

	void Init() override;
	void Update(const GameTimer& gt) override;
	void Draw(const GameTimer& gt) override;

	std::string GetName() const override { return "UISelectReward"; }

	void RefreshTexts();
	void ApplyStatsToPlayer(int idx, Entity* button);
};

