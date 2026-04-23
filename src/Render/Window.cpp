#include "pch.h"
#include "Window.h"


static LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

bool Window::Init(HINSTANCE hInst, const std::wstring& caption, int width, int height)
{
	mhAppInst = hInst;

	// Create the main application window.
    WNDCLASS wc = {};
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = MainWndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInst;
	wc.hIcon = LoadIcon(0, IDI_APPLICATION);
	wc.hCursor = LoadCursor(0, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)GetStockObject(NULL_BRUSH);
	wc.lpszMenuName = nullptr;
	wc.lpszClassName = L"MainWnd";
	if (!RegisterClass(&wc))
	{
		MessageBox(0, L"RegisterClass Failed.", nullptr, 0);
		return false;
	}

	RECT R = { 0, 0, width, height };
	mClientWidth = width;
	mClientHeight = height;
	AdjustWindowRect(&R, WS_OVERLAPPEDWINDOW, false);

	int adjustedWidth = R.right - R.left;
	int adjustedHeight = R.bottom - R.top;

	HWND hwnd = CreateWindow(
		L"MainWnd", caption.c_str(),
		WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
		adjustedWidth, adjustedHeight, nullptr, nullptr, hInst, nullptr);

	if (!hwnd)
	{
		MessageBox(0, L"CreateWindow Failed.", nullptr, 0);
		return false;
	}
	mhMainWnd = hwnd;
	ShowWindow(hwnd, SW_SHOW);
	
	return true;
}

HINSTANCE Window::AppInst()const
{
	return mhAppInst;
}

HWND Window::MainWnd()const
{
	return mhMainWnd;
}

float Window::AspectRatio()const
{
	return static_cast<float>(mClientWidth) / mClientHeight;
}

const std::wstring& Window::GetCaption() const
{
	return mMainWndCaption;
}

void Window::SetTitle(const std::wstring& caption)
{
	mMainWndCaption = caption;
	SetWindowText(mhMainWnd, mMainWndCaption.c_str());
}

int Window::GetClientWidth() const
{
	if (!GameManager::GetInstance()->GetWindow())
		return 0;

	return mClientWidth;
}

int Window::GetClientHeight() const
{
	if (!GameManager::GetInstance()->GetWindow())
		return 0;
	return mClientHeight;
}

HWND Window::GetHandle() const
{
	return mhMainWnd;
}

std::wstring Window::GetTitle() const
{
	return mMainWndCaption;
}

void Window::SetClientWidth(int width)
{
	if (!GameManager::GetInstance()->GetWindow())
		return;

	mClientWidth = width;
	RECT R = { 0, 0, width, mClientHeight };
	AdjustWindowRect(&R, WS_OVERLAPPEDWINDOW, false);
	int adjustedWidth = R.right - R.left;
	int adjustedHeight = R.bottom - R.top;
	SetWindowPos(mhMainWnd, nullptr, 0, 0, adjustedWidth, adjustedHeight, SWP_NOMOVE | SWP_NOZORDER);
}

void Window::SetClientHeight(int height)
{
	if (!GameManager::GetInstance()->GetWindow())
		return ;

	mClientHeight = height;
	RECT R = { 0, 0, mClientWidth, height };
	AdjustWindowRect(&R, WS_OVERLAPPEDWINDOW, false);
	int adjustedWidth = R.right - R.left;
	int adjustedHeight = R.bottom - R.top;
	SetWindowPos(mhMainWnd, nullptr, 0, 0, adjustedWidth, adjustedHeight, SWP_NOMOVE | SWP_NOZORDER);
}

HWND Window::GetHWND() const
{
	return mhMainWnd;
}

void Window::SetClientSize(int width, int height)
{
	if (!GameManager::GetInstance()->GetWindow())
		return;

	mClientWidth = width;
	mClientHeight = height;
	RECT R = { 0, 0, width, height };
	AdjustWindowRect(&R, WS_OVERLAPPEDWINDOW, false);
	int adjustedWidth = R.right - R.left;
	int adjustedHeight = R.bottom - R.top;
	SetWindowPos(mhMainWnd, nullptr, 0, 0, adjustedWidth, adjustedHeight, SWP_NOMOVE | SWP_NOZORDER);
}

LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	switch (msg)
	{
	case WM_CLOSE:
		PostQuitMessage(0);
		return 0;

	case WM_DESTROY:
		return 0;

	case WM_SIZE:
		GameManager::GetInstance()->GetWindow()->SetClientSize(LOWORD(lParam), HIWORD(lParam));
		break;

	case WM_MOUSEWHEEL:
	{
		short delta = GET_WHEEL_DELTA_WPARAM(wParam);
		InputSystem::AddWheelDelta(delta);
		return 0;
	}

	default:
		break;
	}

	return DefWindowProc(hwnd, msg, wParam, lParam);
}

