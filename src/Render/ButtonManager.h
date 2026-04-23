#pragma once

class ComponentButton;

class ButtonManager
{
public:
	static ButtonManager& Get();

	static void RegisterButton(const std::string& name, ComponentButton* button);

	ComponentButton* GetButton(const std::string& name) const;

	Sprite* GetSprite(const std::string& name);

private:
	static std::unordered_map<std::string, std::unique_ptr<ComponentButton*>> m_buttons;

};

