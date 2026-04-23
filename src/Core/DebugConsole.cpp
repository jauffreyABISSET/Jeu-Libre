#include "pch.h"
#include "DebugConsole.h"
#include <windows.h>
#include <stdio.h>
#include <iostream>
#include <atomic>

static std::atomic<int> g_consoleRefCount{ 0 };

void CreateDebugConsole(const char* title, bool disableClose)
{
    if (g_consoleRefCount.fetch_add(1) > 0)
    {
        if (title && GetConsoleWindow()) SetConsoleTitleA(title);
        return;
    }

    if (!AllocConsole())
    {
        g_consoleRefCount.fetch_sub(1);
        return;
    }

    if (title) SetConsoleTitleA(title);

    FILE* fp = nullptr;
    freopen_s(&fp, "CONIN$", "r", stdin);
    freopen_s(&fp, "CONOUT$", "w", stdout);
    freopen_s(&fp, "CONOUT$", "w", stderr);

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::ios::sync_with_stdio(true);
    std::cout.clear();
    std::cerr.clear();
    std::cin.clear();

    if (disableClose)
    {
        HWND hwnd = GetConsoleWindow();
        if (hwnd)
        {
            HMENU hMenu = GetSystemMenu(hwnd, FALSE);
            if (hMenu)
            {
                DeleteMenu(hMenu, SC_CLOSE, MF_BYCOMMAND);
                DrawMenuBar(hwnd);
            }
        }
    }
}

void DestroyDebugConsole()
{
    int prev = g_consoleRefCount.fetch_sub(1);
    if (prev <= 1)
    {
        fflush(stdout);
        fflush(stderr);
        FreeConsole();
        g_consoleRefCount.store(0);
    }
}

bool IsDebugConsoleAllocated()
{
    return g_consoleRefCount.load() > 0 && GetConsoleWindow() != nullptr;
}