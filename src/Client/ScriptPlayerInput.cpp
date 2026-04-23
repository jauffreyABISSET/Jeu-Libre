#include "pch.h"
#include "ScriptPlayerInput.h"
#include <Server/pch.h>
#include <Server/ScriptEnemyIA.h>
#include <Server/ScriptShoot.h>
#include "AppClient.h"

void PlayerInputs::Init()
{
    m_showCursor = false;
    m_cursorLocked = true;
    LockMouseCursor(true);
    ShowMouseCursor(false);
}

void PlayerInputs::Update(float dt)
{
    std::vector<PlayerState> state;

    if (!m_pEntity) return;

    bool actualLocked = IsMouseLocked();
    if (actualLocked != m_cursorLocked)
    {
        m_cursorLocked = actualLocked;

        if (!m_cursorLocked)
        {
            Camera* cam = RenderSystem::Get().GetActiveCamera();
            XMFLOAT4 camQuat = XMFLOAT4(0.f, 0.f, 0.f, 1.f);
            if (cam) camQuat = cam->m_transform.GetQuat();

            state.clear();
            state.push_back(PlayerState::Idle);
            AppClient::GetAppClient()->SendInputs(state, camQuat);

            return;
        }
        else
        {
            LockMouseCursor(true);
        }
    }

    if (GetKeyUp(Keyboard::L)) {
        if (!GameManager::GetInstance()->GetWindow()) return;

        m_showCursor = !m_showCursor;
        m_cursorLocked = !m_cursorLocked;

        LockMouseCursor(m_cursorLocked);
        ShowMouseCursor(m_showCursor);

        if (!m_cursorLocked)
        {
            Camera* cam = RenderSystem::Get().GetActiveCamera();
            XMFLOAT4 camQuat = XMFLOAT4(0.f, 0.f, 0.f, 1.f);
            if (cam) camQuat = cam->m_transform.GetQuat();

            state.clear();
            state.push_back(PlayerState::Idle);
            AppClient::GetAppClient()->SendInputs(state, camQuat);

            return;
        }
    }

    if (!IsMouseLocked()) {
        state.clear();
        state.push_back(PlayerState::Idle);
        return;
    }

    XMFLOAT2 mouseDelta = GetMouseDelta();
    Camera* cam = RenderSystem::Get().GetActiveCamera();

    if (!cam) return;

    const float mouseSens = MOUSE_SENSITIVITY;
    cam->m_transform.Pitch(mouseDelta.y * mouseSens);
    cam->m_transform.RotateY(mouseDelta.x * mouseSens);

    if (m_pEntity && m_pEntity->GetScene())
    {
        XMFLOAT4 camQuat = cam->m_transform.GetQuat();
        m_pEntity->m_transform.SetQuat(camQuat);
    }

    XMVECTOR lookV = cam->m_transform.GetLook();
    lookV = XMVector3Normalize(lookV);
    float lx = XMVectorGetX(lookV);
    float ly = XMVectorGetY(lookV);
    float lz = XMVectorGetZ(lookV);

    float yaw = atan2f(lx, lz);
    float pitch = asinf(std::clamp(ly, -1.0f, 1.0f));

    if (GetKey(Keyboard::Z))           state.push_back(PlayerState::GoForward);
    if (GetKey(Keyboard::S))           state.push_back(PlayerState::GoBackward);
    if (GetKey(Keyboard::Q))           state.push_back(PlayerState::GoLeft);
    if (GetKey(Keyboard::D))           state.push_back(PlayerState::GoRight);
    if (GetKey(Keyboard::SHIFT))       state.push_back(PlayerState::Sprint);

    if (GetKeyDown(Keyboard::SPACE))   state.push_back(PlayerState::Jump);
    if (GetKeyDown(Keyboard::CONTROL)) state.push_back(PlayerState::Dash);

    if (GetButton(Mouse::MOUSELEFT))   state.push_back(PlayerState::AttackBasic);
    if (GetKeyDown(Keyboard::E))       state.push_back(PlayerState::AttackSpecial1);
    if (GetKeyDown(Keyboard::A))       state.push_back(PlayerState::AttackSpecial2);
    if (GetKeyDown(Keyboard::R))       state.push_back(PlayerState::AttackSpecial3);

    if (GetKey(Keyboard::LEFT))        state.push_back(PlayerState::GoLeft);
    if (GetKey(Keyboard::RIGHT))       state.push_back(PlayerState::GoRight);
    if (GetKey(Keyboard::UP))          state.push_back(PlayerState::GoForward);
    if (GetKey(Keyboard::DOWN))        state.push_back(PlayerState::GoBackward);

    if (GetKey(Keyboard::F))           state.push_back(PlayerState::Alive);

    if (GetKeyDown(Keyboard::TAB))
    {
        auto& sm = GameManager::GetInstance()->GetSceneManager();
        bool isActive = sm.IsSceneActive<UIPlayerInfo>();
        sm.SetSceneActive<UIPlayerInfo>(!isActive);

        if (!isActive)
        {
            if (auto* info = sm.GetScene<UIPlayerInfo>()) {
                info->RefreshTexts();
            }
        }
    }

    if (GetKeyDown(Keyboard::I))
    {
        auto& sm = GameManager::GetInstance()->GetSceneManager();
        bool isActive = sm.IsSceneActive<UIEndRun>();
        sm.SetSceneActive<UIEndRun>(!isActive);

        if (!isActive)
        {
            if (auto* info = sm.GetScene<UIEndRun>()) {
                info->RefreshTexts();
            }
        }
    }

    // Remplacement du debug local (freeze des ennemis) par une requête serveur
    // pour forcer la destruction des ennemis de la salle.
    if (GetKeyDown(Keyboard::K))
    {
        AppClient* app = AppClient::GetAppClient();
        if (app)
        {
            // Envoi d'un NetMsg::RoomEvent avec le payload "ForceClearRoom"
            // côté serveur AppServer::ReceivePackets traite ce message et détruit les entités réseau concernées.
            app->SendNetMsg(NetMsg::RoomEvent, std::string("ForceClearRoom"), static_cast<uint32_t>(app->GetID()));
            std::cerr << "[PlayerInputs] Requested ForceClearRoom (server will destroy enemies and broadcast)\n";
        }
    }

    if (state.empty())
        state.push_back(PlayerState::Idle);

    XMFLOAT4 camQuat = cam->m_transform.GetQuat();
    AppClient::GetAppClient()->SendInputs(state, camQuat);
}