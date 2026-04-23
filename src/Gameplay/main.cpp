#include "pch.h"
#include "Render/Window.h"
#include "Engine/AppManager.h"
#include "Gameplay/App.h"

int WINAPI WinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ PSTR cmdLine,
    _In_ int cmdShow
)
{
    (void)hPrevInstance;
    (void)cmdLine;
    (void)cmdShow;


    AppManager::RegisterAppFactory([](Window*) -> AppManager* {
        return new AppGamePlay();
        });

    GameManager* pGameManager = GameManager::GetInstance();
    pGameManager->Init(hInstance, true);

    AppManager::GetApp()->Init();

    pGameManager->Run();
    pGameManager->Destroy();

    return 0;
}