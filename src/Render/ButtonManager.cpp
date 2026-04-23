#include "pch.h"
#include "ButtonManager.h"

std::unordered_map<std::string, std::unique_ptr<ComponentButton*>> ButtonManager::m_buttons;

ButtonManager& ButtonManager::Get()
{
	static ButtonManager instance;
	return instance;
}

void ButtonManager::RegisterButton(const std::string& name, ComponentButton* button)
{
	if (m_buttons.find(name) != m_buttons.end())
	{
		std::string msg = "ButtonManager::RegisterButton - button with name '" + name + "' already registered, skipping\n";
		OutputDebugStringA(msg.c_str());
		return;
	}
	m_buttons[name] = std::make_unique<ComponentButton*>(button);
}

ComponentButton* ButtonManager::GetButton(const std::string& name) const
{
	auto it = m_buttons.find(name);
	if (it != m_buttons.end())
	{
		return *(it->second);
	}
	else
	{
		std::string msg = "ButtonManager::GetButton - button with name '" + name + "' not found\n";
		OutputDebugStringA(msg.c_str());
		return nullptr;
	}
}

Sprite* ButtonManager::GetSprite(const std::string& name) {
	SpriteManager& spriteManager = SpriteManager::Get();
	auto it = spriteManager.GetSprite(name);
	if (it != nullptr) {
		return it;
	}
	else {
		std::string msg = "ButtonManager::GetSprite - sprite with name '" + name + "' not found\n";
		OutputDebugStringA(msg.c_str());
	}
	return nullptr;
}

