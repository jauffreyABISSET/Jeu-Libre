#pragma once
#include "Component.h"

class ComponentRigidBody : public Component
{
private:
	float m_mass = 1.f;
	XMFLOAT3 m_velocity{ 0.f, 0.f, 0.f };
	bool m_isKinematic = false;
	bool m_grounded = false;

	float m_groundPos = 0.f;

public:	
	ComponentRigidBody(Entity* e);
	~ComponentRigidBody() override;

	void Init() override;
	void Update(float dt) override;
	void FixedUpdate(float dt) override;
	void UpdatePhysics(float dt);

	void SetMass(float mass) { m_mass = mass; }
	void SetVelocity(const XMFLOAT3& velocity) { m_velocity = velocity; }
	void AddForce(const XMFLOAT3& force);

	void SetKinematic(bool isKinematic) { m_isKinematic = isKinematic; }
	bool IsKinematic() const { return m_isKinematic; }
	
	XMFLOAT3 GetVelocity() const { return m_velocity; }

	void SetGrounded(bool g) { m_grounded = g; }
	bool IsGrounded() const { return m_grounded; }

	void SetGroundPos(float value);
	float GetGroundPos();

	std::unique_ptr<Component> Clone() const override;

	ComponentType* GetTag() override;
	void Serialize(nlohmann::json& j) const override;
	void Deserialize(const nlohmann::json& j) override;

	std::string GetName() const { return m_name; }
private:
	std::string m_name = "RigidBody";
};

