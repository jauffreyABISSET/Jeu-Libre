#pragma once
#include <unordered_map>
#include <string>

class Texture;

struct UVRect
{
    float u0, v0, u1, v1;
};

class Sprite
{
public:
    Sprite() = default;
    ~Sprite() = default;

    bool Load(const std::wstring& texturePath,
        int glyphWidth = 32,
        int glyphHeight = 32,
        int columns = 1,
        int rows = 1);

    Texture* GetTexture() const;

    // Retourne les UVs (u0,v0,u1,v1) pour la cellule (col,row) — 0-based.
    UVRect GetCellUV(int col, int row) const;

    // Retourne les UVs pour une frame indexée en ligne-major (frame = row*columns + col)
    UVRect GetFrameUV(int frameIndex) const;

    int GetColumns() const { return m_columns; }
    int GetRows() const { return m_rows; }
    int GetGlyphWidth() const { return m_glyphWidth; }
    int GetGlyphHeight() const { return m_glyphHeight; }

    void SetName(const std::string& name);
    std::string GetCurrentSpriteName() const;

private:
    std::string m_currentSpriteName;


    Texture* m_texture = nullptr;
    int m_glyphWidth = 32;
    int m_glyphHeight = 32;
    int m_columns = 1;
    int m_rows = 1;
    int m_texWidth = 0;
    int m_texHeight = 0;
};