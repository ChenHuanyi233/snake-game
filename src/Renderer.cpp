#include "Renderer.h"
#include <iostream>
#include <windows.h>

Renderer::Renderer(int w, int h) : width(w), height(h) {
    // 隐藏光标
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(console, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(console, &cursorInfo);
}

void Renderer::buildBuffer(const Snake& snake, const Food& food, int score, bool isPaused) {
    backBuffer.clear();
    
    // 添加分数和状态信息
    backBuffer += "Score: " + std::to_string(score) + "\n";
    if (isPaused) {
        backBuffer += "PAUSED - Press P to resume\n";
    }
    backBuffer += "Controls: WASD (move), P (pause), O (save), L (load), X (exit)\n";
    
    // 顶部边框
    for (int i = 0; i < width; i++) {
        backBuffer += "#";
    }
    backBuffer += "\n";
    
    // 游戏区域
    for (int y = 0; y < height; y++) {
        backBuffer += "#";
        
        for (int x = 0; x < width; x++) {
            bool drawn = false;
            
            // 检查是否是蛇身
            for (const auto& segment : snake.getBody()) {
                if (segment.x == x && segment.y == y) {
                    if (segment.x == snake.getHead().x && segment.y == snake.getHead().y) {
                        backBuffer += "O";
                    } else {
                        backBuffer += "o";
                    }
                    drawn = true;
                    break;
                }
            }
            
            // 检查是否是食物
            if (!drawn && food.getPosition().x == x && food.getPosition().y == y) {
                backBuffer += "F";
                drawn = true;
            }
            
            // 空白
            if (!drawn) {
                backBuffer += " ";
            }
        }
        
        backBuffer += "#\n";
    }
    
    // 底部边框
    for (int i = 0; i < width; i++) {
        backBuffer += "#";
    }
    backBuffer += "\n";
}
void Renderer::renderBuffer() {
    // 移动到控制台左上角
    COORD cursorPosition;
    cursorPosition.X = 0;
    cursorPosition.Y = 0;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cursorPosition);
    
    // 一次性输出整个缓冲区
    std::cout << backBuffer;
}

void Renderer::render(const Snake& snake, const Food& food, int score, bool isPaused) {
    buildBuffer(snake, food, score, isPaused);
    renderBuffer();
}

void Renderer::clear() {
    system("cls");
}