#pragma once
#include "ComponentMeshRenderer.h"

enum ButtonState
{
	Default = 0,
	Hovering = 1,
	Clicked = 2,

	Locked = 3,
	Unlocked = 4
};

class ComponentButton : public ComponentMeshRenderer
{
	ComponentType m_type;
	std::function<void()> m_onClickDown;
	std::function<void()> m_onClick;
	std::function<void()> m_onClickUp;

	std::function<void()> m_onLocked;
	std::function<void()> m_onUnlocked;

	std::function<void()> m_onHoveringEnter;
	std::function<void()> m_onHovering;
	std::function<void()> m_onHoveringExit;

	std::string m_hoverSprite;
	std::string m_defaultSprite;
	std::string m_clickedSprite;
	std::string m_lockedSprite;
	std::string m_unlockedSprite;

	bool changeSpriteOnHover = false;
	bool changeSpriteOnClick = false;

    XMFLOAT2 m_hitboxOffset{ 0.f, 0.f };

	std::vector<std::string> m_tags;

	int m_buttonState = ButtonState::Default;
public :
		ComponentButton(Entity* e);
		~ComponentButton();

		void Init() override;
		void Update(float dt) override;

		std::unique_ptr<Component> Clone() const override;
		ComponentType* GetTag() override;

		void Deserialize(const nlohmann::json& j) override;
		void Serialize(nlohmann::json& j) const override;

		void SetOnClickDown(std::function<void()> callback);
		void SetOnClick(std::function<void()> callback);
		void SetOnClickUp(std::function<void()> callback);

		void SetOnHoveringEnter(std::function<void()> callback);
		void SetOnHovering(std::function<void()> callback);
		void SetOnHoveringExit(std::function<void()> callback);

		void SetOnLocked(std::function<void()> callback);
		void SetOnUnlocked(std::function<void()> callback);

		void SetHoveringSprite(const std::string spriteName);
		void SetNewSprite();

		void SetAllSprites(const std::string& spriteNamedefault, const std::string& spriteNameHovering, const std::string& spriteNameClicked);
		void SetAllSprites(const std::string& spriteNamedefault, const std::string& spriteNameHovering, const std::string& spriteNameClicked, const std::string& spriteLocked, const std::string spriteUnlocked);

		bool IsDefault() const { return m_buttonState == ButtonState::Default; }
		bool IsHovering() const { return m_buttonState == ButtonState::Hovering; }
		bool IsClicked() const { return m_buttonState == ButtonState::Clicked; }
		bool IsLocked() const { return m_buttonState == ButtonState::Locked; }
		bool IsUnlocked() const { return m_buttonState == ButtonState::Unlocked; }

		void SetState(ButtonState state);
		ButtonState GetState() const { return static_cast<ButtonState>(m_buttonState); }

		void SwitchState(ButtonState state);

};

