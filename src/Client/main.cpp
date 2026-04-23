#include "pch.h"
#include "AppClient.h"

int WINAPI WinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ PSTR cmdLine,
    _In_ int cmdShow
){
    (void)hPrevInstance;
    (void)cmdLine;
    (void)cmdShow;


    AppManager::RegisterAppFactory([](Window*) -> AppManager* {
        return new AppClient();
    });

    GameManager* pGameManager = GameManager::GetInstance();

	bool customResolution = true;
	int customWidth = 1280;
	int customHeight = 720;

	int screenW = customResolution ? customWidth : GetSystemMetrics(SM_CXSCREEN);
	int screenH = customResolution ? customHeight : GetSystemMetrics(SM_CYSCREEN);

	pGameManager->Init(hInstance, true, screenW, screenH);

    AppManager::GetApp()->Init();

    pGameManager->Run();
    pGameManager->Destroy();

    return 0;
}