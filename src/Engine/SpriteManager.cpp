#include "pch.h"
#include "SpriteManager.h"

std::unordered_map<std::string, std::unique_ptr<Sprite>> SpriteManager::m_sprites;

SpriteManager& SpriteManager::Get()
{
	static SpriteManager instance;
	return instance;
}


void SpriteManager::RegisterSprite(const std::string& name, std::string path,
	int totalPixelW, int totalPixelH,
	int rows, int columns,
	int spriteW, int spriteH)
{
	if (m_sprites.find(name) != m_sprites.end()) {
		OutputDebugStringA(("SpriteManager::RegisterSprite - Sprite with name '" + name + "' already exists. Overwriting.\n").c_str());
		return;
	}

	auto sprite = std::make_unique<Sprite>();
	sprite->SetName(name);
	std::wstring wpath(path.begin(), path.end());

	if (spriteW == 32 && totalPixelW != 512)
		spriteW = totalPixelW / columns;

	if (spriteH == 32 && totalPixelH != 512)
		spriteH = totalPixelH / rows;

	sprite->Load(wpath, spriteW, spriteH, columns, rows);

	m_sprites[name] = std::move(sprite);
}

Sprite* SpriteManager::LoadSprite(const std::string& name, const std::wstring& path,
	int glyphW, int glyphH, int columns, int rows)
{
	auto sprite = std::make_unique<Sprite>();
	sprite->Load(path, glyphW, glyphH, columns, rows);

	Sprite* spritePtr = sprite.get();
	m_sprites[name] = std::move(sprite);
	return spritePtr;
}

Sprite* SpriteManager::GetSprite(const std::string spriteName)
{
	auto it = m_sprites.find(spriteName);

	if (it != m_sprites.end())
		return it->second.get();
	return nullptr;

}