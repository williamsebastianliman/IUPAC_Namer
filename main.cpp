#include "types.h"
#include "config.h"

#include "map.h"
#include "model.h"
#include "render.h"

#include "chain.h"

#include "camera.h"
#include <windows.h>
#include <conio.h>

static void simulate_alt_enter() {
    keybd_event(VK_MENU,   0x38, 0, 0);
    keybd_event(VK_RETURN, 0x1C, 0, 0);
    keybd_event(VK_RETURN, 0x1C, 2, 0);
    keybd_event(VK_MENU,   0x38, 2, 0);
}

static void fullscreen_console() {
    HWND h = GetConsoleWindow();
    ShowWindow(h, SW_MAXIMIZE);

    CONSOLE_FONT_INFOEX cfi = { sizeof cfi };
    cfi.dwFontSize.X = 4;
    cfi.dwFontSize.Y = 6;
    wcscpy(cfi.FaceName, L"Consolas");
    SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &cfi);

    Sleep(100);

    CONSOLE_SCREEN_BUFFER_INFO info;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
    COORD size = {
        (SHORT)(info.srWindow.Right  - info.srWindow.Left + 1),
        (SHORT)(info.srWindow.Bottom - info.srWindow.Top  + 1)
    };
    SetConsoleScreenBufferSize(GetStdHandle(STD_OUTPUT_HANDLE), size);
}

int main() {
    simulate_alt_enter();
    fullscreen_console();

    Camera* cam = initCamera(0, 0, 5, 4);
    root = insertModel(NULL, NONE, 4);
    computeBoundaries();
    loadModel();
    focusCamera(cam);
    moveCamera(cam);

    return 0;
}
