#include "Renderer.h"
#include <iostream>
#include <windows.h>

using namespace std;

Renderer::Renderer(int w, int h) : width(w), height(h) {}

void Renderer::buildBuffer(const Snake& snake, const Food& food, int score, bool isPaused,
                           int difficultyLevel, int moveThreshold, bool isStarted) {
    backBuffer.clear();
    
    int borderWidth = width + 2;
    
    // 顶部边框
    for (int x = 0; x < borderWidth; x++) backBuffer += "□";
    backBuffer += "\n";
    
    // 游戏区域
    for (int y = 0; y < height; y++) {
        backBuffer += "□";
        for (int x = 0; x < width; x++) {
            bool drawn = false;
            if (snake.getHead().x == x && snake.getHead().y == y) {
                backBuffer += "●";
                drawn = true;
            }
            else {
                for (const auto& segment : snake.getBody()) {
                    if (segment.x == x && segment.y == y) {
                        backBuffer += "○";
                        drawn = true;
                        break;
                    }
                }
            }
            if (!drawn && food.getPosition().x == x && food.getPosition().y == y) {
                backBuffer += "☆";
                drawn = true;
            }
            if (!drawn) backBuffer += " ";
        }
        backBuffer += "□\n";
    }
    
    // 底部边框
    for (int x = 0; x < borderWidth; x++) backBuffer += "□";
    backBuffer += "\n";
    
    // 分隔线
    for (int x = 0; x < borderWidth; x++) backBuffer += "□";
    backBuffer += "\n";
    
    // 得分
    backBuffer += "□  得分：" + to_string(score);
    int padding = borderWidth - 9 - to_string(score).length();
    for (int i = 0; i < padding; i++) backBuffer += " ";
    backBuffer += "□\n";
    
    // 难度
    string diffLine = "□  难度等级：" + to_string(difficultyLevel) + "  |  移动频率：" + to_string(moveThreshold) + "帧/次";
    backBuffer += diffLine;
    padding = borderWidth - diffLine.length() + 1;
    for (int i = 0; i < padding; i++) backBuffer += " ";
    backBuffer += "□\n";
    
    // 分隔线
    for (int x = 0; x < borderWidth; x++) backBuffer += "□";
    backBuffer += "\n";
    
    // 操作提示
    backBuffer += "□  按 P 暂停 | O 保存 | L 加载 | X 退出";
    padding = borderWidth - 37;
    for (int i = 0; i < padding; i++) backBuffer += " ";
    backBuffer += "□\n";
    
    // 状态提示
    if (!isStarted) {
        backBuffer += "□  按 WASD 开始游戏";
        padding = borderWidth - 21;
        for (int i = 0; i < padding; i++) backBuffer += " ";
        backBuffer += "□\n";
    } else if (isPaused) {
        backBuffer += "□  游戏暂停，按 P 继续";
        padding = borderWidth - 23;
        for (int i = 0; i < padding; i++) backBuffer += " ";
        backBuffer += "□\n";
    }
    
    // 底部边框
    for (int x = 0; x < borderWidth; x++) backBuffer += "□";
    backBuffer += "\n";
}

void Renderer::renderBuffer() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    // 光标移动到左上角
    COORD topLeft = {0, 0};
    SetConsoleCursorPosition(hConsole, topLeft);
    
    // 输出内容
    cout << backBuffer;
    cout.flush();
    
    // 关键：再次将光标移动到左上角，防止滚动
    SetConsoleCursorPosition(hConsole, topLeft);
}

void Renderer::render(const Snake& snake, const Food& food, int score, bool isPaused,
                      int difficultyLevel, int moveThreshold, bool isStarted) {
    buildBuffer(snake, food, score, isPaused, difficultyLevel, moveThreshold, isStarted);
    renderBuffer();
}

void Renderer::clear() {
    system("cls");
}