#include "pch.h"
#include "ComponentText.h"
#include <cstdio>
#include <sstream>
#include <algorithm>
#include <optional>
#include <array>

ComponentText::ComponentText(Entity* e) : ComponentMeshRenderer(e)
{
}

ComponentText::~ComponentText()
{
}

void ComponentText::Init()
{
    Material* mat = GetMaterial();
    bool created = false;
    if (!mat)
    {
        mat = new Material();
        created = true;
    }

    if (mat)
    {
        mat->SetIsUI(true);
        mat->Initialize();
    }

    MaterialConstants constants = {};
    constants.color = { 1,1,1,1 };
    constants.roughness = 0;
    constants.metallic = 0;
    constants.isUI = 1.0f;

    mat->SetConstants(constants);
    if (created)
        SetMaterial(mat);

    if (m_pEntity)
    {
        XMFLOAT3 pos = m_pEntity->m_transform.GetLocalPosition();
        if (pos.z != 0.0f)
        {
            pos.z = 0.0f;
            m_pEntity->m_transform.SetPosition(pos);
            OutputDebugStringA("ComponentText::Init: forced Z=0 on text entity\n");
        }
    }
}

void ComponentText::Update(float dt)
{

}

std::unique_ptr<Component> ComponentText::Clone() const
{
    return std::make_unique<ComponentText>(*this);
}

ComponentType* ComponentText::GetTag()
{
    m_type = ComponentType::Text;
    return &m_type;
}

void ComponentText::SetFont(std::string fontName)
{
    std::string msg = "ComponentText::SetFont requested name='" + fontName + "'\n";
    OutputDebugStringA(msg.c_str());

    Font* font = FontManager::Get().GetFont(fontName);
    if (!font)
    {
        std::string err = "ComponentText::SetFont - FontManager returned NULL for '" + fontName + "'\n";
        OutputDebugStringA(err.c_str());
        return;
    }

    SetFont(font);
}

void ComponentText::SetFont(Font* font)
{
    m_font = font;
    if (!font) return;

    Texture* tex = font->GetTexture();
    if (tex)
    {
        SetTexture(tex);

        wchar_t buf[256];
        swprintf_s(buf, L"ComponentText::SetFont: assigned texture ptr=0x%p\n", (void*)tex);
        OutputDebugStringW(buf);
    }
    else
    {
        OutputDebugStringA("ComponentText::SetFont: font->GetTexture() returned NULL\n");
    }
}

void ComponentText::SetColor(XMFLOAT4 color)
{
    m_color = color;
}

// simple parser (already present) — kept here to be used by RebuildMesh
std::optional<std::array<int, 4>> ParseRGBASimple(const std::string& s)
{
    auto start = s.find("<RGBA>(");
    if (start == std::string::npos) return std::nullopt;
    start += strlen("<RGBA>(");
    auto end = s.find(')', start);
    if (end == std::string::npos) return std::nullopt;

    std::string inner = s.substr(start, end - start);
    std::replace(inner.begin(), inner.end(), ',', ' ');
    std::istringstream iss(inner);
    std::array<int, 4> out;
    for (int i = 0; i < 4; ++i) {
        if (!(iss >> out[i])) return std::nullopt;
    }
    return out;
}

void ComponentText::SetText(const std::string& text, XMFLOAT4 color)
{
    m_text = text;
    SetColor(color);
    RebuildMesh();
}

void ComponentText::RebuildMesh()
{
    if (!m_font) return;

    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;

    float cursorX = 0.f;
    float cursorY = 0.f;

    XMFLOAT4 baseColor = m_color;
    XMFLOAT4 currentColor = baseColor;

    size_t i = 0;
    const size_t len = m_text.size();

    while (i < len)
    {
        if (i + 7 <= len && m_text.compare(i, 7, "<RGBA>(") == 0)
        {
            std::string sub = m_text.substr(i);
            auto rgbaOpt = ParseRGBASimple(sub);
            if (rgbaOpt)
            {
                auto rgba = *rgbaOpt;
                currentColor.x = std::clamp(static_cast<float>(rgba[0]) / 255.0f, 0.0f, 1.0f);
                currentColor.y = std::clamp(static_cast<float>(rgba[1]) / 255.0f, 0.0f, 1.0f);
                currentColor.z = std::clamp(static_cast<float>(rgba[2]) / 255.0f, 0.0f, 1.0f);
                currentColor.w = std::clamp(static_cast<float>(rgba[3]) / 255.0f, 0.0f, 1.0f);

                size_t closePos = m_text.find(')', i);
                if (closePos == std::string::npos) break;
                i = closePos + 1;
                continue;
            }
            else
            {
                ++i;
                continue;
            }
        }

        if (i + 6 <= len && m_text.compare(i, 6, "<RGBA>") == 0)
        {
            currentColor = baseColor;
            i += 6;
            continue;
        }

        char c = m_text[i];

        if (c == '\n')
        {
            cursorY -= m_pEntity->m_transform.GetScale().x;
            cursorX = 0;
            ++i;
            continue;
        }

        const Glyph& g = m_font->GetGlyph(c);

        float w = m_pEntity->m_transform.GetScale().x;
        float h = m_pEntity->m_transform.GetScale().y;

        uint32_t startIdx = static_cast<uint32_t>(vertices.size());

        // top-left
        vertices.push_back({ {cursorX, cursorY, 0}, currentColor, {0,0,1}, {g.u0, g.v0} });
        // top-right
        vertices.push_back({ {cursorX + w, cursorY, 0}, currentColor, {0,0,1}, {g.u1, g.v0} });
        // bottom-left
        vertices.push_back({ {cursorX, cursorY + h, 0}, currentColor, {0,0,1}, {g.u0, g.v1} });
        // bottom-right
        vertices.push_back({ {cursorX + w, cursorY + h, 0}, currentColor, {0,0,1}, {g.u1, g.v1} });

        indices.insert(indices.end(),
            {
                startIdx, startIdx + 1, startIdx + 2,
                startIdx + 1, startIdx + 3, startIdx + 2
            });

        cursorX += w;
        ++i;
    }

    if (vertices.empty() || indices.empty())
    {
        SetGeometry(nullptr);
        return;
    }

    float minX = FLT_MAX, minY = FLT_MAX;
    float maxX = -FLT_MAX, maxY = -FLT_MAX;
    for (const auto& v : vertices)
    {
        minX = XMMin(minX, v.position.x);
        minY = XMMin(minY, v.position.y);
        maxX = XMMax(maxX, v.position.x);
        maxY = XMMax(maxY, v.position.y);
    }

    float centerX = 0.5f * (minX + maxX);
    float centerY = 0.5f * (minY + maxY);

    for (auto& v : vertices)
    {
        v.position.x -= centerX;
        v.position.y -= centerY;
    }

    Geometry* geo = GeometryFactory::CreateCustom(
        vertices.data(),
        vertices.size(),
        indices.data(),
        indices.size(),
        false
    );

    SetGeometry(geo);
}