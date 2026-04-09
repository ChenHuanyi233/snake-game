#pragma once
#include "Snake.h"
#include "Food.h"
#include "Renderer.h"
#include "Input.h"
#include "SaveSystem.h"

class Game {
private:
    Snake snake;
    Food food;
    Renderer renderer;
    Input input;
    
    int score;
    int width;
    int height;
    bool isGameOver;
    bool isPaused;
    bool isStarted;
    
    int difficultyLevel;
    int moveCounter;
    int moveThreshold;
    
    void update();
    void checkCollisions();
    void handleInput();
    void saveGame();
    void loadGame();
    void reset();
    void updateDifficulty();
    
public:
    Game(int w = 20, int h = 20);
    void run();
};