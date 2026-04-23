#include "pch.h"
#include "ScriptCamera.h"

void ScriptCamera::Init()
{
    m_name = "ScriptCamera";

    GameManager* gm = GameManager::GetInstance();

    m_pCamera = RenderSystem::Get().GetActiveCamera();
    if (!m_pCamera)
    {
        m_pCamera = new Camera();
        XMFLOAT3 camPos = { -10.0f, 10.0f, -10.0f };
        m_pCamera->LookAt(XMLoadFloat3(&camPos), XMVectorZero(), XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
        m_pCamera->m_transform.SetOffset(camPos);
    }

    float aspect = static_cast<float>(GameManager::GetInstance()->GetWindow()->GetClientWidth())
        / static_cast<float>(GameManager::GetInstance()->GetWindow()->GetClientHeight());
    m_pCamera->SetLens(0.25f * XM_PI, aspect, 0.1f, 1000.0f);
    m_pCamera->UpdateViewMatrix();

    RenderSystem::Get().SetActiveCamera(m_pCamera);

    if (m_pEntity)
    {
        XMFLOAT3 entPosF = XMFLOAT3(
            m_pEntity->m_transform.GetWorldPosition().x + m_offset.x,
            m_pEntity->m_transform.GetWorldPosition().y + m_offset.y,
            m_pEntity->m_transform.GetWorldPosition().z + m_offset.z);
        m_currPos = entPosF;
        m_prevPos = entPosF;
    }
}

void ScriptCamera::FixedUpdate(float dt)
{
    if (!m_pEntity) return;

    m_prevPos = m_currPos;

    XMFLOAT3 entPosF = XMFLOAT3(
        m_pEntity->m_transform.GetWorldPosition().x + m_offset.x,
        m_pEntity->m_transform.GetWorldPosition().y + m_offset.y,
        m_pEntity->m_transform.GetWorldPosition().z + m_offset.z);

    m_currPos = entPosF;
}

void ScriptCamera::Update(float dt)
{
    if (m_pCamera == nullptr)
        return;

    if (!m_pEntity) return;

    float alpha = GameManager::GetInstance()->GetInterpolationAlpha();

    XMVECTOR prevV = XMLoadFloat3(&m_prevPos);
    XMVECTOR currV = XMLoadFloat3(&m_currPos);
    XMVECTOR entPosV = XMVectorLerp(prevV, currV, alpha);

    XMVECTOR entLook = m_pEntity->m_transform.GetLook();
    entLook = XMVector3Normalize(entLook);

    XMVECTOR worldUp = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

    XMVECTOR target = XMVectorAdd(entPosV, entLook);
    m_pCamera->LookAt(entPosV, target, worldUp);

    m_pCamera->UpdateViewMatrix();
}

void ScriptCamera::SnapToPosition(const XMFLOAT3& pos)
{
    m_currPos = pos;
    m_prevPos = pos;
    if (m_pCamera)
    {
        XMVECTOR pv = XMLoadFloat3(&pos);
        XMVECTOR look = m_pEntity->m_transform.GetLook();
        XMVECTOR up = m_pEntity->m_transform.GetUp();
        XMVECTOR target = XMVectorAdd(pv, look);

        m_pCamera->LookAt(pv, target, up);
        m_pCamera->UpdateViewMatrix();
    }
}