#include "pch.h"
#include "ComponentParticleEmiter.h"
#include "Render/ParticleManager.h"

ComponentParticleEmiter::ComponentParticleEmiter(Entity* e) : Component(e)
{

}

ComponentParticleEmiter::~ComponentParticleEmiter()
{

}

void ComponentParticleEmiter::Init()
{
    m_particleManager = ParticleManager::GetPM();
}

void ComponentParticleEmiter::Update(float dt)
{

}

void ComponentParticleEmiter::FixedUpdate(float dt)
{
    if (!m_particleManager || m_emissionRate <= 0.0f || !m_pEntity)
        return;

    m_timeSinceLastEmission += dt;
    const float interval = 1.0f / m_emissionRate;

    static thread_local std::mt19937 rng(static_cast<unsigned>(std::chrono::steady_clock::now().time_since_epoch().count()));
    std::uniform_real_distribution<float> uni01(0.0f, 1.0f);

    XMFLOAT3 dirF = m_emissionDirection;
    XMVECTOR axis = XMVector3Normalize(XMLoadFloat3(&dirF));
    float cosMin = cosf(XMConvertToRadians(m_spreadAngle * 0.5f));

    // Pr�-calcul : matrice monde de l'entit� pour transformer l'offset local en position monde
    XMMATRIX world = m_pEntity->m_transform.GetWorldMatrix();
    XMVECTOR offsetWorldV = XMVector3TransformCoord(XMLoadFloat3(&m_emissionOffset), world);

    while (m_timeSinceLastEmission >= interval)
    {
        // position de spawn = emission offset transform� par la matrice monde
        XMVECTOR posV = offsetWorldV;

        float u = uni01(rng);
        float v = uni01(rng);

        float cosTheta = cosMin + (1.0f - cosMin) * u;
        float sinTheta = sqrtf(max(0.0f, 1.0f - cosTheta * cosTheta));
        float phi = 2.0f * XM_PI * v;

        XMVECTOR w = axis;
        XMVECTOR up = (fabs(XMVectorGetX(w)) < 0.9f) ? XMVectorSet(1, 0, 0, 0) : XMVectorSet(0, 1, 0, 0);
        XMVECTOR uVec = XMVector3Normalize(XMVector3Cross(up, w));
        XMVECTOR vVec = XMVector3Cross(w, uVec);

        XMVECTOR dirSample =
            XMVectorScale(w, cosTheta) +
            XMVectorScale(uVec, sinTheta * cosf(phi)) +
            XMVectorScale(vVec, sinTheta * sinf(phi));

        dirSample = XMVector3Normalize(dirSample);

        XMVECTOR velV = XMVectorScale(dirSample, m_particleSpeed);

        ParticleManager::Particle p{};
        XMStoreFloat3(&p.pos, posV);
        p.pad0 = 0.0f;
        XMStoreFloat3(&p.vel, velV);
        p.pad1 = 0.0f;

        p.size = m_particleSize;
        p.lifetime = m_particleLifetime;
        p.pad2 = XMFLOAT2(0.0f, 0.0f);

        if (m_particleColor.w == Color::Random.w)
            p.color = Color::SetRandom();
        else
            p.color = Color::NormalizeColor(m_particleColor);

        // apply visibility multiplier (modulates rgb + alpha)
        //p.color.x = std::clamp(p.color.x * m_visibility, 0.0f, 1.0f);
        //p.color.y = std::clamp(p.color.y * m_visibility, 0.0f, 1.0f);
        //p.color.z = std::clamp(p.color.z * m_visibility, 0.0f, 1.0f);
        //p.color.w = std::clamp(p.color.w * m_visibility, 0.0f, 1.0f);

        m_particleManager->Spawn(p);
        m_timeSinceLastEmission -= interval;
    }
}

std::unique_ptr<Component> ComponentParticleEmiter::Clone() const
{
    return std::make_unique<ComponentParticleEmiter>(*this);
}

ComponentType* ComponentParticleEmiter::GetTag()
{
    return new ComponentType(ComponentType::ParticleEmiter);
}

void ComponentParticleEmiter::Serialize(nlohmann::json& j) const
{
    j["emissionRate"] = m_emissionRate;
    j["particleLifetime"] = m_particleLifetime;
    j["particleSize"] = m_particleSize;
    j["particleSpeed"] = m_particleSpeed;
    j["spreadAngle"] = m_spreadAngle;
    j["particleColor"] = { m_particleColor.x, m_particleColor.y, m_particleColor.z, m_particleColor.w };
    j["emissionDirection"] = { m_emissionDirection.x, m_emissionDirection.y, m_emissionDirection.z };
    j["emissionOffset"] = { m_emissionOffset.x, m_emissionOffset.y, m_emissionOffset.z };
    j["visibility"] = m_visibility;
}

void ComponentParticleEmiter::Deserialize(const nlohmann::json& j)
{
    if (j.contains("emissionRate")) m_emissionRate = j["emissionRate"].get<float>();
    if (j.contains("particleLifetime")) m_particleLifetime = j["particleLifetime"].get<float>();
    if (j.contains("particleSize")) m_particleSize = j["particleSize"].get<float>();
    if (j.contains("particleSpeed")) m_particleSpeed = j["particleSpeed"].get<float>();
    if (j.contains("spreadAngle")) m_spreadAngle = j["spreadAngle"].get<float>();
    if (j.contains("particleColor") && j["particleColor"].is_array() && j["particleColor"].size() >= 4)
    {
        auto arr = j["particleColor"];
        m_particleColor = XMFLOAT4(arr[0].get<float>(), arr[1].get<float>(), arr[2].get<float>(), arr[3].get<float>());
    }
    if (j.contains("emissionDirection") && j["emissionDirection"].is_array() && j["emissionDirection"].size() >= 3)
    {
        auto arr = j["emissionDirection"];
        m_emissionDirection = XMFLOAT3(arr[0].get<float>(), arr[1].get<float>(), arr[2].get<float>());
    }
    if (j.contains("emissionOffset") && j["emissionOffset"].is_array() && j["emissionOffset"].size() >= 3)
    {
        auto arr = j["emissionOffset"];
        m_emissionOffset = XMFLOAT3(arr[0].get<float>(), arr[1].get<float>(), arr[2].get<float>());
    }
    if (j.contains("visibility")) m_visibility = j["visibility"].get<float>();
}

void ComponentParticleEmiter::SetEmissionRate(float rate)
{
    m_emissionRate = rate;
}

void ComponentParticleEmiter::SetParticleLifetime(float lifetime)
{
    m_particleLifetime = lifetime;
}

void ComponentParticleEmiter::SetParticleSize(float size)
{
    m_particleSize = size;
}

void ComponentParticleEmiter::SetParticleSpeed(float speed)
{
    m_particleSpeed = speed;
}

void ComponentParticleEmiter::SetSpreadAngle(float angle)
{
    m_spreadAngle = angle;
}

void ComponentParticleEmiter::SetParticleColor(const XMFLOAT4& color)
{
    m_particleColor = color;
}

void ComponentParticleEmiter::SetEmissionDirection(const XMFLOAT3& dir)
{
    m_emissionDirection = dir;
}

void ComponentParticleEmiter::SetAllParameters(float emissionRate, float particleLifetime, float particleSize, float particleSpeed, float spreadAngle, const XMFLOAT4& particleColor, const XMFLOAT3& emissionDirection)
{
    m_emissionRate = emissionRate;
    m_particleLifetime = particleLifetime;
    m_particleSize = particleSize;
    m_particleSpeed = particleSpeed;
    m_spreadAngle = spreadAngle;
    m_particleColor = particleColor;
    m_emissionDirection = emissionDirection;
}

void ComponentParticleEmiter::SetEmissionOffset(const XMFLOAT3& offset)
{
    m_emissionOffset = offset;
}

XMFLOAT3 ComponentParticleEmiter::GetEmissionOffset() const
{
    return m_emissionOffset;
}

void ComponentParticleEmiter::SetVisibility(float v)
{
    m_visibility = std::clamp(v, 0.0f, 1.0f);
}

float ComponentParticleEmiter::GetVisibility() const
{
    return m_visibility;
}

float ComponentParticleEmiter::GetEmissionRate() const
{
    return m_emissionRate;
}

float ComponentParticleEmiter::GetParticleSize() const
{
    return m_particleSize;
}

