#include "pch.h"
#include "ComponentMeshRenderer.h"


ComponentMeshRenderer::ComponentMeshRenderer(Entity* e) : Component(e)
{
    m_pGeo = nullptr;
    m_pMaterial = nullptr;
    m_pTexture = nullptr;
    m_textureName = nullptr;
}

ComponentMeshRenderer::~ComponentMeshRenderer()
{
    if (m_textureName) {
        delete m_textureName;
        m_textureName = nullptr;
    }
}

void ComponentMeshRenderer::Init()
{
    if (m_pMaterial && !m_pMaterial->IsInitialized())
    {
        m_pMaterial->Initialize();
    }

    if (m_textureName && !m_pTexture)
    {
        Texture* tex = Texture::GetTexture(*m_textureName);
        if (tex)
        {
            SetTexture(tex);
        }
        else
        {
            std::string msg = "ComponentMeshRenderer::Init - texture not registered yet: " + *m_textureName + "\n";
            OutputDebugStringA(msg.c_str());
        }
    }
}

void ComponentMeshRenderer::Update(float dt)
{

}

void ComponentMeshRenderer::SetGeometry(Geometry* geometry)
{
    if (geometry) {
        m_pGeo = geometry;
    }

    if (!m_pMaterial)
    {
        OutputDebugStringA("ComponentMeshRenderer::SetGeometry - creating default Material\n");
        SetMaterial(new Material());
    }
}

Geometry* ComponentMeshRenderer::GetGeometry() const
{
    return m_pGeo;
}

Material* ComponentMeshRenderer::GetMaterial()
{
    if (m_pMaterial == nullptr)
    {
        m_pMaterial = new Material();
        m_pMaterial->SetColor(Color::NormalizeColor(Color::White));
    }
    return m_pMaterial;
}

void ComponentMeshRenderer::SetMaterial(Material* mat)
{
    if (m_pMaterial && m_pMaterial != mat)
    {
        delete m_pMaterial;
    }
    m_pMaterial = mat;
}

void ComponentMeshRenderer::SetTexture(Texture* texture)
{
    if (texture)
        m_pTexture = texture;

    if (m_pMaterial && m_pTexture)
    {
        m_pMaterial->SetTexture(m_pTexture);
    }
}

void ComponentMeshRenderer::SetTexture(const std::string& textureName)
{
    if (m_textureName) {
        delete m_textureName;
        m_textureName = nullptr;
    }

    m_textureName = new std::string(textureName);

    m_pTexture = Texture::GetTexture(textureName);

    Material* mat = GetMaterial();

    if (m_pGeo->GetName() != "Custom" ){
        mat->SetColor(Color::White);
    }
    mat->SetTexture(textureName);
}

Texture* ComponentMeshRenderer::GetTexture() const
{
    return m_pTexture;
}

std::unique_ptr<Component> ComponentMeshRenderer::Clone() const
{
    return std::make_unique<ComponentMeshRenderer>(*this);
}

void ComponentMeshRenderer::Serialize(nlohmann::json& j) const
{
    j["type"] = "MeshRenderer";
    if (m_pGeo)
        j["geometry"] = m_pGeo->GetName();
    if (m_pMaterial)
        j["material"] = m_pMaterial->GetName();
    if (m_pTexture)
        j["texture"] = m_pTexture->GetName();
}

void ComponentMeshRenderer::Deserialize(const nlohmann::json& j)
{
    if (j.contains("geometry") && j["geometry"].is_string()) {
        std::string geoName = j["geometry"].get<std::string>();
        m_pGeo = GeometryFactory::GetGeometryByName(geoName);
    }
    if (j.contains("material") && j["material"].is_string()) {
        std::string matName = j["material"].get<std::string>();
        // Assuming you have a MaterialFactory to get materials by name
        // m_pMaterial = MaterialFactory::GetMaterialByName(matName);
    }
    if (j.contains("texture") && j["texture"].is_string()) {
        std::string texName = j["texture"].get<std::string>();
        m_pTexture = Texture::GetTexture(texName);
        if (m_textureName) 
        {
            delete m_textureName;
            m_textureName = nullptr; 
        }
        m_textureName = new std::string(texName);

        // If material exists, update it as well
        if (m_pMaterial && m_pTexture) {
            m_pMaterial->SetTexture(m_pTexture);
        }
    }
}

void ComponentMeshRenderer::SetOverrideColor(const XMFLOAT4& color)
{
    m_overrideColor = color;
    if (m_pMaterial)
        m_pMaterial->SetColor(color);
}

XMFLOAT4 ComponentMeshRenderer::GetOverrideColor() const
{
    return m_overrideColor;
}

ComponentType* ComponentMeshRenderer::GetTag()
{
    m_type = ComponentType::MeshRenderer;
    return &m_type;
}