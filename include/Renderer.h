#pragma once
#include <string>
#include "Snake.h"
#include "Food.h"

class Renderer {
private:
    int width, height;
    std::string backBuffer;
    
    void buildBuffer(const Snake& snake, const Food& food, int score, bool isPaused,
                     int difficultyLevel, int moveThreshold, bool isStarted);
    void renderBuffer();
    
public:
    Renderer(int w = 20, int h = 20);
    void render(const Snake& snake, const Food& food, int score, bool isPaused,
                int difficultyLevel, int moveThreshold, bool isStarted);
    void clear();
};