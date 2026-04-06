#include "SaveSystem.h"
#include <fstream>
#include <iostream>
#include <windows.h>
#include <sys/stat.h>

#ifdef _WIN32
#include <direct.h>
#define mkdir _mkdir
#endif

bool GameState::saveToFile(const std::string& filename) const {
    // 获取当前工作目录
    char currentDir[256];
    GetCurrentDirectoryA(256, currentDir);
    std::cout << "当前目录: " << currentDir << std::endl;
    
    // 创建 saves 文件夹（如果不存在）
    mkdir("saves");
    
    // 构建完整路径
    std::string fullPath = "saves/" + filename;
    if (filename.find("/") == std::string::npos && filename.find("\\") == std::string::npos) {
        fullPath = "saves/" + filename;
    } else {
        fullPath = filename;
    }
    
    std::cout << "保存路径: " << fullPath << std::endl;
    
    std::ofstream file(fullPath, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "错误：无法创建存档文件 " << fullPath << std::endl;
        return false;
    }
    
    // 写入数据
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
    std::cout << "游戏已保存到: " << fullPath << std::endl;
    return true;
}

bool GameState::loadFromFile(const std::string& filename) {
    std::string fullPath = "saves/" + filename;
    if (filename.find("/") != std::string::npos || filename.find("\\") != std::string::npos) {
        fullPath = filename;
    }
    
    std::ifstream file(fullPath, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "无法读取存档文件: " << fullPath << std::endl;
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
    std::cout << "游戏已从存档加载: " << fullPath << std::endl;
    return true;
}

bool SaveSystem::saveGame(const GameState& state, const std::string& filename) {
    return state.saveToFile(filename);
}

bool SaveSystem::loadGame(GameState& state, const std::string& filename) {
    return state.loadFromFile(filename);
}