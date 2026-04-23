#pragma once
#include "Scene.h"

class SceneSetting : public Scene
{
public:
	SceneSetting();
	~SceneSetting() = default;

	void Init() override;
	void FollowCursor(Entity* e, float dt);
	void Update(const GameTimer& gt) override;
	void Draw(const GameTimer& gt) override;

	std::string GetName() const override { return "SceneSetting"; }
};

