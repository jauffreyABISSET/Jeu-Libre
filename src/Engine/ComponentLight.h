#pragma once
#include "pch.h"
#include "Component.h"

class ComponentLight : public Component
{
public:
    ComponentLight(Entity* e = nullptr);
    virtual ~ComponentLight();

    void Init() override;
    void Update(float dt) override;

    void UseEntityForward(bool value);
    void SetType(LightType type);
    void SetColor(XMFLOAT4 color);
    void SetColor(float r, float g, float b, float a);
    void SetDirection(float x, float y, float z);
    void SetIntensity(float i);
    void SetStrength(float strength);
    void SetRange(float range);
    void SetAngle(float angle);
    void SetPenumbra(float outer);
    void SetRimLightColor(float r, float g, float b, float a);
    void SetRimLightIntensity(float intensity);

    void SetAllParameters(LightType type
        , const XMFLOAT3& direction = { 0.f, 0.f, 0.f }
        , const XMFLOAT4& color = { 1.f, 1.f, 1.f, 1.f }
        , float radius = 1.f
        , float range = 10.f
        , float intensity = 1.f
        , float strength = 1.f
        , float penumbraAngle = 45.f
        , const XMFLOAT4& rimLightColor = { 1.f,1.f,1.f,1.f }
    , float rimLightIntensity = 0.f);
    XMFLOAT3 m_lightOffset{ 0.0f, 0.5f, 0.0f };

    void SetLightOffset(const XMFLOAT3& offset);
    void SetEntity(Entity* e);

    LightData& GetData();

    std::unique_ptr<Component> Clone() const override;
    ComponentType* GetTag() override;

    void Serialize(nlohmann::json& j) const override;
    void Deserialize(const nlohmann::json& j) override;

    std::string GetName() const { return m_name; }
private:
    std::string m_name = "LightComponent";
private:

    LightData mLight;
    bool m_useEntityForward = true;
    LightManager* lm = nullptr;
};