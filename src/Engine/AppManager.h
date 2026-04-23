#pragma once

#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "D3D12.lib")
#pragma comment(lib, "dxgi.lib")

#include <vector>
#include <functional>
#include "Render/Window.h"
#include "GameManager.h"
#include "GameTimer.h"

class AppManager
{
    static AppManager* instance;
public:
    static AppManager* GetApp();
    AppManager();
    ~AppManager();

    void Initialize(Window* window);
    void Destroy();

    virtual void Init();
    virtual void Update(const GameTimer& gt);

    virtual void FixedUpdate(float dt);
    virtual void NetworkUpdate(float dt);

    void OnResize();

    using AppFactory = std::function<AppManager*(Window*)>;
    static void RegisterAppFactory(const AppFactory& factory);

    template<typename T>
    T* GetAppInstance();

private:
    bool InitDirect3D();
    void CalculateFrameStats(GameTimer gt);

    void LogAdapters();
    void LogAdapterOutputs(IDXGIAdapter* adapter);
    void LogOutputDisplayModes(IDXGIOutput* output, DXGI_FORMAT format);

protected:
    Window* m_window = nullptr;
    GameManager* m_gameManager = nullptr;
    GameTimer mTimer;

    // instances cr??es
    std::vector<AppManager*> m_apps;

    bool      mAppPaused = false;
    bool      mMinimized = false;
    bool      mMaximized = false;
    bool      mResizing = false;
    bool      mFullscreenState = false;

    bool      m4xMsaaState = false;
    UINT      m4xMsaaQuality = 0;

    IDXGIFactory4* mdxgiFactory = nullptr;
    IDXGISwapChain* mSwapChain = nullptr;

    ID3D12Fence* mFence = nullptr;
    UINT64 mCurrentFence = 0;

    D3D12_VIEWPORT mScreenViewport = {};
    D3D12_RECT mScissorRect = {};

    D3D_DRIVER_TYPE md3dDriverType = D3D_DRIVER_TYPE_HARDWARE;
    DXGI_FORMAT mBackBufferFormat = DXGI_FORMAT_R8G8B8A8_UNORM;
    DXGI_FORMAT mDepthStencilFormat = DXGI_FORMAT_D24_UNORM_S8_UINT;

    static std::vector<AppFactory> s_factories;
}; 

#include "AppManager.inl"