#include "pch.h"
#include "BaseWindow.h"
#include "Resource.h"
#include "Core.h"
BaseWindow::BaseWindow()
	: m_hInst(nullptr)
	, m_hWnd(nullptr)
{

}

BaseWindow::~BaseWindow()
{

}

int BaseWindow::Run(HINSTANCE hInstance, int nCmdShow)
{
    // Window 초기화
    this->m_hInst = hInstance;
    this->MyRegisterClass();
    this->createWindow();
    this->showWindow(nCmdShow);

    // Core 초기화
    if (!GET_SINGLE(Core)->Init(m_hWnd))
        MessageBox(m_hWnd, L"Core Init Error", L"ERROR", MB_OK);
    return this->MessageLoop();
}

ATOM BaseWindow::MyRegisterClass()
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = BaseWindow::WndProc;
    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;
    wcex.hInstance = m_hInst;
    wcex.hIcon = LoadIcon(m_hInst, MAKEINTRESOURCE(IDI_ICON1));
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName = nullptr;
    wcex.lpszClassName = L"Countess";
    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_ICON1));

    return ::RegisterClassExW(&wcex);
}

void BaseWindow::createWindow()
{
    int screenX = ::GetSystemMetrics(SM_CXSCREEN);
    int screenY = ::GetSystemMetrics(SM_CYSCREEN);
    int winposx = (screenX - WINDOW_WIDTH) / 2;
    int winposy = (screenY - WINDOW_HEIGHT) / 2;

    m_hWnd = ::CreateWindowW(L"Countess", L"Countess", WS_OVERLAPPEDWINDOW,
        winposx, winposy, WINDOW_WIDTH, WINDOW_HEIGHT, nullptr, nullptr, m_hInst, nullptr);

    RECT rtWindow = { winposx, winposy, winposx + WINDOW_WIDTH, winposy + WINDOW_HEIGHT };
    ::AdjustWindowRect(&rtWindow, WS_OVERLAPPEDWINDOW, false);

    ::MoveWindow(m_hWnd, winposx, winposy
        , rtWindow.right - rtWindow.left, rtWindow.bottom - rtWindow.top, true);
}

void BaseWindow::showWindow(int nCmdShow)
{
    ::ShowWindow(m_hWnd, nCmdShow);
}

LRESULT BaseWindow::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        // TODO: 여기에 hdc를 사용하는 그리기 코드를 추가합니다...
        //Rectangle(hdc, 100, 100, 200, 200);
        EndPaint(hWnd, &ps);
    }
    break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

int BaseWindow::MessageLoop()
{
    MSG msg;

    // 기본 메시지 루프입니다:
    while (true)
    {
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
                break;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else
        {
            GET_SINGLE(Core)->GameLoop();
        }
    }
    GET_SINGLE(Core)->CleanUp();
    return (int)msg.wParam;
}
