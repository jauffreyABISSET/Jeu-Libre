#pragma once
#include "Engine/Scene.h"

class SceneSetting : public Scene
{
	Entity* m_chiken;
public:
	SceneSetting() = default;
	virtual ~SceneSetting() = default;
	void Init() override;
	void Update(const GameTimer& gt) override;
	void Draw(const GameTimer& gt) override;

	std::string GetName() const override { return "SceneSetting"; }
};

