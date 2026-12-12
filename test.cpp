#ifndef UNICODE
#define UNICODE
#endif

#include <windows.h>

int x = 0;
int y = 256;
const UINT_PTR TIMER_ID = 1; // タイマー識別用のID

LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT uMsg,
    WPARAM wParam,
    LPARAM lParam
) {
    switch (uMsg) {
        case WM_CREATE: {
            // ウィンドウ作成時に16ミリ秒ごとのタイマーを開始
            SetTimer(hwnd, TIMER_ID, 16, NULL);
            return 0;
        }

        case WM_TIMER: {
            if (wParam == TIMER_ID) {
                // ドラッグ中もここが呼ばれ続ける
                x += 4;

                RECT clientRect;
                GetClientRect(hwnd, &clientRect);
                if (x > clientRect.right) {
                    x = -128;
                }

                InvalidateRect(hwnd, NULL, FALSE);
            }
            return 0;
        }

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

            RECT box = { x, y, x + 128, y + 128 };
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
            // タイマーを停止して破棄
            KillTimer(hwnd, TIMER_ID);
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

    MSG msg = {};
    while (msg.message != WM_QUIT) {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        } else {
            // 更新処理はWM_TIMERに移したため、ここはCPUを休ませるだけ
            Sleep(1);
        }
    }

    return (int)msg.wParam;
}
