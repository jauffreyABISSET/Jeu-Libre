#pragma once
#include <windows.h>
#include <cstdio>

void CreateDebugConsole(const char* title = "Debug Console", bool disableClose = true);
void DestroyDebugConsole();
bool IsDebugConsoleAllocated();