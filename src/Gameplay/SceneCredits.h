#pragma once
#include "Engine/Scene.h"

class SceneCredits : public Scene
{
public:

	SceneCredits() = default;
	~SceneCredits() override;
	void Init() override;
	void Update(const GameTimer& gt) override;
	void Draw(const GameTimer& gt) override;
	std::string GetName() const override { return "SceneCredits"; }
};

