#include "Game.h"
#include <windows.h>
#include <conio.h>
#include <iostream>

Game::Game(int w, int h) : width(w), height(h), renderer(w, h), food(w, h) {
    score = 0;
    isGameOver = false;
    isPaused = false;
    isStarted = false;  // 初始未开始
}

void Game::reset() {
    // 重置蛇
    snake = Snake();
    // 重置食物
    food = Food(width, height);
    food.generate(snake);
    // 重置分数
    score = 0;
    // 重置状态
    isGameOver = false;
    isPaused = false;
    isStarted = false;
    while (_kbhit()){
        _getch();
    }
}

void Game::handleInput() {
    input.update();
    
    if (input.isExitPressed()) {
        isGameOver = true;
    }
    
    // 游戏未开始时，按方向键开始游戏
    if (!isStarted) {
        Direction dir = input.getDirection();
        if (dir != Direction::STOP) {
            isStarted = true;  // 开始游戏
            snake.changeDirection(dir);  // 设置初始方向
        }
        return;  // 未开始时不处理其他游戏逻辑
    }
    
    // 游戏开始后的输入处理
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
        snake.changeDirection(dir);
    }
}

void Game::update() {
    if (!isStarted || isPaused || isGameOver) return;
    
    // 检查是否吃到食物
    Point head = snake.getHead();
    Point foodPos = food.getPosition();
    bool ateFood = (head.x == foodPos.x && head.y == foodPos.y);
    
    // 移动蛇
    snake.move(ateFood);
    
    // 如果吃到食物，增加分数并生成新食物
    if (ateFood) {
        score += 10;
        food.generate(snake);
    }
    
    checkCollisions();
}

void Game::checkCollisions() {
    Point head = snake.getHead();
    
    // 墙体碰撞检测
    if (head.x <= 0 || head.x >= width - 1 || head.y <= 0 || head.y >= height - 1) {
        isGameOver = true;
        return;
    }
    
    // 自身碰撞检测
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
        // 显示保存提示（在控制台角落）
        std::cout << "\nGame Saved!";
        Sleep(500);
    }
}

void Game::loadGame() {
    GameState state;
    if (SaveSystem::loadGame(state)) {
        snake.setBody(state.snakeBody);
        snake.setDirection(static_cast<Direction>(state.direction));
        food.setPosition(state.food.x, state.food.y);  // 现在可以使用了
        score = state.score;
        width = state.width;
        height = state.height;
        isStarted = true;
        isPaused = false;
        std::cout << "\nGame Loaded!";
        Sleep(500);
    }
}

void Game::run() {
    const int frameDelay = 100;
    
    while (!isGameOver) {
        handleInput();
        update();
        
        // 显示提示信息
        if (!isStarted) {
            renderer.render(snake, food, score, false);
            // 在画面底部显示提示
            std::cout << "\nPress WASD to start the game...\n";
        } else {
            renderer.render(snake, food, score, isPaused);
        }
        
        Sleep(frameDelay);
    }
    
    // 游戏结束显示
    system("cls");
    std::cout << "\n\n\n";
    std::cout << "     **********************************\n";
    std::cout << "     *                                *\n";
    std::cout << "     *         GAME OVER!             *\n";
    std::cout << "     *                                *\n";
    std::cout << "     *   Final Score: " << score << " *\n";
    std::cout << "     *                                *\n";
    std::cout << "     **********************************\n\n";
    std::cout << "     Press R to restart or any other key to exit...\n";
    
    // 等待用户按键
    int ch = _getch();
    
    if (ch == 'r' || ch == 'R') {
        // 重新开始游戏
        reset();
        
        // 清空输入缓冲区
        while (_kbhit()) {
            _getch();
        }
        
        // 重新运行游戏
        run();
    }
    // 否则直接退出函数，程序结束
}
