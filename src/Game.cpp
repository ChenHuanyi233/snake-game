#include "Game.h"
#include <windows.h>
#include <conio.h>
#include <iostream>

using namespace std;

Game::Game(int w, int h) : width(w), height(h), renderer(w, h), food(w, h) {
    score = 0;
    isGameOver = false;
    isPaused = false;
    isStarted = false;
    
    difficultyLevel = 1;
    moveCounter = 0;
    moveThreshold = 8;
}

void Game::updateDifficulty() {
    int newLevel = score / 50 + 1;
    if (newLevel > 10) newLevel = 10;
    
    if (newLevel != difficultyLevel) {
        difficultyLevel = newLevel;
        
        if (difficultyLevel == 1) moveThreshold = 8;
        else if (difficultyLevel == 2) moveThreshold = 7;
        else if (difficultyLevel == 3) moveThreshold = 6;
        else if (difficultyLevel == 4) moveThreshold = 5;
        else if (difficultyLevel == 5) moveThreshold = 4;
        else if (difficultyLevel == 6) moveThreshold = 3;
        else if (difficultyLevel == 7) moveThreshold = 2;
        else moveThreshold = 1;
    }
}

void Game::reset() {
    snake = Snake();
    food = Food(width, height);
    food.generate(snake);
    score = 0;
    difficultyLevel = 1;
    moveCounter = 0;
    moveThreshold = 8;
    isGameOver = false;
    isPaused = false;
    isStarted = false;
    
    while (_kbhit()) {
        _getch();
    }
}

void Game::handleInput() {
    input.update();
    
    if (input.isExitPressed()) {
        isGameOver = true;
    }
    
    if (!isStarted) {
        Direction dir = input.getDirection();
        if (dir != Direction::STOP) {
            isStarted = true;
            snake.changeDirection(dir);
        }
        return;
    }
    
    if (input.isPausePressed()) {
        isPaused = !isPaused;
    }
    
    if (input.isSavePressed() && !isGameOver) {
        saveGame();
    }
    
    if (input.isLoadPressed() && !isGameOver) {
        loadGame();
    }
    
    Direction dir = input.getDirection();
    if (dir != Direction::STOP && !isPaused) {
        Direction currentDir = snake.getDirection();
        if ((dir == Direction::LEFT && currentDir != Direction::RIGHT) ||
            (dir == Direction::RIGHT && currentDir != Direction::LEFT) ||
            (dir == Direction::UP && currentDir != Direction::DOWN) ||
            (dir == Direction::DOWN && currentDir != Direction::UP)) {
            snake.changeDirection(dir);
        }
    }
}

void Game::update() {
    if (!isStarted || isPaused || isGameOver) return;
    
    moveCounter++;
    
    if (moveCounter >= moveThreshold) {
        moveCounter = 0;
        
        Point head = snake.getHead();
        Point foodPos = food.getPosition();
        bool ateFood = (head.x == foodPos.x && head.y == foodPos.y);
        
        snake.move(ateFood);
        
        if (ateFood) {
            score += 10;
            updateDifficulty();
            food.generate(snake);
        }
        
        checkCollisions();
    }
}

void Game::checkCollisions() {
    Point head = snake.getHead();
    
    if (head.x <= 0 || head.x >= width -  1 || head.y <= 0 || head.y >= height - 1) {
        isGameOver = true;
        return;
    }
    
    if (snake.checkSelfCollision()) {
        isGameOver = true;
        return;
    }
}

void Game::saveGame() {
    GameState state;
    state.snakeBody = snake.getBody();
    state.food = food.getPosition();
    state.direction = static_cast<int>(snake.getDirection());
    state.score = score;
    state.width = width;
    state.height = height;
    
    if (SaveSystem::saveGame(state)) {
        cout << "\n□  游戏已保存！                      □";
        Sleep(800);
    } else {
        cout << "\n□  保存失败！                        □";
        Sleep(800);
    }
}

void Game::loadGame() {
    GameState state;
    if (SaveSystem::loadGame(state)) {
        snake.setBody(state.snakeBody);
        snake.setDirection(static_cast<Direction>(state.direction));
        food.setPosition(state.food.x, state.food.y);
        score = state.score;
        width = state.width;
        height = state.height;
        isStarted = true;
        isPaused = false;
        isGameOver = false;
        updateDifficulty();
        moveCounter = 0;
        
        cout << "\n□  游戏已加载！                      □";
        Sleep(800);
    } else {
        cout << "\n□  没有找到存档文件！                □";
        Sleep(800);
    }
}

void Game::run() {
    system("if not exist saves mkdir saves");
    
    const int FRAMES_PER_SECOND = 20;
    const int SKIP_TICKS = 1000 / FRAMES_PER_SECOND;
    DWORD next_Game_Tick = GetTickCount();
    int sleep_Time = 0;
    
    while (!isGameOver)
    {
        handleInput();
        update();
        renderer.render(snake, food, score, isPaused, difficultyLevel, moveThreshold, isStarted);
        
        next_Game_Tick += SKIP_TICKS;
        sleep_Time = next_Game_Tick - GetTickCount();
        if (sleep_Time > 0) Sleep(sleep_Time);
    }
    
    // 游戏结束画面
    system("cls");
    
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, 12);
    
    int borderWidth = width + 2;
    
    // 顶部边框
    for (int x = 0; x < borderWidth; x++) cout << "□";
    cout << endl;
    
    // 空行
    cout << "□";
    for (int x = 0; x < borderWidth - 2; x++) cout << " ";
    cout << "□" << endl;
    
    // 标题（居中）
    string title = "GAME OVER";
    cout << "□";
    int leftPad = (borderWidth - 2 - title.length()) / 2;
    for (int i = 0; i < leftPad; i++) cout << " ";
    cout << title;
    int rightPad = borderWidth - 2 - leftPad - title.length();
    for (int i = 0; i < rightPad; i++) cout << " ";
    cout << "□" << endl;
    
    // 空行
    cout << "□";
    for (int x = 0; x < borderWidth - 2; x++) cout << " ";
    cout << "□" << endl;
    
    // 得分（居中）
    string scoreStr = "最终得分：" + to_string(score);
    cout << "□";
    leftPad = (borderWidth - 2 - scoreStr.length()) / 2;
    for (int i = 0; i < leftPad; i++) cout << " ";
    cout << scoreStr;
    rightPad = borderWidth - 2 - leftPad - scoreStr.length();
    for (int i = 0; i < rightPad; i++) cout << " ";
    cout << "□" << endl;
    
    // 难度（居中）
    string diffStr = "最高难度：" + to_string(difficultyLevel);
    cout << "□";
    leftPad = (borderWidth - 2 - diffStr.length()) / 2;
    for (int i = 0; i < leftPad; i++) cout << " ";
    cout << diffStr;
    rightPad = borderWidth - 2 - leftPad - diffStr.length();
    for (int i = 0; i < rightPad; i++) cout << " ";
    cout << "□" << endl;
    
    // 空行
    cout << "□";
    for (int x = 0; x < borderWidth - 2; x++) cout << " ";
    cout << "□" << endl;
    
    // 提示（居中）
    string tipStr = "按 R 重新开始  按任意键退出";
    cout << "□";
    leftPad = (borderWidth - 2 - tipStr.length()) / 2;
    for (int i = 0; i < leftPad; i++) cout << " ";
    cout << tipStr;
    rightPad = borderWidth - 2 - leftPad - tipStr.length();
    for (int i = 0; i < rightPad; i++) cout << " ";
    cout << "□" << endl;
    
    // 空行
    cout << "□";
    for (int x = 0; x < borderWidth - 2; x++) cout << " ";
    cout << "□" << endl;
    
    // 底部边框
    for (int x = 0; x < borderWidth; x++) cout << "□";
    cout << endl;
    
    SetConsoleTextAttribute(h, 7);
    
    int ch = _getch();
    if (ch == 'r' || ch == 'R') {
        reset();
        run();
    }
}