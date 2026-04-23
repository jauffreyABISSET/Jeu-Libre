#pragma once
#include "Component.h"

class ComponentCollider : public Component
{
	Entity* m_otherEntity = nullptr;
public:
	ComponentCollider(Entity* e);
	~ComponentCollider() override;

	void Init() override;
	void Update(float dt) override;
	void FixedUpdate(float dt) override;

	void OnCollision(Entity* other, float dt);

	bool Intersects(const Entity* other) const;

	std::unique_ptr<Component> Clone() const override;

	void Serialize(nlohmann::json& j) const override;
	void Deserialize(const nlohmann::json& j) override;

	ComponentType* GetTag() override;
	Entity* GetOtherEntity() const;
public :
	bool ignoreFirstFrame = true;
	bool m_isColliding = false;

	bool WasColliding() const { return m_wasColliding; }
	bool IsColliding() const { return m_isColliding; }

	void SetSlideFriction(float f) { m_slideFriction = f; }
	float GetSlideFriction() const { return m_slideFriction; }

	void SetSlideStopThreshold(float t) { m_slideStopThreshold = t; }
	float GetSlideStopThreshold() const { return m_slideStopThreshold; }

	std::function<void(Entity* other, float dt)> OnCollisionEnter;
	std::function<void(Entity* other, float dt)> OnCollisionExit;
private:
	bool m_wasColliding = false;

	Entity* m_prevOther = nullptr;

	float m_slideFriction = 8.0f;
	float m_slideStopThreshold = 0.1f;
};
