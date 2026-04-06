#pragma once
#include <deque>
#include <vector>

struct Point {
    int x, y;
    Point(int x = 0, int y = 0) : x(x), y(y) {}
    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

enum class Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };

class Snake {
private:
    std::deque<Point> body;
    Direction currentDir;
    Direction nextDir;
    
public:
    Snake();
    void move(bool grow = false);
    void changeDirection(Direction newDir);
    bool checkSelfCollision() const;
    const std::deque<Point>& getBody() const { return body; }
    Point getHead() const { return body.front(); }
    Direction getDirection() const { return currentDir; }
    void setDirection(Direction dir) { currentDir = dir; }
    void setBody(const std::deque<Point>& newBody) { body = newBody; }
    int getLength() const { return body.size(); }
};