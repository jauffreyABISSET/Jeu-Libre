#pragma once
#include "Component.h"

struct box {
	XMFLOAT3 center;
	XMFLOAT3 size;
};

class ComponentEvent : public Component
{
	private:
	float m_triggerEventRange = 5.0f;
	float m_distanceToTrigger = 0.f;

	std::vector<Entity*> m_triggerEntity = {};
	bool m_playerInside = false;

	std::function<void()> OnPlayerEnter;
	std::function<void()> OnPlayerStay;
	std::function<void()> OnPlayerExit;

	bool m_triggered = false;

	int m_enterTriggerCount = 0;
	int m_stayTriggerCount = 0;
	int m_exitTriggerCount = 0;

	int m_maxEnterTriggerCount = -1;
	int m_maxStayTriggerCount = -1;
	int m_maxExitTriggerCount = -1;

public:

	ComponentEvent(Entity* e = nullptr);
	virtual ~ComponentEvent();

	virtual void Init() override;
	virtual void Update(float dt) override;
	virtual void FixedUpdate(float dt) override;

	virtual std::unique_ptr<Component> Clone() const override;
	virtual ComponentType* GetTag() override;

	virtual void Serialize(nlohmann::json& j) const override;
	virtual void Deserialize(const nlohmann::json& j) override;

	void SetTrigger(Entity* triggerEntity);
	void SetTrigger(std::vector<Entity*> triggerEntity);
	void SetDistanceToTrigger(float range);

	void SetEventEnter(std::function<void()> event, int maxTrigger = -1);
	void SetEventStay(std::function<void()> event, int maxTrigger = -1);
	void SetEventExit(std::function<void()> event, int maxTrigger = -1);

};

