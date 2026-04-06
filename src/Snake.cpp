#include "Snake.h"

Snake::Snake() {
    // 初始蛇身：3个格子，水平放置
    body.clear();
    body.push_back(Point(10, 10));  // 蛇头
    body.push_back(Point(9, 10));   // 蛇身
    body.push_back(Point(8, 10));   // 蛇尾
    currentDir = Direction::RIGHT;
    nextDir = Direction::RIGHT;
}

void Snake::move(bool grow) {
    currentDir = nextDir;
    Point newHead = body.front();
    
    // 根据方向计算新头位置
    switch(currentDir) {
        case Direction::LEFT:
            newHead.x--;
            break;
        case Direction::RIGHT:
            newHead.x++;
            break;
        case Direction::UP:
            newHead.y--;
            break;
        case Direction::DOWN:
            newHead.y++;
            break;
        default:
            break;
    }
    
    // 插入新头
    body.push_front(newHead);
    
    // 如果不需要增长，删除尾部
    if (!grow) {
        body.pop_back();
    }
}

void Snake::changeDirection(Direction newDir) {
    // 防止180度掉头
    if ((currentDir == Direction::LEFT && newDir == Direction::RIGHT) ||
        (currentDir == Direction::RIGHT && newDir == Direction::LEFT) ||
        (currentDir == Direction::UP && newDir == Direction::DOWN) ||
        (currentDir == Direction::DOWN && newDir == Direction::UP)) {
        return;
    }
    nextDir = newDir;
}

bool Snake::checkSelfCollision() const {
    Point head = body.front();
    // 从第二个元素开始检查（跳过蛇头）
    for (size_t i = 1; i < body.size(); i++) {
        if (body[i].x == head.x && body[i].y == head.y) {
            return true;
        }
    }
    return false;
}