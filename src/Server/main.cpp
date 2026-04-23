#include "pch.h"
#include "AppServer.h"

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


    AppManager::RegisterAppFactory([](Window*)->AppManager* { return new AppServer(); });

    GameManager* pGameManager = GameManager::GetInstance();
    // no windows
    pGameManager->Init(hInstance, false);

    AppManager::GetApp()->Init();

    pGameManager->Run();
    pGameManager->Destroy();

    return 0;
}