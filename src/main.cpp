#include "Game.h"
#include <windows.h>

int main() {
    // 设置 UTF-8 编码
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    // 设置控制台窗口大小
    system("mode con cols=50 lines=30");
    
    // 设置控制台缓冲区大小（与窗口一样大，禁止滚动）
    COORD bufferSize;
    bufferSize.X = 50;
    bufferSize.Y = 30;  // 缓冲区高度 = 窗口高度，禁止滚动
    SetConsoleScreenBufferSize(hConsole, bufferSize);
    
    // 设置窗口位置
    SMALL_RECT windowSize;
    windowSize.Left = 0;
    windowSize.Top = 0;
    windowSize.Right = 49;
    windowSize.Bottom = 29;
    SetConsoleWindowInfo(hConsole, TRUE, &windowSize);
    
    // 隐藏光标
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
    
    Game game(20, 20);
    game.run();
    return 0;
}