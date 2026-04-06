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
    bool loadFromFile(const std::string& filename);
};

class SaveSystem {
public:
    static bool saveGame(const GameState& state, const std::string& filename = "saves/savegame.dat");
    static bool loadGame(GameState& state, const std::string& filename = "saves/savegame.dat");
};