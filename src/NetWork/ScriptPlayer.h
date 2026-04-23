#pragma once
#include "Script.h"

class ScriptPlayerAttack : public Script
{
    SceneManager* m_pSceneManager = nullptr;
    Scene* m_pCurrentScene = nullptr;
public:
    ScriptPlayerAttack() = default;
    ~ScriptPlayerAttack() = default;

    void Init() override;

    void Update(float dt) override;

	std::unique_ptr<Script> Clone() const override;
};