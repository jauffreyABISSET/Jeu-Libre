#pragma once
#include "Script.h"

class ScriptEventRooms : public Script
{
	int m_nbEventsMax = 3;
	std::vector<std::function<void()>> m_events;

	int m_idxEvent = 0;
public:
	ScriptEventRooms() = default;
	virtual ~ScriptEventRooms() = default;

	virtual void Init() override;
	virtual void Update(float dt) override;
	virtual void FixedUpdate(float dt) override;

	void GenerateEvents();
	void ActivateEvent();
	void SetSpecificIndex(int index);
	int GetIndexRoom() const { return m_idxEvent; }

	virtual std::unique_ptr<Script> Clone() const override { return std::make_unique<ScriptEventRooms>(); }

	void Event1(NetMsg msg);
	void Event2(NetMsg msg);
	void Event3(NetMsg msg);
	void Event4(NetMsg msg);
	void Event5(NetMsg msg);
	void Event6(NetMsg msg);
	void Event7(NetMsg msg);
	void Event8(NetMsg msg);

};

