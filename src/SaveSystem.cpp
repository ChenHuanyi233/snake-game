#include "SaveSystem.h"
#include <fstream>
#include <iostream>
#include <windows.h>
#include <direct.h>

using namespace std;

void createSavesFolder() {
    _mkdir("saves");
}

bool GameState::saveToFile(const std::string& filename) const {
    createSavesFolder();
    
    string fullPath = "saves/" + filename;
    
    ofstream file(fullPath, ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    size_t snakeSize = snakeBody.size();
    file.write(reinterpret_cast<const char*>(&snakeSize), sizeof(snakeSize));
    for (const auto& p : snakeBody) {
        file.write(reinterpret_cast<const char*>(&p), sizeof(Point));
    }
    
    file.write(reinterpret_cast<const char*>(&food), sizeof(Point));
    file.write(reinterpret_cast<const char*>(&direction), sizeof(direction));
    file.write(reinterpret_cast<const char*>(&score), sizeof(score));
    file.write(reinterpret_cast<const char*>(&width), sizeof(width));
    file.write(reinterpret_cast<const char*>(&height), sizeof(height));
    
    file.close();
    return true;
}

bool GameState::loadFromFile(const std::string& filename) {  // 去掉 const
    string fullPath = "saves/" + filename;
    
    ifstream file(fullPath, ios::binary);
    if (!file.is_open()) {
        return false;
    }
    
    size_t snakeSize;
    file.read(reinterpret_cast<char*>(&snakeSize), sizeof(snakeSize));
    
    snakeBody.clear();
    for (size_t i = 0; i < snakeSize; i++) {
        Point p;
        file.read(reinterpret_cast<char*>(&p), sizeof(Point));
        snakeBody.push_back(p);
    }
    
    file.read(reinterpret_cast<char*>(&food), sizeof(Point));
    file.read(reinterpret_cast<char*>(&direction), sizeof(direction));
    file.read(reinterpret_cast<char*>(&score), sizeof(score));
    file.read(reinterpret_cast<char*>(&width), sizeof(width));
    file.read(reinterpret_cast<char*>(&height), sizeof(height));
    
    file.close();
    return true;
}

bool SaveSystem::saveGame(const GameState& state, const std::string& filename) {
    return state.saveToFile(filename);
}

bool SaveSystem::loadGame(GameState& state, const std::string& filename) {
    return state.loadFromFile(filename);
}