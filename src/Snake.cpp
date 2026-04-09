#include "Snake.h"

Snake::Snake() {
    body.clear();
    body.push_back(Point(10, 10));
    body.push_back(Point(9, 10));
    body.push_back(Point(8, 10));
    currentDir = Direction::RIGHT;
    nextDir = Direction::RIGHT;
}

void Snake::move(bool grow) {
    currentDir = nextDir;
    Point newHead = body.front();
    
    switch(currentDir) {
        case Direction::LEFT:  newHead.x--; break;
        case Direction::RIGHT: newHead.x++; break;
        case Direction::UP:    newHead.y--; break;
        case Direction::DOWN:  newHead.y++; break;
        default: break;
    }
    
    body.push_front(newHead);
    
    if (!grow) {
        body.pop_back();
    }
}

void Snake::changeDirection(Direction newDir) {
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
    for (size_t i = 1; i < body.size(); i++) {
        if (body[i].x == head.x && body[i].y == head.y) {
            return true;
        }
    }
    return false;
}