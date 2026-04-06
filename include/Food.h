#pragma once
#include "Snake.h"

class Food {
private:
    Point position;
    int width;
    int height;
    
public:
    Food(int w = 20, int h = 20);
    void generate(const Snake& snake);
    void setPosition(int x, int y) { position = Point(x, y); }  
    Point getPosition() const { return position; }
};