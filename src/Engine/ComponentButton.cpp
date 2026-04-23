#include "pch.h"
#include "ComponentButton.h"
#include "ComponentSprite.h"

ComponentButton::ComponentButton(Entity* e) : ComponentMeshRenderer(e)
{
}

ComponentButton::~ComponentButton()
{
}

void ComponentButton::Init()
{
    if (m_pEntity && !m_pEntity->GetComponent<ComponentSprite>()) {
        m_pEntity->AddComponent<ComponentSprite>();
    }
}

void ComponentButton::Update(float dt)
{
    if (!m_pEntity) return;

    auto spriteComp = m_pEntity->GetComponent<ComponentSprite>();
    if (!spriteComp) return;

    XMFLOAT2 mouseClient = GetMousePosition();

    GameManager* gm = GameManager::GetInstance();
    float screenW = gm->GetWindow()->GetClientWidth();
    float screenH = gm->GetWindow()->GetClientHeight();

    XMFLOAT3 pos = m_pEntity->m_transform.GetPosition();
    XMFLOAT3 scale = m_pEntity->m_transform.GetScale();

    XMFLOAT2 sizePx = spriteComp->GetSpritePixelSize();
    float spritePixelW = sizePx.x;
    float spritePixelH = sizePx.y;
    
    if (mouseClient.x < 0.0f || mouseClient.y < 0.0f || mouseClient.x > screenW || mouseClient.y > screenH)
    {
        if (changeSpriteOnHover && spriteComp && !m_defaultSprite.empty()) {
            spriteComp->SetSprite(m_defaultSprite);
        }
        changeSpriteOnHover = false;
        return;
    }

    bool over = false;

	float halfW = scale.x * 0.5f * spritePixelW;
    float halfH = scale.y * 0.5f * spritePixelH;
    float adjLeft = pos.x - halfW;
    float adjRight = pos.x + halfW;
    float adjTop = pos.y - halfH;
    float adjBottom = pos.y + halfH;

    over = (mouseClient.x >= adjLeft && mouseClient.x <= adjRight && mouseClient.y >= adjTop && mouseClient.y <= adjBottom);
    
    if (over)
    {
        if (!changeSpriteOnHover && m_buttonState != ButtonState::Clicked && m_buttonState != ButtonState::Locked)
        {

            if (!m_hoverSprite.empty() && spriteComp)
            {
                m_defaultSprite = spriteComp->GetSpriteName();
                spriteComp->SetSprite(m_hoverSprite);
				SwitchState(ButtonState::Hovering);
            }
            changeSpriteOnHover = true;

            if (m_onHoveringEnter) m_onHoveringEnter();
        }
        else
        {
            if (m_onHovering)
                m_onHovering();
        }

        if (GetButtonDown(Mouse::MOUSELEFT))
        {
            if (m_onClickDown) m_onClickDown();
        }

        if (GetButton(Mouse::MOUSELEFT))
        {
            if (m_onClick) m_onClick();
        }

        if (GetButtonUp(Mouse::MOUSELEFT))
        {
            if (m_onClickUp) m_onClickUp();

            if (spriteComp)
            {
                if (m_defaultSprite.empty())
                    m_defaultSprite = spriteComp->GetSpriteName();

                if (!m_clickedSprite.empty())
                {
                    const std::string& cur = spriteComp->GetSpriteName();
                    if (cur != m_clickedSprite)
                    {
                        if (m_buttonState != ButtonState::Locked)
                        {
                            spriteComp->SetSprite(m_clickedSprite);
                            SwitchState(ButtonState::Clicked);
                            changeSpriteOnHover = false;
                        }
                    }
                    else
                    {
                        spriteComp->SetSprite(m_defaultSprite);
                        SwitchState(ButtonState::Default);
                        changeSpriteOnHover = false;
                    }
                }
                else
                {
                    if (m_buttonState != ButtonState::Locked)
                        SwitchState(ButtonState::Clicked);
                }
            }
            else
            {
                if (m_buttonState != ButtonState::Locked)
                    SwitchState(ButtonState::Clicked);
            }
        }
    }
    else
    {
        if (changeSpriteOnHover)
        {
            if (spriteComp && !m_defaultSprite.empty() && m_buttonState != ButtonState::Clicked) {
                spriteComp->SetSprite(m_defaultSprite);

                SwitchState(ButtonState::Default);
            }
            changeSpriteOnHover = false;

            if (m_onHoveringExit) m_onHoveringExit();
        }
    }
}

std::unique_ptr<Component> ComponentButton::Clone() const
{
    return std::make_unique<ComponentButton>(*this);
}

ComponentType* ComponentButton::GetTag()
{
    m_type = ComponentType::Button;
    return &m_type;
}

void ComponentButton::Deserialize(const nlohmann::json& j)
{
}

void ComponentButton::Serialize(nlohmann::json& j) const
{
    j["type"] = "Button";
}

void ComponentButton::SetOnClickDown(std::function<void()> callback)
{
    m_onClickDown = callback;
}

void ComponentButton::SetOnClick(std::function<void()> callback)
{
    m_onClick = callback;
}

void ComponentButton::SetOnClickUp(std::function<void()> callback)
{
    m_onClickUp = callback;
}

void ComponentButton::SetOnHoveringEnter(std::function<void()> callback)
{
    m_onHoveringEnter = callback;
}

void ComponentButton::SetOnHovering(std::function<void()> callback)
{
    m_onHovering = callback;
}

void ComponentButton::SetOnHoveringExit(std::function<void()> callback)
{
    m_onHoveringExit = callback;
}

void ComponentButton::SetHoveringSprite(const std::string spriteName)
{
    m_hoverSprite = spriteName;
}

void ComponentButton::SetOnLocked(std::function<void()> callback)
{
    m_onLocked = callback;
}

void ComponentButton::SetOnUnlocked(std::function<void()> callback)
{
    m_onUnlocked = callback;
}

void ComponentButton::SetNewSprite()
{
    auto spriteComp = m_pEntity ? m_pEntity->GetComponent<ComponentSprite>() : nullptr;
    if (!spriteComp) return;

    m_defaultSprite = spriteComp->GetSpriteName();

    if (!m_hoverSprite.empty())
    {
        spriteComp->SetSprite(m_hoverSprite);
    }

    changeSpriteOnHover = true;
}
void ComponentButton::SetAllSprites(const std::string& spriteNamedefault, const std::string& spriteNameHovering, const std::string& spriteNameClicked)
{
    m_defaultSprite = spriteNamedefault;
    m_hoverSprite = spriteNameHovering;
    m_clickedSprite = spriteNameClicked;

    auto spriteComp = m_pEntity ? m_pEntity->GetComponent<ComponentSprite>() : nullptr;
    if (!spriteComp && m_pEntity) {
        spriteComp = m_pEntity->AddComponent<ComponentSprite>();
    }

    if (spriteComp && !m_defaultSprite.empty()) {
        spriteComp->SetSprite(m_defaultSprite);
    }
}

void ComponentButton::SetAllSprites(const std::string& spriteNamedefault, const std::string& spriteNameHovering, const std::string& spriteNameClicked, const std::string& spriteLocked, const std::string spriteUnlocked)
{
    m_defaultSprite = spriteNamedefault;
    m_hoverSprite = spriteNameHovering;
    m_clickedSprite = spriteNameClicked;
    m_lockedSprite = spriteLocked;
    m_unlockedSprite = spriteUnlocked;

    auto spriteComp = m_pEntity ? m_pEntity->GetComponent<ComponentSprite>() : nullptr;
    if (!spriteComp && m_pEntity) {
        spriteComp = m_pEntity->AddComponent<ComponentSprite>();
    }

    if (spriteComp && !m_defaultSprite.empty()) {
        spriteComp->SetSprite(m_defaultSprite);
    }
}

void ComponentButton::SetState(ButtonState state)
{
    ButtonState prev = static_cast<ButtonState>(m_buttonState);
    m_buttonState = static_cast<int>(state);
    auto spriteComp = m_pEntity ? m_pEntity->GetComponent<ComponentSprite>() : nullptr;

    changeSpriteOnHover = false;

    if (!spriteComp) return;
    switch (state)
    {
    case ButtonState::Default:
        if (!m_defaultSprite.empty()) spriteComp->SetSprite(m_defaultSprite);
        break;
    case ButtonState::Hovering:
        if (!m_hoverSprite.empty()) spriteComp->SetSprite(m_hoverSprite);
        break;
    case ButtonState::Clicked:
        if (!m_clickedSprite.empty()) spriteComp->SetSprite(m_clickedSprite);
        break;
    case ButtonState::Locked:
        if (!m_lockedSprite.empty()) spriteComp->SetSprite(m_lockedSprite);
        break;
    case ButtonState::Unlocked:
        if (!m_unlockedSprite.empty()) spriteComp->SetSprite(m_unlockedSprite);
        break;
    }

    // notifications si l'état a changé
    if (prev != state)
    {
        if (state == ButtonState::Locked && m_onLocked) m_onLocked();
        if (state == ButtonState::Unlocked && m_onUnlocked) m_onUnlocked();
    }
}

void ComponentButton::SwitchState(ButtonState state)
{
    if (m_buttonState == state) return;
    SetState(state);
}