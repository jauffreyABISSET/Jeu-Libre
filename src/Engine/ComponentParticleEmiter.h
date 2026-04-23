#pragma once
#include "Component.h"
#include "Render/Color.h"

class ComponentParticleEmiter : public Component
{
	ParticleManager* m_particleManager = nullptr;

	float m_emissionRate = 10.0f;
	float m_particleLifetime = 100.0f;
	float m_timeSinceLastEmission = 0.0f;
	float m_particleSize = 10.0;
	float m_particleSpeed = 1.f;
	float m_spreadAngle = 10.0f;

	XMFLOAT4 m_particleColor = Color::White;
	XMFLOAT3 m_emissionDirection{ 0.0f, 1.0f, 0.0f };
	// local offset (in entity local space) where particles spawn
	XMFLOAT3 m_emissionOffset{ 0.0f, 0.5f, 0.0f };

	// visibility multiplier in [0..1] applied to particle color & alpha
	float m_visibility = 1.0f;

public:
	ComponentParticleEmiter(Entity* e = nullptr);
	~ComponentParticleEmiter();

	void Init() override;
	void Update(float dt) override;
	void FixedUpdate(float dt) override;

	std::unique_ptr<Component> Clone() const override;
	ComponentType* GetTag() override;

	void Serialize(nlohmann::json& j) const override;
	void Deserialize(const nlohmann::json& j) override;

	void SetEmissionRate(float rate);
	void SetParticleLifetime(float lifetime);
	void SetParticleSize(float size);
	void SetParticleSpeed(float speed);
	void SetSpreadAngle(float angle);
	void SetParticleColor(const XMFLOAT4& color);
	void SetEmissionDirection(const XMFLOAT3& dir);

	void SetAllParameters(float emissionRate, float particleLifetime, float particleSize, float particleSpeed, float spreadAngle, const XMFLOAT4& particleColor, const XMFLOAT3& emissionDirection);

	void SetEmissionOffset(const XMFLOAT3& offset);
	XMFLOAT3 GetEmissionOffset() const;

	void SetVisibility(float v);
	float GetVisibility() const;

	float GetEmissionRate() const;
	float GetParticleSize() const;
};

