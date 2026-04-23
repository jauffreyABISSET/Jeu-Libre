#include "pch.h"
#include "Sprite.h"
#include "Texture.h" // adapter si nécessaire

bool Sprite::Load(const std::wstring& texturePath,
    int glyphWidth,
    int glyphHeight,
    int columns,
    int rows)
{
    m_texture = new Texture(texturePath);
    if (!m_texture)
    {
        OutputDebugStringA("Sprite::Load: failed to load texture\n");
        return false;
    }

    m_glyphWidth = glyphWidth;
    m_glyphHeight = glyphHeight;
    m_columns = columns;
    m_rows = rows;

    m_texWidth = static_cast<int>(m_texture->GetWidth());
    m_texHeight = static_cast<int>(m_texture->GetHeight());

    return true;
}

Texture* Sprite::GetTexture() const
{
    return m_texture;
}

UVRect Sprite::GetCellUV(int col, int row) const
{
    UVRect r{0,0,1,1};
    if (m_texWidth <= 0 || m_texHeight <= 0) return r;

    float u0 = (col * m_glyphWidth) / static_cast<float>(m_texWidth);
    float v0 = (row * m_glyphHeight) / static_cast<float>(m_texHeight);
    float u1 = ((col + 1) * m_glyphWidth) / static_cast<float>(m_texWidth);
    float v1 = ((row + 1) * m_glyphHeight) / static_cast<float>(m_texHeight);

    r.u0 = u0; r.v0 = v0; r.u1 = u1; r.v1 = v1;
    return r;
}

UVRect Sprite::GetFrameUV(int frameIndex) const
{
    UVRect r{ 0,0,1,1 };

    if (m_columns <= 0 || m_rows <= 0 || m_texWidth <= 0 || m_texHeight <= 0)
        return r;

    int total = m_columns * m_rows;
    if (total <= 0)
        return r;

    int idx = frameIndex % total;
    if (idx < 0) idx += total;

    int col = idx % m_columns;
    int row = idx / m_columns;
    if (col < 0) col = 0;
    if (row < 0) row = 0;
    if (col >= m_columns) col = m_columns - 1;
    if (row >= m_rows) row = m_rows - 1;

    float u0 = (col * m_glyphWidth) / static_cast<float>(m_texWidth);
    float v0 = (row * m_glyphHeight) / static_cast<float>(m_texHeight);
    float u1 = ((col + 1) * m_glyphWidth) / static_cast<float>(m_texWidth);
    float v1 = ((row + 1) * m_glyphHeight) / static_cast<float>(m_texHeight);

    r.u0 = u0; r.v0 = v0; r.u1 = u1; r.v1 = v1;
    return r;
}

void Sprite::SetName(const std::string& name)
{
    m_currentSpriteName = name;
}

std::string Sprite::GetCurrentSpriteName() const
{
    return m_currentSpriteName;
}
