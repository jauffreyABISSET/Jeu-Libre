#pragma once

class Sprite;

class SpriteManager
{
public:
	static SpriteManager& Get();

	static void RegisterSprite(const std::string& name, std::string path, int totalPixelW = 32, int totalPixelH = 32, int rows = 1, int columns = 1, int spriteW = 32, int spriteH = 32);

	static Sprite* LoadSprite(const std::string& name, const std::wstring& path, int glyphW, int glyphH, int columns, int rows);

	Sprite* GetSprite(const std::string spriteName);

private:
	static std::unordered_map<std::string, std::unique_ptr<Sprite>> m_sprites;

};
