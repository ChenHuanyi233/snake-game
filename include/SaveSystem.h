#pragma once
#include <string>
#include <deque>
#include "Snake.h"
#include "Food.h"

struct GameState {
    std::deque<Point> snakeBody;
    Point food;
    int direction;
    int score;
    int width;
    int height;
    
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);  // 去掉 const
};

class SaveSystem {
public:
    static bool saveGame(const GameState& state, const std::string& filename = "savegame.dat");
    static bool loadGame(GameState& state, const std::string& filename = "savegame.dat");
};