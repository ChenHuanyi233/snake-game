#include "Food.h"
#include <cstdlib>
#include <ctime>

Food::Food(int w, int h) : width(w), height(h) {
    srand(time(nullptr));
    position = Point(15, 10);
}

void Food::generate(const Snake& snake) {
    bool validPosition = false;
    
    while (!validPosition) {
        validPosition = true;
        // 在边界内生成食物（边界是墙体）
        position.x = rand() % (width - 2) + 1;
        position.y = rand() % (height - 2) + 1;
        
        // 检查是否与蛇身重叠
        for (const auto& segment : snake.getBody()) {
            if (segment.x == position.x && segment.y == position.y) {
                validPosition = false;
                break;
            }
        }
    }
}