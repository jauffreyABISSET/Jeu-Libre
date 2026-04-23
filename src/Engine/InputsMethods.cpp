#include "pch.h"
#include "InputsMethods.h"
#include "InputSystem.h"

XMFLOAT2 GetMousePosition()
{
    POINT p;
    GetCursorPos(&p);
    ScreenToClient(InputSystem::s_windowHandle, &p);
    return XMFLOAT2(static_cast<float>(p.x), static_cast<float>(p.y));
}

void SetMousePosition(XMFLOAT2 const& coordinates)
{
    POINT p{ static_cast<long>(coordinates.x), static_cast<long>(coordinates.y) };
    ClientToScreen(InputSystem::s_windowHandle, &p);
    SetCursorPos(p.x, p.y);
}

void ShowMouseCursor(bool showMouse)
{
    switch (showMouse) {
    case true: {
        while (InputSystem::s_cursorVisibilityCount < 0)
            InputSystem::s_cursorVisibilityCount = ShowCursor(TRUE);
        break;
    }
    case false: {
        while (InputSystem::s_cursorVisibilityCount >= 0)
            InputSystem::s_cursorVisibilityCount = ShowCursor(FALSE);
        break;
    }
    }
}

// last mouse pos + init flag
XMFLOAT2 mLastMousePos = { 0.f, 0.f };
static bool s_lastMousePosInitialized = false;

static void EnsureLastMousePosInitialized(bool preferCenter = false)
{
    if (s_lastMousePosInitialized) return;
    if (GameManager::GetInstance() && GameManager::GetInstance()->GetWindow())
    {
        Window* window = GameManager::GetInstance()->GetWindow();
        float cx = window->GetClientWidth() / 2.0f;
        float cy = window->GetClientHeight() / 2.0f;
        if (preferCenter)
            mLastMousePos = XMFLOAT2(cx, cy);
        else
            mLastMousePos = GetMousePosition();
    }
    s_lastMousePosInitialized = true;
}

XMFLOAT2 LockMouseCursor(bool locked)
{
    if (GameManager::GetInstance()->GetWindow() == nullptr)
        return XMFLOAT2(0.f, 0.f);

    InputSystem::s_cursorLocked = locked;

    EnsureLastMousePosInitialized(locked);

    XMFLOAT2 mouse = GetMousePosition();

    float dx = mouse.x - mLastMousePos.x;
    float dy = mouse.y - mLastMousePos.y;

    const float maxReasonableDeltaFree = 50.f;
    if (!locked)
    {
        if (std::fabs(dx) > maxReasonableDeltaFree) dx = 0.f;
        if (std::fabs(dy) > maxReasonableDeltaFree) dy = 0.f;
    }

    if (locked)
    {
        float cx = GameManager::GetInstance()->GetWindow()->GetClientWidth() / 2.0f;
        float cy = GameManager::GetInstance()->GetWindow()->GetClientHeight() / 2.0f;
        SetMousePosition(XMFLOAT2(cx, cy));
        mLastMousePos = XMFLOAT2(cx, cy);
    }
    else
    {
        mLastMousePos = GetMousePosition();
    }

    return XMFLOAT2(dx, dy);
}

XMFLOAT2 GetMouseDelta()
{
    if (GameManager::GetInstance()->GetWindow() == nullptr)
        return XMFLOAT2(0.f, 0.f);

    EnsureLastMousePosInitialized(false);

    XMFLOAT2 mouse = GetMousePosition();

    float dx = mouse.x - mLastMousePos.x;
    float dy = mouse.y - mLastMousePos.y;

    const float maxReasonableDeltaFree = 50.f;
    if (!InputSystem::s_cursorLocked)
    {
        if (std::fabs(dx) > maxReasonableDeltaFree) dx = 0.f;
        if (std::fabs(dy) > maxReasonableDeltaFree) dy = 0.f;
        mLastMousePos = mouse;
    }
    else
    {
        GameManager* gm = GameManager::GetInstance();
        Window* window = gm->GetWindow();

        float centerX = window->GetClientWidth() / 2.0f;
        float centerY = window->GetClientHeight() / 2.0f;

        SetMousePosition(XMFLOAT2(centerX, centerY));
        mLastMousePos = XMFLOAT2(centerX, centerY);
    }

    return XMFLOAT2(dx, dy);
}

bool IsMouseLocked()
{
    return InputSystem::s_cursorLocked;
}
