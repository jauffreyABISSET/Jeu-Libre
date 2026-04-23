#pragma once
#include "Component.h"
#include "Render/Material.h"
#include "Render/Geometry.h"
#include "Render/GeometryFactory.h"
#include "Render/Texture.h"
#include "Engine/JsonExporter.h"

class Entity;
class Geometry;
class GeometryFactory;
class Material;
class Texture;

class ComponentMeshRenderer : public Component
{
    Geometry* m_pGeo = nullptr;
    Material* m_pMaterial = nullptr;
    Texture* m_pTexture = nullptr;
    std::string* m_textureName = nullptr;
    bool m_visible = true;
    XMFLOAT4 m_overrideColor = { 1.f, 1.f, 1.f, 1.f };
public:
    ComponentMeshRenderer(Entity* e);
    ~ComponentMeshRenderer() override;

    void Init() override;
    void Update(float dt) override;

    void SetGeometry(Geometry* geometry = GeometryFactory::CreateCube());
    Geometry* GetGeometry() const;

    void SetMaterial(Material* mat = new Material());
    Material* GetMaterial();

    void SetTexture(Texture* tex);
    void SetTexture(const std::string& textureName);
    Texture* GetTexture() const;

    void SetOverrideColor(const XMFLOAT4& color);
    XMFLOAT4 GetOverrideColor() const;

    std::unique_ptr<Component> Clone() const override;
    void Serialize(nlohmann::json& j) const override;
    void Deserialize(const nlohmann::json& j) override;

    ComponentType* GetTag() override;
    std::string GetTypeName() const { return "MeshRenderer"; }

    void SetVisible(bool visible);
    bool IsVisible() const;
};