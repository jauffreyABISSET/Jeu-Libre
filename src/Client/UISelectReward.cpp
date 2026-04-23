#include "pch.h"
#include "UISelectReward.h"
#include <unordered_set>

static std::string whitePrefix = "<RGBA>(255,255,255,255)";
static std::string greenPrefix = "<RGBA>(0,255,0,255)";
static std::string bluePrefix = "<RGBA>(0,255,255,255)";
static std::string purplePrefix = "<RGBA>(255,0,255,255)";
static std::string yellowPrefix = "<RGBA>(255,255,0,255)";

static std::string endPrefix = "<RGBA>";

static bool IsUniqueBoost(Boost b)
{
    switch (b)
    {
    case Boost::UNIQUE_POISON:
    case Boost::UNIQUE_BURN:
    case Boost::UNIQUE_FREEZE:
    case Boost::UNIQUE_CRITICAL:
    case Boost::UNIQUE_BOUNCEATTACK:
    case Boost::UNIQUE_PUSHATTACK:
    case Boost::UNIQUE_DEATHEX:
    case Boost::UNIQUE_CLONEATTACK:
    case Boost::UNIQUE_DRAINHEALTH:
        return true;
    default:
        return false;
    }
}

static std::string GetBoostName(Boost b)
{
    switch (b)
    {
    case Boost::SPEEDMOVEMENT1: return whitePrefix + "SPEEDMOVEMENT" + endPrefix;
    case Boost::SPEEDMOVEMENT2: return greenPrefix + "SPEEDMOVEMENT" + endPrefix;
    case Boost::SPEEDMOVEMENT3: return bluePrefix + "SPEEDMOVEMENT" + endPrefix;
    case Boost::FIRERATE1:      return whitePrefix + "FIRERATE" + endPrefix;
    case Boost::FIRERATE2:      return greenPrefix + "FIRERATE" + endPrefix;
    case Boost::FIRERATE3:      return bluePrefix + "FIRERATE" + endPrefix;
    case Boost::DAMAGEBOOST1:   return whitePrefix + "DAMAGEBOOST" + endPrefix;
    case Boost::DAMAGEBOOST2:   return greenPrefix + "DAMAGEBOOST" + endPrefix;
    case Boost::DAMAGEBOOST3:   return bluePrefix + "DAMAGEBOOST" + endPrefix;
    case Boost::HEALTHBOOST1:   return whitePrefix + "HEALTHBOOST" + endPrefix;
    case Boost::HEALTHBOOST2:   return greenPrefix + "HEALTHBOOST" + endPrefix;
    case Boost::HEALTHBOOST3:   return bluePrefix + "HEALTHBOOST" + endPrefix;
    case Boost::SKILLCOOLDOWN1: return whitePrefix + "SKILLCOOLDOWN" + endPrefix;
    case Boost::SKILLCOOLDOWN2: return greenPrefix + "SKILLCOOLDOWN" + endPrefix;
    case Boost::SKILLCOOLDOWN3: return bluePrefix + "SKILLCOOLDOWN" + endPrefix;
    case Boost::CRITCHANCE1:    return whitePrefix + "CRITCHANCE" + endPrefix;
    case Boost::CRITCHANCE2:    return greenPrefix + "CRITCHANCE" + endPrefix;
    case Boost::CRITCHANCE3:    return bluePrefix + "CRITCHANCE" + endPrefix;
    case Boost::CRITDAMAGE1:    return whitePrefix + "CRITDAMAGE" + endPrefix;
    case Boost::CRITDAMAGE2:    return greenPrefix + "CRITDAMAGE" + endPrefix;
    case Boost::CRITDAMAGE3:    return bluePrefix + "CRITDAMAGE" + endPrefix;

    // Unique boosts names
    case Boost::UNIQUE_POISON: return yellowPrefix + "POISON" + endPrefix;
    case Boost::UNIQUE_BURN: return yellowPrefix + "BURN" + endPrefix;
    case Boost::UNIQUE_FREEZE: return yellowPrefix + "FREEZE" + endPrefix;
    case Boost::UNIQUE_CRITICAL: return yellowPrefix + "CRITICAL" + endPrefix;
    case Boost::UNIQUE_BOUNCEATTACK: return yellowPrefix + "BOUNCE" + endPrefix;
    case Boost::UNIQUE_PUSHATTACK: return yellowPrefix + "PUSH" + endPrefix;
    case Boost::UNIQUE_DEATHEX: return yellowPrefix + "DEATHEXP" + endPrefix;
    case Boost::UNIQUE_CLONEATTACK: return yellowPrefix + "CLONE" + endPrefix;
    case Boost::UNIQUE_DRAINHEALTH: return yellowPrefix + "DRAIN" + endPrefix;

    default: return "Unknown Boost";
    }
}

static std::string GetBoostDescription(Boost b)
{
	if (IsUniqueBoost(b))
	{
		switch (b)
		{
		case Boost::UNIQUE_POISON: return yellowPrefix + "Attacks apply poison damage over time." + endPrefix;
        case Boost::UNIQUE_BURN: return yellowPrefix + "Attacks apply burn damage over time." + endPrefix;
        case Boost::UNIQUE_FREEZE: return yellowPrefix + "Chance to freeze enemies on hit." + endPrefix;
        case Boost::UNIQUE_CRITICAL: return yellowPrefix + "Higher chance to critically hit." + endPrefix;
        case Boost::UNIQUE_BOUNCEATTACK: return yellowPrefix + "Attacks can bounce to nearby enemies." + endPrefix;
        case Boost::UNIQUE_PUSHATTACK: return yellowPrefix + "Hit pushes enemies back." + endPrefix;
        case Boost::UNIQUE_DEATHEX: return yellowPrefix + "Enemies explode on death." + endPrefix;
        case Boost::UNIQUE_CLONEATTACK: return yellowPrefix + "Summon a clone to attack briefly." + endPrefix;
        case Boost::UNIQUE_DRAINHEALTH: return yellowPrefix + "Attacks drain life to restore you." + endPrefix;
		default: return "Description unavailable.";
		}
	}

	switch (b)
	{
	case Boost::SPEEDMOVEMENT1: return "Increases movement speed.";
	case Boost::SPEEDMOVEMENT2: return "Increases movement speed.";
	case Boost::SPEEDMOVEMENT3: return "Greatly increases movement speed.";
	case Boost::FIRERATE1:      return "Increases attack rate.";
	case Boost::FIRERATE2:      return "Increases attack rate.";
	case Boost::FIRERATE3:      return "Greatly increases attack rate.";
	case Boost::DAMAGEBOOST1:   return "Increases base physical damage.";
	case Boost::DAMAGEBOOST2:   return "Increases base physical damage.";
	case Boost::DAMAGEBOOST3:   return "Greatly increases physical damage.";
	case Boost::HEALTHBOOST1:   return "Increases your HP.";
	case Boost::HEALTHBOOST2:   return "Increases your HP.";
	case Boost::HEALTHBOOST3:   return "Greatly increases your HP.";
	case Boost::SKILLCOOLDOWN1: return "Reduces skill cooldown.";
	case Boost::SKILLCOOLDOWN2: return "Reduces skill cooldown.";
	case Boost::SKILLCOOLDOWN3: return "Greatly reduces skill cooldown.";
	case Boost::CRITCHANCE1:    return "Increases critical hit chance.";
	case Boost::CRITCHANCE2:    return "Increases critical hit chance.";
	case Boost::CRITCHANCE3:    return "Greatly increases critical hit chance.";
	case Boost::CRITDAMAGE1:    return "Increases critical damage.";
	case Boost::CRITDAMAGE2:    return "Greatly increases critical damage.";
	case Boost::CRITDAMAGE3:    return "Massively increases critical damage.";
	default: return "Description unavailable.";
	}
}

static std::string GetBoostBunusDescription(Boost b)
{
    if (IsUniqueBoost(b))
    {
        switch (b)
        {
        case Boost::UNIQUE_POISON: return yellowPrefix + "Applies Poison on hit" + endPrefix;
        case Boost::UNIQUE_BURN: return yellowPrefix + "Applies Burn on hit" + endPrefix;
        case Boost::UNIQUE_FREEZE: return yellowPrefix + "Chance to Freeze" + endPrefix;
        case Boost::UNIQUE_CRITICAL: return yellowPrefix + "100% Crit Chance" + endPrefix;
        case Boost::UNIQUE_BOUNCEATTACK: return yellowPrefix + "Bullets bounce" + endPrefix;
        case Boost::UNIQUE_PUSHATTACK: return yellowPrefix + "Push on hit" + endPrefix;
        case Boost::UNIQUE_DEATHEX: return yellowPrefix + "Enemies explode" + endPrefix;
        case Boost::UNIQUE_CLONEATTACK: return yellowPrefix + "Summon Clone" + endPrefix;
        case Boost::UNIQUE_DRAINHEALTH: return yellowPrefix + "Drain on hit" + endPrefix;
        default: return "";
        }
    }

    switch (b)
    {
    case Boost::SPEEDMOVEMENT1: return whitePrefix + "+10% Movement Speed" + endPrefix;
    case Boost::SPEEDMOVEMENT2: return greenPrefix + "+20% Movement Speed" + endPrefix;
    case Boost::SPEEDMOVEMENT3: return bluePrefix + "+30% Movement Speed" + endPrefix;

    case Boost::FIRERATE1:      return whitePrefix + "+10% HP" + endPrefix;
    case Boost::FIRERATE2:      return greenPrefix + "+20% HP" + endPrefix;
    case Boost::FIRERATE3:      return bluePrefix + "+30% HP" + endPrefix;

    case Boost::DAMAGEBOOST1:   return whitePrefix + "+5% Attack" + endPrefix;
    case Boost::DAMAGEBOOST2:   return greenPrefix + "+10% Attack" + endPrefix;
    case Boost::DAMAGEBOOST3:   return bluePrefix + "+15% Attack" + endPrefix;

    case Boost::HEALTHBOOST1:   return whitePrefix + "+10 HP" + endPrefix;
    case Boost::HEALTHBOOST2:   return greenPrefix + "+20 HP" + endPrefix;
    case Boost::HEALTHBOOST3:   return bluePrefix + "+30 HP" + endPrefix;

    case Boost::SKILLCOOLDOWN1: return whitePrefix + "-10% Cooldown" + endPrefix;
    case Boost::SKILLCOOLDOWN2: return greenPrefix + "-20% Cooldown" + endPrefix;
    case Boost::SKILLCOOLDOWN3: return bluePrefix + "-30% Cooldown" + endPrefix;

    case Boost::CRITCHANCE1:    return whitePrefix + "+5% Crit Chance" + endPrefix;
    case Boost::CRITCHANCE2:    return greenPrefix + "+10% Crit Chance" + endPrefix;
    case Boost::CRITCHANCE3:    return bluePrefix + "+15% Crit Chance" + endPrefix;

    case Boost::CRITDAMAGE1:    return whitePrefix + "+10% Crit Damage" + endPrefix;
    case Boost::CRITDAMAGE2:    return greenPrefix + "+20% Crit Damage" + endPrefix;
    case Boost::CRITDAMAGE3:    return bluePrefix + "+30% Crit Damage" + endPrefix;

    default: return "Description unavailable.";
    }
}

static const char* TierToRoman(int tier)
{
	switch (tier) {
	case 1: return "I";
	case 2: return "II";
	case 3: return "III";
	default: return "";
	}
}

static std::string GetBoostTier(Boost b)
{
	int idx = static_cast<int>(b);
	int tier = (idx % 3) + 1;
    switch (tier)
    {
    case 1:
        return whitePrefix + TierToRoman(tier) + endPrefix;
        break;
    case 2:
        return greenPrefix + TierToRoman(tier) + endPrefix;
        break;
    case 3:
        return bluePrefix + TierToRoman(tier) + endPrefix;
        break;
    default:
		return "";
    }
}

void UISelectReward::Init()
{
    float screenW = static_cast<float>(GameManager::GetInstance()->GetWindow()->GetClientWidth());
    float screenH = static_cast<float>(GameManager::GetInstance()->GetWindow()->GetClientHeight());
    float centerX = GetCenterWindowX();
    float centerY = GetCenterWindowY();

    const int nbTop = 3;
    float topRowYOffset = screenH * 0.30f;
    float bottomRowYOffset = screenH * 0.30f;

    XMFLOAT2 topFrameScale(4.0f, 3.5f);
    XMFLOAT2 bottomFrameScale(15.0f, 2.6f);

    float paddingX = screenW / static_cast<float>(nbTop + 1);
    float topY = centerY - topRowYOffset;

    XMFLOAT2 topTextScale(2.f, 2.5f);
    XMFLOAT2 descTextScale(topTextScale.x * 0.6, topTextScale.y * 1.2);

    AppClient* appClient = AppClient::GetAppClient();
    m_stats = appClient->GetLocalPlayer()->GetEntity()->GetScript<ScriptStats>();

    m_descriptions.clear();
    m_topButtons.clear();

    for (int i = 0; i < nbTop; ++i)
    {
        Entity* frame = CreateEntity();
        float posX = paddingX * static_cast<float>(i + 1);
        frame->m_transform.SetPosition(XMFLOAT2(posX, topY));
        frame->m_transform.SetScale(topFrameScale);
        frame->AddComponent<ComponentSprite>()->SetSprite("MainMenuButton");

        auto* btnComp = frame->AddComponent<ComponentButton>();
        btnComp->SetAllSprites("ButtonMenuOff", "ButtonMenuHover", "ButtonMenuOn");

        float btnY = topY - (topFrameScale.y * 0.42f);

        Entity* btnTitle = CreateEntity();
        btnTitle->SetName("BoostTitle");
        btnTitle->m_transform.SetPosition(XMFLOAT2(posX, btnY - (topTextScale.y * 5.f)));
        btnTitle->m_transform.SetScale(topTextScale);
        btnTitle->AddComponent<ComponentText>()->SetFont("Pixel");
        btnTitle->GetComponent<ComponentText>()->SetText("...");

        Entity* btnTier = CreateEntity();
        btnTier->SetName("BoostTier");
        btnTier->m_transform.SetPosition(XMFLOAT2(posX, btnY + (topTextScale.y * 5.f)));
        btnTier->m_transform.SetScale(topTextScale);
        btnTier->AddComponent<ComponentText>()->SetFont("Pixel");
        btnTier->GetComponent<ComponentText>()->SetText("");

        frame->AddChild(btnTitle);
        frame->AddChild(btnTier);

        int labelIndex = i;

        btnComp->SetOnClickUp([this, labelIndex, frame]() {
            ApplyStatsToPlayer(labelIndex, frame);
            SceneManager& sm = GameManager::GetInstance()->GetSceneManager();
            sm.SetSceneActive<UISelectReward>(false);
        });

        m_topButtons.push_back(std::make_pair(frame, labelIndex));
    }

    Entity* bottomFrame = CreateEntity();
    bottomFrame->m_transform.SetPosition(XMFLOAT2(centerX, centerY + bottomRowYOffset));
    bottomFrame->m_transform.SetScale(bottomFrameScale);
    bottomFrame->AddComponent<ComponentSprite>()->SetSprite("MainMenuButton");

    Entity* bottomDesc = CreateEntity();
    bottomDesc->m_transform.SetPosition(XMFLOAT2(centerX, centerY + bottomRowYOffset - (descTextScale.y * 3.f)));
    bottomDesc->m_transform.SetScale(descTextScale);
    bottomDesc->AddComponent<ComponentText>()->SetFont("Pixel");
    bottomDesc->GetComponent<ComponentText>()->SetText("Survolez un choix pour voir sa description.");
    bottomFrame->AddChild(bottomDesc);

    Entity* bottomValue = CreateEntity();
    bottomValue->m_transform.SetPosition(XMFLOAT2(centerX, centerY + bottomRowYOffset + (descTextScale.y * 3.f)));
    bottomValue->m_transform.SetScale(XMFLOAT2(descTextScale.x, descTextScale.y));
    bottomValue->AddComponent<ComponentText>()->SetFont("Pixel");
    bottomValue->GetComponent<ComponentText>()->SetText("");
    bottomFrame->AddChild(bottomValue);

    float confirmW = 4.0f;
    float confirmH = 2.0f;

    Entity* confirmBtn = CreateEntity();
    confirmBtn->m_transform.SetPosition(XMFLOAT2(centerX, centerY));
    confirmBtn->m_transform.SetScale(XMFLOAT2(confirmW, confirmH));
    confirmBtn->AddComponent<ComponentSprite>()->SetSprite("MainMenuButton");
    confirmBtn->AddComponent<ComponentButton>()->SetAllSprites("ButtonMenuOff", "ButtonMenuHover", "ButtonMenuOn");

    Entity* confirmLabel = CreateEntity();
    confirmLabel->m_transform.SetPosition(XMFLOAT2(centerX, centerY));
    confirmLabel->m_transform.SetScale(XMFLOAT2(topTextScale.x * 1.2, topTextScale.y * 1.2));
    confirmLabel->AddComponent<ComponentText>()->SetFont("Pixel");
    confirmLabel->GetComponent<ComponentText>()->SetText(yellowPrefix + "+ 25 Golds" + endPrefix);
    confirmBtn->AddChild(confirmLabel);

    confirmBtn->GetComponent<ComponentButton>()->SetOnClickUp([]() {
        SceneManager& sm = GameManager::GetInstance()->GetSceneManager();
        sm.SetSceneActive<UISelectReward>(false);
    });

    for (auto& p : m_topButtons)
    {
        Entity* topBtn = p.first;
        int idx = p.second;
        if (!topBtn) continue;

        topBtn->GetComponent<ComponentButton>()->SetOnHoveringEnter([bottomDesc, bottomValue, this, idx]() {
            Boost b = m_topBoosts[idx];
            auto it = m_descriptions.find(b);

            if (it != m_descriptions.end()) {
                if (auto* txt = bottomDesc->GetComponent<ComponentText>())
                    txt->SetText(it->second);
                if (auto* val = bottomValue->GetComponent<ComponentText>())
                    val->SetText(GetBoostBunusDescription(b));
            }
        });
    }

    RefreshTexts();

    if (!m_topBoosts.empty())
    {
        Boost b0 = m_topBoosts.front();
        if (auto* txt = bottomDesc->GetComponent<ComponentText>()) {
            auto it = m_descriptions.find(b0);
            if (it != m_descriptions.end()) txt->SetText(it->second);
        }
        if (auto* val = bottomValue->GetComponent<ComponentText>()) {
            val->SetText(GetBoostBunusDescription(b0));
        }
    }
}

void UISelectReward::Update(const GameTimer& gt)
{
    (void)gt;
}

void UISelectReward::Draw(const GameTimer& gt)
{
    (void)gt;
}

void UISelectReward::RefreshTexts()
{
    const int count = 3;
    std::unordered_set<int> used;
    m_topBoosts.clear();
    m_descriptions.clear();

    int maxBoost = static_cast<int>(Boost::UNIQUE_DRAINHEALTH);

    while (static_cast<int>(m_topBoosts.size()) < count)
    {
        int randomBoost = Random::GetInt(0, maxBoost);
        if (used.find(randomBoost) != used.end()) continue;

        Boost candidate = static_cast<Boost>(randomBoost);
        if (IsUniqueBoost(candidate) && m_stats) {
            const UniqueEffect& ue = m_stats->GetStats().uniqueEffect;
            bool owned = false;
            switch (candidate) {
            case Boost::UNIQUE_POISON: owned = ue.poison; break;
            case Boost::UNIQUE_BURN: owned = ue.burn; break;
            case Boost::UNIQUE_FREEZE: owned = ue.freeze; break;
            case Boost::UNIQUE_CRITICAL: owned = ue.critical; break;
            case Boost::UNIQUE_BOUNCEATTACK: owned = ue.bounceAttack; break;
            case Boost::UNIQUE_PUSHATTACK: owned = ue.pushAttack; break;
            case Boost::UNIQUE_DEATHEX: owned = ue.deathExplosion; break;
            case Boost::UNIQUE_CLONEATTACK: owned = ue.CloneAttack; break;
            case Boost::UNIQUE_DRAINHEALTH: owned = ue.drainHealth; break;
            default: owned = false; break;
            }
            if (owned) continue;
        }

        used.insert(randomBoost);
        Boost b = static_cast<Boost>(randomBoost);
        m_topBoosts.push_back(b);

        m_descriptions[b] = GetBoostDescription(b);
    }

    for (auto& p : m_topButtons)
    {
        Entity* frame = p.first;
        int idx = p.second;
        if (!frame) continue;
        if (idx < 0 || idx >= static_cast<int>(m_topBoosts.size())) continue;

        Boost b = m_topBoosts[idx];
        std::string title = GetBoostName(b);
        std::string tierStr = IsUniqueBoost(b) ? "" : GetBoostTier(b);

        for (Entity* child : frame->GetChildren())
        {
            if (!child) continue;
            const std::string& name = child->GetName();
            if (name == "BoostTitle")
            {
                if (auto* txt = child->GetComponent<ComponentText>()) {
                    txt->SetText(title);
                }
            }
            else if (name == "BoostTier")
            {
                if (auto* txt = child->GetComponent<ComponentText>()) {
                    txt->SetText(tierStr);
                }
            }
        }
    }
}

void UISelectReward::ApplyStatsToPlayer(int idx, Entity* button)
{
    if (!m_stats) return;
    if (idx < 0 || idx >= static_cast<int>(m_topBoosts.size())) return;

    Boost b = m_topBoosts[idx];
    switch (b)
    {
    case Boost::SPEEDMOVEMENT1:
        m_stats->GetStats().AddMovementSpeedBoost(10.0f);
        break;
    case Boost::SPEEDMOVEMENT2:
        m_stats->GetStats().AddMovementSpeedBoost(20.0f);
        break;
    case Boost::SPEEDMOVEMENT3:
        m_stats->GetStats().AddMovementSpeedBoost(30.0f);
        break;
    case Boost::FIRERATE1:
        m_stats->GetStats().AddHealthBoost(10.0f);
        break;
    case Boost::FIRERATE2:
        m_stats->GetStats().AddHealthBoost(20.0f);
        break;
    case Boost::FIRERATE3:
        m_stats->GetStats().AddHealthBoost(30.0f);
        break;
    case Boost::DAMAGEBOOST1:
        m_stats->GetStats().AddAttackBoost(5.0f);
        break;
    case Boost::DAMAGEBOOST2:
        m_stats->GetStats().AddAttackBoost(10.0f);
        break;
    case Boost::DAMAGEBOOST3:
        m_stats->GetStats().AddAttackBoost(15.0f);
        break;
    case Boost::HEALTHBOOST1:
        m_stats->GetStats().AddAttackBoost(10.0f);
        break;
    case Boost::HEALTHBOOST2:
        m_stats->GetStats().AddAttackBoost(20.0f);
        break;
    case Boost::HEALTHBOOST3:
        m_stats->GetStats().AddAttackBoost(30.0f);
        break;
    case Boost::SKILLCOOLDOWN1:
        m_stats->GetStats().AddCooldownBoost(10.0f);
        break;
    case Boost::SKILLCOOLDOWN2:
        m_stats->GetStats().AddCooldownBoost(20.0f);
        break;
    case Boost::SKILLCOOLDOWN3:
        m_stats->GetStats().AddCooldownBoost(30.0f);
        break;
    case Boost::CRITCHANCE1:
        m_stats->GetStats().AddCriticalChanceBoost(5.f);
        break;
    case Boost::CRITCHANCE2:
        m_stats->GetStats().AddCriticalChanceBoost(10.f);
        break;
    case Boost::CRITCHANCE3:
        m_stats->GetStats().AddCriticalChanceBoost(15.f);
        break;
    case Boost::CRITDAMAGE1:
        m_stats->GetStats().AddCriticalDamageBoost(10.f);
        break;
    case Boost::CRITDAMAGE2:
        m_stats->GetStats().AddCriticalDamageBoost(20.f);
        break;
    case Boost::CRITDAMAGE3:
        m_stats->GetStats().AddCriticalDamageBoost(30.f);
        break;

    // Uniques -> activer le flag correspondant
    case Boost::UNIQUE_POISON:
        m_stats->GetStats().uniqueEffect.poison = true;
        break;
    case Boost::UNIQUE_BURN:
        m_stats->GetStats().uniqueEffect.burn = true;
        break;
    case Boost::UNIQUE_FREEZE:
        m_stats->GetStats().uniqueEffect.freeze = true;
        break;
    case Boost::UNIQUE_CRITICAL:
        m_stats->GetStats().uniqueEffect.critical = true;
        break;
    case Boost::UNIQUE_BOUNCEATTACK:
        m_stats->GetStats().uniqueEffect.bounceAttack = true;
        break;
    case Boost::UNIQUE_PUSHATTACK:
        m_stats->GetStats().uniqueEffect.pushAttack = true;
        break;
    case Boost::UNIQUE_DEATHEX:
        m_stats->GetStats().uniqueEffect.deathExplosion = true;
        break;
    case Boost::UNIQUE_CLONEATTACK:
        m_stats->GetStats().uniqueEffect.CloneAttack = true;
        break;
    case Boost::UNIQUE_DRAINHEALTH:
        m_stats->GetStats().uniqueEffect.drainHealth = true;
        break;

    default:
        break;
    }

	SceneManager& sm = GameManager::GetInstance()->GetSceneManager();

    sm.SetSceneActive<UISelectReward>(false);

    bool anyUIOpen = sm.IsSceneActive<UISelectReward>() ||
        sm.IsSceneActive<UIPlayerInfo>();

    ShowMouseCursor(anyUIOpen);
    LockMouseCursor(!anyUIOpen);

    AppClient::GetAppClient()->SendStats();
}