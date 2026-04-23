#include "pch.h"
#include "InputSystem.h"
#include <map>

static int g_wheelDelta = 0;
static bool s_wheelTicksCached = false;
static int s_wheelTicksCache = 0;

void InputSystem::AddWheelDelta(short delta)
{
    g_wheelDelta += static_cast<int>(delta);
}

int InputSystem::GetAndResetWheelDelta()
{
    int v = g_wheelDelta;
    g_wheelDelta = 0;
    return v;
}

int InputSystem::GetWheelTicks()
{
    if (!s_wheelTicksCached) {
        int delta = GetAndResetWheelDelta();
        s_wheelTicksCache = delta / WHEEL_DELTA;
        s_wheelTicksCached = true;
    }
    return s_wheelTicksCache;
}

bool InputSystem::GetWheelUp()
{
    int ticks = GetWheelTicks();
    return ticks > 0;
}

bool InputSystem::GetWheelDown()
{
    int ticks = GetWheelTicks();
    return ticks < 0;
}

inline static std::map<Keyboard::Key, int> s_keyboardMap = {
    { Keyboard::LEFT,            VK_LEFT     },
    { Keyboard::UP,              VK_UP       },
    { Keyboard::RIGHT,           VK_RIGHT    },
    { Keyboard::DOWN,            VK_DOWN     },
    { Keyboard::SHIFT,           VK_LSHIFT   },
    { Keyboard::CONTROL,         VK_LCONTROL },
    { Keyboard::SPACE,           VK_SPACE    },
	{ Keyboard::ESCAPE,          VK_ESCAPE   },
    { Keyboard::ALT,             VK_MENU     },
	{ Keyboard::TAB,             VK_TAB      },
	{ Keyboard::ENTER,           VK_RETURN   },
	{ Keyboard::BACKSPACE,       VK_BACK     },
    { Keyboard::A,               'A'         },
    { Keyboard::B,               'B'         },
    { Keyboard::C,               'C'         },
    { Keyboard::D,               'D'         },
    { Keyboard::E,               'E'         },
    { Keyboard::F,               'F'         },
    { Keyboard::G,               'G'         },
    { Keyboard::H,               'H'         },
    { Keyboard::I,               'I'         },
    { Keyboard::J,               'J'         },
    { Keyboard::K,               'K'         },
    { Keyboard::L,               'L'         },
    { Keyboard::M,               'M'         },
    { Keyboard::N,               'N'         },
    { Keyboard::O,               'O'         },
    { Keyboard::P,               'P'         },
    { Keyboard::Q,               'Q'         },
    { Keyboard::R,               'R'         },
    { Keyboard::S,               'S'         },
    { Keyboard::T,               'T'         },
    { Keyboard::U,               'U'         },
    { Keyboard::V,               'V'         },
    { Keyboard::W,               'W'         },
    { Keyboard::X,               'X'         },
    { Keyboard::Y,               'Y'         },
	{ Keyboard::Z,               'Z'         }
};

inline static std::map<Mouse::Button, int> s_mouseMap = {
    { Mouse::MOUSELEFT,     VK_LBUTTON  },
    { Mouse::MOUSERIGHT,    VK_RBUTTON  },
    { Mouse::MIDDLE,        VK_MBUTTON  },
};

void InputSystem::HandleInputs()
{
    s_wheelTicksCached = false;
    s_wheelTicksCache = 0;

    if (s_windowHandle == nullptr) {
        s_windowHandle = GetForegroundWindow();
    }

    HWND foreground = GetForegroundWindow();
    if (foreground != s_windowHandle)
    {
        for (auto& kv : s_keyboardMap)
        {
            s_keyboardStates[kv.first] = States::NONE;
        }
        for (auto& kv : s_mouseMap)
        {
            s_mouseStates[kv.first] = States::NONE;
        }

        return;
    }

    // Keyboard
    for (auto& [key, code] : s_keyboardMap)
    {
        bool pressed = (GetAsyncKeyState(code) & 0x8000) != 0;

        States& state = s_keyboardStates[key];

        bool wasPressed = (state == PRESSED || state == DOWN);

        if (pressed)
            state = wasPressed ? PRESSED : DOWN;
        else
            state = wasPressed ? UP : NONE;
    }

    // Mouse
    for (auto& [button, code] : s_mouseMap)
    {
        bool pressed = (GetAsyncKeyState(code) & 0x8000) != 0;

        States& state = s_mouseStates[button];
        bool wasPressed = (state == PRESSED || state == DOWN);

        state = pressed ? (wasPressed ? PRESSED : DOWN)
            : (wasPressed ? UP : NONE);
    }
}

