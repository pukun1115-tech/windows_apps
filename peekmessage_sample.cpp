#ifndef UNICODE
#define UNICODE
#endif

#include <windows.h>

int x = 0;
int y = 256;
int speed = 5;

LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam
) {
    switch (uMsg) {
        case WM_ERASEBKGND: {
            return 1;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);

            RECT clientRect;
            GetClientRect(hwnd, &clientRect);
            int width = clientRect.right - clientRect.left;
            int height = clientRect.bottom - clientRect.top;

            HDC memDC = CreateCompatibleDC(hdc);
            HBITMAP memBitmap = CreateCompatibleBitmap(hdc, width, height);
            HBITMAP oldBitmap = (HBITMAP)SelectObject(memDC, memBitmap);

            FillRect(memDC, &clientRect, (HBRUSH)(COLOR_WINDOW + 1));

            RECT box = { x - 8, y - 8, x + 8, y + 8 };
            HBRUSH redBrush = CreateSolidBrush(RGB(255, 0, 0));
            FillRect(memDC, &box, redBrush);
            DeleteObject(redBrush);

            BitBlt(hdc, 0, 0, width, height, memDC, 0, 0, SRCCOPY);

            SelectObject(memDC, oldBitmap);
            DeleteObject(memBitmap);
            DeleteDC(memDC);

            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_DESTROY: {
            PostQuitMessage(0);
            return 0;
        }
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI wWinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    PWSTR pCmdLine,
    int nCmdShow
) {
    const wchar_t CLASS_NAME[] = L"PeekMessage Sample Class";

    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    if (!RegisterClass(&wc)) {
        return 0;
    }

    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        L"PeekMessage Sample",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        600, 450,
        NULL, NULL, hInstance, NULL
    );

    if (hwnd == NULL) {
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);

    LARGE_INTEGER freq, prevTime, currTime;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&prevTime);

    const double targetFPS = 60.0;
    const double frameTime = 1.0 / targetFPS;

    MSG msg = {};
    while (msg.message != WM_QUIT) {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        } else {
            QueryPerformanceCounter(&currTime);
            double elapsed = (double)(currTime.QuadPart - prevTime.QuadPart) / freq.QuadPart;
            if (elapsed >= frameTime) {
                prevTime = currTime;

                if (GetForegroundWindow() == hwnd) {
                    if (GetAsyncKeyState('W') & 0x8000) y -= speed;
                    if (GetAsyncKeyState('S') & 0x8000) y += speed;
                    if (GetAsyncKeyState('D') & 0x8000) x += speed;
                    if (GetAsyncKeyState('A') & 0x8000) x -= speed;
                }

                InvalidateRect(hwnd, NULL, FALSE);
                UpdateWindow(hwnd);
            } else {
                Sleep(1);
            }
        }
    }

    return (int)msg.wParam;
}
