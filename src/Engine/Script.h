#pragma once
#include "GameTimer.h"

class Script
{
protected:
	Entity* m_pEntity = nullptr;
	std::string m_name;

	std::unordered_map<std::string, Script*> m_scripts;

public :
	virtual ~Script() = default;
	virtual void Init() { void(); }
	virtual void Update(float dt) { void(); }
	virtual void FixedUpdate(float dt) { void(); }

	virtual void OnCollisionEnter(Entity* other) { void(); }
	virtual void OnCollisionExit(Entity* other) { void(); }

	virtual std::unique_ptr<Script> Clone() const { return std::make_unique<Script>(); }
	
	void RegisterScript(const std::string& name, Script* script);

	void SetEntity(Entity* e);
	void Serialize(nlohmann::json& j) const;
	void Deserialize(const nlohmann::json& j);

	std::string GetName() const { return m_name; }

	std::unordered_map<std::string, Script*> GetScripts() const;
};